// Autonomous Industrial Inspection Rover - custom Gazebo Sim (Jetty, gz-sim 10) systems.
//
//  inspection::InspectionPatrol  (attach to the rover model)
//    - reads the native gpu_lidar, camera, IMU and DiffDrive odometry over Gazebo Transport
//    - builds a log-odds occupancy grid from the LiDAR (obstacles are only known once seen)
//    - plans with A* on an inflated cost map, replans at 2 Hz -> alternative routes when blocked
//    - follows the path (pure pursuit) with a LiDAR safety layer, stuck recovery
//    - visits every station, stops, aligns, captures a camera frame, resumes, returns home
//    - publishes gz.msgs.Twist to the DiffDrive system, status on /rover/status,
//      and drives the status beacon colour through the world's visual_config service
//
//  inspection::ShuttleMover  (attach to a moving obstacle model)
//    - moves the model back and forth along waypoints at a set speed (kinematic)
//
// Everything runs inside the gz-sim server process; no external control loop.

#include <algorithm>
#include <chrono>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iomanip>
#include <limits>
#include <memory>
#include <mutex>
#include <optional>
#include <queue>
#include <sstream>
#include <string>
#include <vector>

#include <gz/common/Console.hh>
#include <gz/math/Pose3.hh>
#include <gz/math/Quaternion.hh>
#include <gz/math/Vector3.hh>
#include <gz/msgs/boolean.pb.h>
#include <gz/msgs/image.pb.h>
#include <gz/msgs/imu.pb.h>
#include <gz/msgs/laserscan.pb.h>
#include <gz/msgs/odometry.pb.h>
#include <gz/msgs/stringmsg.pb.h>
#include <gz/msgs/twist.pb.h>
#include <gz/msgs/visual.pb.h>
#include <gz/plugin/Register.hh>
#include <gz/sim/Link.hh>
#include <gz/sim/Model.hh>
#include <gz/sim/System.hh>
#include <gz/sim/Util.hh>
#include <gz/sim/components/Name.hh>
#include <gz/sim/components/Pose.hh>
#include <gz/sim/components/Visual.hh>
#include <gz/transport/Node.hh>

namespace inspection
{
namespace
{
double SimSeconds(const std::chrono::steady_clock::duration &_d)
{
  return std::chrono::duration<double>(_d).count();
}

double WrapAngle(double _a)
{
  while (_a > M_PI) _a -= 2 * M_PI;
  while (_a < -M_PI) _a += 2 * M_PI;
  return _a;
}

template <typename T>
T Param(const std::shared_ptr<const sdf::Element> &_sdf, const std::string &_name, T _def)
{
  if (_sdf && _sdf->HasElement(_name))
    return _sdf->Get<T>(_name);
  return _def;
}
}  // namespace

// ---------------------------------------------------------------------------
// Occupancy grid + cost map + A*
// ---------------------------------------------------------------------------
struct Grid
{
  double ox{-16}, oy{-11}, res{0.1};
  int w{320}, h{220};
  std::vector<float> lo;      // log-odds occupancy
  std::vector<float> dist;    // distance to nearest occupied cell, m (capped)
  std::vector<float> cost;    // traversal penalty; <0 = lethal

  void Init(double _ox, double _oy, double _sx, double _sy, double _res)
  {
    ox = _ox; oy = _oy; res = _res;
    w = static_cast<int>(std::ceil(_sx / _res));
    h = static_cast<int>(std::ceil(_sy / _res));
    lo.assign(w * h, 0.0f);
    dist.assign(w * h, 99.0f);
    cost.assign(w * h, 0.0f);
  }
  bool In(int i, int j) const { return i >= 0 && j >= 0 && i < w && j < h; }
  int Idx(int i, int j) const { return j * w + i; }
  void Cell(double x, double y, int &i, int &j) const
  {
    i = static_cast<int>(std::floor((x - ox) / res));
    j = static_cast<int>(std::floor((y - oy) / res));
  }
  void Center(int i, int j, double &x, double &y) const
  {
    x = ox + (i + 0.5) * res;
    y = oy + (j + 0.5) * res;
  }
  bool Occupied(int k) const { return lo[k] > 0.6f; }

  // Bresenham: lower the log-odds along the free part of a ray, raise it at the hit.
  void Ray(double x0, double y0, double x1, double y1, bool _hit)
  {
    int i0, j0, i1, j1;
    Cell(x0, y0, i0, j0);
    Cell(x1, y1, i1, j1);
    int di = std::abs(i1 - i0), dj = std::abs(j1 - j0);
    int si = i0 < i1 ? 1 : -1, sj = j0 < j1 ? 1 : -1;
    int err = di - dj;
    int i = i0, j = j0;
    while (true)
    {
      if (i == i1 && j == j1) break;
      if (In(i, j))
      {
        float &v = lo[Idx(i, j)];
        v = std::max(-2.0f, v - 0.35f);
      }
      int e2 = 2 * err;
      if (e2 > -dj) { err -= dj; i += si; }
      if (e2 < di) { err += di; j += sj; }
    }
    if (In(i1, j1))
    {
      float &v = lo[Idx(i1, j1)];
      if (_hit) v = std::min(4.0f, v + 0.9f);
      else v = std::max(-2.0f, v - 0.35f);
    }
  }

  // Multi-source BFS distance transform from occupied cells, then the cost map.
  void BuildCost(double _lethal, double _soft, double _weight)
  {
    const float cap = static_cast<float>(_soft + 0.2);
    std::fill(dist.begin(), dist.end(), cap);
    std::vector<int> seedI, seedJ;
    std::queue<int> q;
    std::vector<int> srcI(w * h, -1), srcJ(w * h, -1);
    for (int j = 0; j < h; ++j)
      for (int i = 0; i < w; ++i)
      {
        int k = Idx(i, j);
        if (Occupied(k))
        {
          dist[k] = 0.0f; srcI[k] = i; srcJ[k] = j; q.push(k);
        }
      }
    static const int di[8] = {1, -1, 0, 0, 1, 1, -1, -1};
    static const int dj[8] = {0, 0, 1, -1, 1, -1, 1, -1};
    while (!q.empty())
    {
      int k = q.front(); q.pop();
      int i = k % w, j = k / w;
      for (int n = 0; n < 8; ++n)
      {
        int ni = i + di[n], nj = j + dj[n];
        if (!In(ni, nj)) continue;
        int nk = Idx(ni, nj);
        double ddx = (ni - srcI[k]) * res, ddy = (nj - srcJ[k]) * res;
        float d = static_cast<float>(std::sqrt(ddx * ddx + ddy * ddy));
        if (d < dist[nk] && d < cap)
        {
          dist[nk] = d; srcI[nk] = srcI[k]; srcJ[nk] = srcJ[k]; q.push(nk);
        }
      }
    }
    for (int k = 0; k < w * h; ++k)
    {
      double d = dist[k];
      if (d < _lethal) cost[k] = -1.0f;
      else if (d < _soft) cost[k] = static_cast<float>(_weight * (_soft - d) / (_soft - _lethal));
      else cost[k] = 0.0f;
    }
  }

  bool Lethal(double x, double y) const
  {
    int i, j; Cell(x, y, i, j);
    if (!In(i, j)) return true;
    return cost[Idx(i, j)] < 0.0f;
  }

  // Nearest non-lethal cell to (x,y) within _r metres.
  bool NearestFree(double &x, double &y, double _r) const
  {
    int ci, cj; Cell(x, y, ci, cj);
    int rc = static_cast<int>(_r / res);
    double best = 1e9; int bi = -1, bj = -1;
    for (int j = cj - rc; j <= cj + rc; ++j)
      for (int i = ci - rc; i <= ci + rc; ++i)
      {
        if (!In(i, j) || cost[Idx(i, j)] < 0.0f) continue;
        double d = std::hypot(i - ci, j - cj);
        if (d < best) { best = d; bi = i; bj = j; }
      }
    if (bi < 0) return false;
    Center(bi, bj, x, y);
    return true;
  }

  // A* on the 8-connected grid. Lethal cells may only be crossed while leaving them
  // (the start can sit inside the inflation after an evasive manoeuvre).
  bool AStar(double sx, double sy, double gx, double gy, std::vector<gz::math::Vector2d> &_path) const
  {
    int si, sj, gi, gj;
    Cell(sx, sy, si, sj); Cell(gx, gy, gi, gj);
    if (!In(si, sj) || !In(gi, gj)) return false;
    const int n = w * h;
    std::vector<float> g(n, std::numeric_limits<float>::infinity());
    std::vector<int> parent(n, -1);
    std::vector<char> closed(n, 0);
    using QE = std::pair<float, int>;
    std::priority_queue<QE, std::vector<QE>, std::greater<QE>> open;
    int s = Idx(si, sj), goal = Idx(gi, gj);
    g[s] = 0; open.push({0, s});
    static const int di[8] = {1, -1, 0, 0, 1, 1, -1, -1};
    static const int dj[8] = {0, 0, 1, -1, 1, -1, 1, -1};
    static const float dc[8] = {1, 1, 1, 1, 1.4142f, 1.4142f, 1.4142f, 1.4142f};
    bool found = false;
    while (!open.empty())
    {
      int k = open.top().second; open.pop();
      if (closed[k]) continue;
      closed[k] = 1;
      if (k == goal) { found = true; break; }
      int i = k % w, j = k / w;
      bool fromLethal = cost[k] < 0.0f;
      for (int m = 0; m < 8; ++m)
      {
        int ni = i + di[m], nj = j + dj[m];
        if (!In(ni, nj)) continue;
        int nk = Idx(ni, nj);
        if (closed[nk] || Occupied(nk) || dist[nk] < 0.2f) continue;
        float c = cost[nk];
        float step;
        if (c < 0.0f)
        {
          if (!fromLethal) continue;        // never enter the inflation from outside
          step = dc[m] * 25.0f;             // but allow escaping it
        }
        else step = dc[m] * (1.0f + c);
        float ng = g[k] + step;
        if (ng < g[nk])
        {
          g[nk] = ng; parent[nk] = k;
          float hh = static_cast<float>(std::hypot(ni - gi, nj - gj));
          open.push({ng + hh, nk});
        }
      }
    }
    if (!found) return false;
    std::vector<gz::math::Vector2d> rev;
    for (int k = goal; k != -1; k = parent[k])
    {
      double x, y; Center(k % w, k / w, x, y);
      rev.emplace_back(x, y);
    }
    _path.assign(rev.rbegin(), rev.rend());
    if (!_path.empty()) _path.back() = gz::math::Vector2d(gx, gy);
    return true;
  }
};

double PathLength(const std::vector<gz::math::Vector2d> &_p, size_t _from = 0)
{
  double L = 0;
  for (size_t i = _from + 1; i < _p.size(); ++i) L += _p[i].Distance(_p[i - 1]);
  return L;
}

// ---------------------------------------------------------------------------
// The inspection patrol system
// ---------------------------------------------------------------------------
class InspectionPatrol : public gz::sim::System,
                         public gz::sim::ISystemConfigure,
                         public gz::sim::ISystemPreUpdate
{
  enum class State { Startup, Navigate, Align, Inspect, Recover, Blocked, Dock, Done };

  struct Station { std::string name; double x, y, yaw; };

public:
  void Configure(const gz::sim::Entity &_entity,
                 const std::shared_ptr<const sdf::Element> &_sdf,
                 gz::sim::EntityComponentManager &_ecm,
                 gz::sim::EventManager &) override
  {
    this->model = gz::sim::Model(_entity);
    if (!this->model.Valid(_ecm))
    {
      gzerr << "[InspectionPatrol] must be attached to a model" << std::endl;
      return;
    }
    this->modelName = this->model.Name(_ecm);

    // Topics (all native Gazebo Transport)
    this->scanTopic = Param<std::string>(_sdf, "scan_topic", "/rover/scan");
    this->cmdTopic = Param<std::string>(_sdf, "cmd_topic", "/rover/cmd_vel");
    this->imuTopic = Param<std::string>(_sdf, "imu_topic", "/rover/imu");
    this->odomTopic = Param<std::string>(_sdf, "odom_topic", "/rover/odom");
    this->camTopic = Param<std::string>(_sdf, "camera_topic", "/rover/camera");
    this->statusTopic = Param<std::string>(_sdf, "status_topic", "/rover/status");
    this->beaconVisualName = Param<std::string>(_sdf, "beacon_visual", "beacon_visual");
    this->outDir = Param<std::string>(_sdf, "output_dir", "inspection_output");

    // Tuning
    this->vMax = Param<double>(_sdf, "max_linear_speed", 0.6);
    this->wMax = Param<double>(_sdf, "max_angular_speed", 1.2);
    this->inspectTime = Param<double>(_sdf, "inspection_time", 5.0);
    this->goalTol = Param<double>(_sdf, "goal_tolerance", 0.25);
    this->lethal = Param<double>(_sdf, "inflation_lethal", 0.50);
    this->soft = Param<double>(_sdf, "inflation_soft", 1.10);
    this->lidarX = Param<double>(_sdf, "lidar_offset_x", 0.05);
    this->frontReach = Param<double>(_sdf, "front_reach", 0.37);
    this->goalTimeout = Param<double>(_sdf, "goal_timeout", 240.0);
    this->startDelay = Param<double>(_sdf, "start_delay", 3.0);

    gz::math::Vector3d mapMin = Param<gz::math::Vector3d>(_sdf, "map_min", {-16, -11, 0});
    gz::math::Vector3d mapSize = Param<gz::math::Vector3d>(_sdf, "map_size", {32, 22, 0});
    this->grid.Init(mapMin.X(), mapMin.Y(), mapSize.X(), mapSize.Y(),
                    Param<double>(_sdf, "map_resolution", 0.1));

    // Stations: <station name="S1">x y yaw</station>
    if (_sdf)
    {
      auto el = std::const_pointer_cast<sdf::Element>(_sdf)->FindElement("station");
      int n = 1;
      while (el)
      {
        gz::math::Vector3d v = el->Get<gz::math::Vector3d>();
        std::string name = "S" + std::to_string(n);
        if (el->HasAttribute("name")) name = el->GetAttribute("name")->GetAsString();
        this->stations.push_back({name, v.X(), v.Y(), v.Z()});
        el = el->GetNextElement("station");
        ++n;
      }
    }
    if (this->stations.empty())
      gzwarn << "[InspectionPatrol] no <station> given: the rover will only park." << std::endl;

    // Canonical link pose is the robot pose
    this->baseLink = gz::sim::Link(this->model.CanonicalLink(_ecm));
    this->baseLink.EnableVelocityChecks(_ecm, true);
    if (!_ecm.Component<gz::sim::components::WorldPose>(this->baseLink.Entity()))
      _ecm.CreateComponent(this->baseLink.Entity(), gz::sim::components::WorldPose());

    // Beacon visual and world name for the visual_config service
    _ecm.Each<gz::sim::components::Visual, gz::sim::components::Name>(
      [&](const gz::sim::Entity &_e, const gz::sim::components::Visual *,
          const gz::sim::components::Name *_n) -> bool
      {
        if (_n->Data() == this->beaconVisualName &&
            gz::sim::topLevelModel(_e, _ecm) == this->model.Entity())
          this->beaconEntity = _e;
        return true;
      });
    auto worldName = _ecm.Component<gz::sim::components::Name>(gz::sim::worldEntity(_ecm));
    if (worldName) this->visualService = "/world/" + worldName->Data() + "/visual_config";

    // Transport
    this->cmdPub = this->node.Advertise<gz::msgs::Twist>(this->cmdTopic);
    this->statusPub = this->node.Advertise<gz::msgs::StringMsg>(this->statusTopic);
    this->node.Subscribe(this->scanTopic, &InspectionPatrol::OnScan, this);
    this->node.Subscribe(this->imuTopic, &InspectionPatrol::OnImu, this);
    this->node.Subscribe(this->odomTopic, &InspectionPatrol::OnOdom, this);
    this->node.Subscribe(this->camTopic, &InspectionPatrol::OnImage, this);
    this->visualCb = [](const gz::msgs::Boolean &, const bool) {};

    std::error_code ec;
    std::filesystem::create_directories(this->outDir, ec);
    this->log.open(std::filesystem::path(this->outDir) / "mission_log.txt", std::ios::trunc);
    this->traj.open(std::filesystem::path(this->outDir) / "trajectory.csv", std::ios::trunc);
    this->traj << "t,x,y,yaw,odom_x,odom_y,odom_yaw,imu_yaw_rate,state,goal,v_cmd,w_cmd,front_clear,min_range\n";

    this->Event(0, "InspectionPatrol configured for model '" + this->modelName + "' with " +
                std::to_string(this->stations.size()) + " stations; output in " +
                std::filesystem::absolute(this->outDir).string());
  }

  void PreUpdate(const gz::sim::UpdateInfo &_info,
                 gz::sim::EntityComponentManager &_ecm) override
  {
    if (_info.paused || !this->model.Valid(_ecm)) return;
    const double t = SimSeconds(_info.simTime);
    if (t - this->lastTick < 0.05) return;   // 20 Hz control loop
    this->lastTick = t;

    auto pose = this->baseLink.WorldPose(_ecm);
    if (!pose) return;
    this->x = pose->Pos().X();
    this->y = pose->Pos().Y();
    this->yaw = pose->Rot().Yaw();
    this->tilt = std::max(std::fabs(pose->Rot().Roll()), std::fabs(pose->Rot().Pitch()));

    this->IntegrateScan(t);
    this->Step(t);
    this->Publish(t);
  }

private:
  // ---------------- sensor callbacks (transport threads) ----------------
  void OnScan(const gz::msgs::LaserScan &_msg)
  {
    std::lock_guard<std::mutex> lk(this->mtx);
    this->scan = _msg; this->newScan = true; ++this->scanCount;
  }
  void OnImu(const gz::msgs::IMU &_msg)
  {
    std::lock_guard<std::mutex> lk(this->mtx);
    this->imu = _msg; ++this->imuCount;
  }
  void OnOdom(const gz::msgs::Odometry &_msg)
  {
    std::lock_guard<std::mutex> lk(this->mtx);
    this->odom = _msg; ++this->odomCount;
  }
  void OnImage(const gz::msgs::Image &_msg)
  {
    std::lock_guard<std::mutex> lk(this->mtx);
    this->image = _msg; ++this->imageCount;
  }

  // ---------------- perception ----------------
  void IntegrateScan(double _t)
  {
    gz::msgs::LaserScan s;
    {
      std::lock_guard<std::mutex> lk(this->mtx);
      if (!this->newScan) return;
      s = this->scan; this->newScan = false;
    }
    const int n = s.ranges_size();
    if (n == 0) return;
    const double rmax = s.range_max();
    const double lx = this->x + this->lidarX * std::cos(this->yaw);
    const double ly = this->y + this->lidarX * std::sin(this->yaw);
    this->frontClear = 99; this->minRange = 99; this->rearClear = 99;
    this->leftFree = 0; this->rightFree = 0;
    for (int i = 0; i < n; ++i)
    {
      double a = s.angle_min() + i * s.angle_step();
      double r = s.ranges(i);
      bool hit = std::isfinite(r) && r < rmax - 0.05;
      double rr = hit ? r : rmax;
      if (hit)
      {
        this->minRange = std::min(this->minRange, r);
        double ca = std::cos(a), sa = std::sin(a);
        double px = r * ca + this->lidarX, py = r * sa;   // in base frame
        if (px > 0 && std::fabs(py) < 0.42) this->frontClear = std::min(this->frontClear, px - this->frontReach);
        if (px < 0 && std::fabs(py) < 0.42) this->rearClear = std::min(this->rearClear, -px - this->frontReach);
      }
      if (a > 0.3 && a < 1.3) this->leftFree += std::min(rr, 4.0);
      if (a < -0.3 && a > -1.3) this->rightFree += std::min(rr, 4.0);
      // Map only while level, so a pitched lidar never paints the floor.
      if (this->tilt > 0.08) continue;
      double use = std::min(rr, 10.0);
      bool useHit = hit && r <= 10.0;
      double wa = this->yaw + a;
      double ex = lx + use * std::cos(wa), ey = ly + use * std::sin(wa);
      if (useHit)
      {
        double fx = lx + (use - 0.15) * std::cos(wa), fy = ly + (use - 0.15) * std::sin(wa);
        this->grid.Ray(lx, ly, fx, fy, false);
        int i2, j2; this->grid.Cell(ex, ey, i2, j2);
        if (this->grid.In(i2, j2))
        {
          float &v = this->grid.lo[this->grid.Idx(i2, j2)];
          v = std::min(4.0f, v + 0.9f);
        }
      }
      else
      {
        this->grid.Ray(lx, ly, ex, ey, false);
      }
    }
    this->scanIntegrated = true;
    (void)_t;
  }

  // ---------------- planning ----------------
  bool Plan(double _t, double gx, double gy, bool _log)
  {
    this->grid.BuildCost(this->lethal, this->soft, 3.0);
    double tx = gx, ty = gy;
    if (this->grid.Lethal(tx, ty) && !this->grid.NearestFree(tx, ty, 1.2)) return false;
    std::vector<gz::math::Vector2d> p;
    if (!this->grid.AStar(this->x, this->y, tx, ty, p)) return false;

    // Detect a reroute: the new route is much longer than what was left of the old one.
    double newLen = PathLength(p);
    double oldLen = this->path.empty() ? newLen : PathLength(this->path, this->pathIdx) +
        gz::math::Vector2d(this->x, this->y).Distance(this->path[std::min(this->pathIdx, this->path.size() - 1)]);
    if (_log && !this->path.empty() && newLen > oldLen + 2.0)
    {
      ++this->reroutes;
      std::ostringstream os;
      os << "Route ahead blocked (LiDAR) -> alternative route: " << std::fixed << std::setprecision(1)
         << oldLen << " m -> " << newLen << " m";
      this->Event(_t, os.str());
      this->SetBeacon(1.0, 0.45, 0.0);   // orange flash while rerouting
      this->beaconHoldUntil = _t + 2.0;
    }
    this->path = p;
    this->pathIdx = 0;
    this->lastPlan = _t;
    return true;
  }

  // ---------------- behaviour ----------------
  void Step(double _t)
  {
    this->v = 0; this->w = 0;
    switch (this->state)
    {
      case State::Startup:
        if (_t >= this->startDelay && this->scanIntegrated)
        {
          this->homeX = this->x; this->homeY = this->y; this->homeYaw = this->yaw;
          this->Event(_t, "Home/parking pose recorded; patrol starts automatically");
          this->goal = 0;
          this->BeginGoal(_t);
        }
        break;

      case State::Navigate:
      {
        double gx, gy; this->GoalXY(gx, gy);
        double d = std::hypot(gx - this->x, gy - this->y);
        if (d < this->goalTol)
        {
          this->path.clear();
          this->state = this->IsHomeGoal() ? State::Dock : State::Align;
          this->Event(_t, std::string("Reached ") + this->GoalName() + " (error " + Fmt(d) + " m)");
          break;
        }
        if (_t - this->goalStart > this->goalTimeout)
        {
          this->Event(_t, std::string("TIMEOUT on ") + this->GoalName() + ", skipping");
          this->NextGoal(_t);
          break;
        }
        if (this->path.empty() || _t - this->lastPlan > 0.5 || this->frontClear < 0.25)
        {
          if (!this->Plan(_t, gx, gy, true))
          {
            this->Event(_t, std::string("No route to ") + this->GoalName() + " - waiting / forgetting stale obstacles");
            this->state = State::Blocked; this->blockedSince = _t;
            break;
          }
        }
        this->Follow(_t, gx, gy);
        this->CheckStuck(_t);
        break;
      }

      case State::Align:
      case State::Dock:
      {
        double target = this->IsHomeGoal() ? this->homeYaw : this->stations[this->goal].yaw;
        double e = WrapAngle(target - this->yaw);
        if (std::fabs(e) < 0.06)
        {
          if (this->state == State::Dock)
          {
            this->state = State::Done;
            double err = std::hypot(this->x - this->homeX, this->y - this->homeY);
            std::ostringstream os;
            os << "PATROL COMPLETE: parked at start, position error " << std::fixed << std::setprecision(3)
               << err << " m, heading error " << std::fabs(WrapAngle(this->yaw - this->homeYaw)) * 180 / M_PI
               << " deg; stations inspected " << this->inspected << "/" << this->stations.size()
               << ", reroutes " << this->reroutes << ", recoveries " << this->recoveries
               << ", distance driven " << std::setprecision(1) << this->distance << " m, mission time "
               << (_t - this->missionStart) << " s";
            this->Event(_t, os.str());
            this->SetBeacon(1.0, 1.0, 1.0);
          }
          else
          {
            this->state = State::Inspect; this->inspectStart = _t; this->captured = false;
            this->Event(_t, "Inspecting " + this->stations[this->goal].name + " for " + Fmt(this->inspectTime) + " s");
            this->SetBeacon(0.1, 0.35, 1.0);
          }
        }
        else
        {
          this->w = std::clamp(1.5 * e, -0.8, 0.8);
          if (std::fabs(this->w) < 0.15) this->w = std::copysign(0.15, e);
        }
        break;
      }

      case State::Inspect:
        if (!this->captured && _t - this->inspectStart > 1.5)
        {
          this->Capture(_t);
          this->captured = true;
        }
        if (_t - this->inspectStart >= this->inspectTime)
        {
          ++this->inspected;
          this->Event(_t, "Inspection of " + this->stations[this->goal].name + " done, resuming patrol");
          this->NextGoal(_t);
        }
        break;

      case State::Recover:
        if (_t < this->recoverUntil - 1.2)
        {
          this->v = this->rearClear > 0.15 ? -0.15 : 0.0;   // back off
        }
        else if (_t < this->recoverUntil)
        {
          this->w = this->leftFree > this->rightFree ? 0.7 : -0.7;   // turn to the open side
        }
        else
        {
          this->path.clear();
          this->state = State::Navigate;
          this->progressT = _t; this->progressX = this->x; this->progressY = this->y;
        }
        break;

      case State::Blocked:
        // Slowly forget obstacles that are no longer confirmed (a moving obstacle's trace).
        for (auto &v : this->grid.lo) if (v > 0) v *= 0.97f;
        if (_t - this->blockedSince > 1.0)
        {
          double gx, gy; this->GoalXY(gx, gy);
          if (this->Plan(_t, gx, gy, false))
          {
            this->Event(_t, "Route found again, resuming");
            this->state = State::Navigate;
            this->progressT = _t; this->progressX = this->x; this->progressY = this->y;
          }
          else this->blockedSince = _t;
        }
        break;

      case State::Done:
        break;
    }

    // Beacon colour follows the state (unless a short reroute flash is showing)
    if (_t >= this->beaconHoldUntil)
    {
      switch (this->state)
      {
        case State::Navigate:
        case State::Align:
        case State::Dock: this->SetBeacon(0.0, 1.0, 0.1); break;      // green: driving
        case State::Inspect: this->SetBeacon(0.1, 0.35, 1.0); break;  // blue: inspecting
        case State::Recover:
        case State::Blocked: this->SetBeacon(1.0, 0.0, 0.0); break;   // red: blocked
        case State::Done: this->SetBeacon(1.0, 1.0, 1.0); break;      // white: parked
        default: this->SetBeacon(1.0, 0.85, 0.0); break;              // amber: starting
      }
    }
  }

  void Follow(double _t, double gx, double gy)
  {
    if (this->path.empty()) return;
    // advance to the closest point ahead
    gz::math::Vector2d p(this->x, this->y);
    size_t best = this->pathIdx;
    double bd = 1e9;
    for (size_t i = this->pathIdx; i < std::min(this->path.size(), this->pathIdx + 40); ++i)
    {
      double d = p.Distance(this->path[i]);
      if (d < bd) { bd = d; best = i; }
    }
    this->pathIdx = best;
    // lookahead
    const double L = 0.8;
    gz::math::Vector2d target = this->path.back();
    double acc = 0;
    for (size_t i = this->pathIdx + 1; i < this->path.size(); ++i)
    {
      acc += this->path[i].Distance(this->path[i - 1]);
      if (acc >= L) { target = this->path[i]; break; }
    }
    double head = std::atan2(target.Y() - this->y, target.X() - this->x);
    double e = WrapAngle(head - this->yaw);
    double dGoal = std::hypot(gx - this->x, gy - this->y);

    if (std::fabs(e) > 0.9)
    {
      this->v = 0;
      this->w = std::copysign(0.9, e);         // turn on the spot towards the path
    }
    else
    {
      double vv = this->vMax * (1.0 - std::fabs(e) / 1.2);
      vv = std::min(vv, 0.25 + 0.6 * dGoal);   // slow down near the goal
      // LiDAR safety layer: speed limited by free distance ahead
      vv = std::min(vv, std::max(0.0, 0.8 * (this->frontClear - 0.12)));
      this->v = std::max(0.0, vv);
      this->w = std::clamp(1.8 * e, -this->wMax, this->wMax);
    }
    if (this->frontClear < 0.12 && this->v <= 0.0 && std::fabs(e) < 0.9)
    {
      // something is right in front of the bumper: wait a moment, the planner will route round it
      if (this->frontStopSince < 0) this->frontStopSince = _t;
      if (_t - this->frontStopSince > 3.0)
      {
        this->StartRecovery(_t, "Obstacle at the bumper");
        this->frontStopSince = -1;
      }
    }
    else this->frontStopSince = -1;
  }

  void CheckStuck(double _t)
  {
    if (this->progressT < 0) { this->progressT = _t; this->progressX = this->x; this->progressY = this->y; return; }
    if (_t - this->progressT > 8.0)
    {
      double moved = std::hypot(this->x - this->progressX, this->y - this->progressY);
      if (moved < 0.2) this->StartRecovery(_t, "No progress for 8 s");
      this->progressT = _t; this->progressX = this->x; this->progressY = this->y;
    }
  }

  void StartRecovery(double _t, const std::string &_why)
  {
    ++this->recoveries;
    this->Event(_t, _why + " -> recovery manoeuvre (back off, turn, replan)");
    this->state = State::Recover;
    this->recoverUntil = _t + 2.7;
  }

  void BeginGoal(double _t)
  {
    if (this->missionStart < 0) this->missionStart = _t;
    this->state = State::Navigate;
    this->goalStart = _t;
    this->path.clear();
    this->progressT = -1;
    double gx, gy; this->GoalXY(gx, gy);
    this->Event(_t, std::string("Heading to ") + this->GoalName() + " at (" + Fmt(gx) + ", " + Fmt(gy) + ")");
  }

  void NextGoal(double _t)
  {
    ++this->goal;
    this->BeginGoal(_t);
  }

  bool IsHomeGoal() const { return this->goal >= this->stations.size(); }
  void GoalXY(double &gx, double &gy) const
  {
    if (this->IsHomeGoal()) { gx = this->homeX; gy = this->homeY; }
    else { gx = this->stations[this->goal].x; gy = this->stations[this->goal].y; }
  }
  const char *GoalName() const
  {
    return this->IsHomeGoal() ? "HOME (parking)" : this->stations[this->goal].name.c_str();
  }

  // ---------------- inspection capture (camera) ----------------
  void Capture(double _t)
  {
    gz::msgs::Image img;
    uint64_t count;
    {
      std::lock_guard<std::mutex> lk(this->mtx);
      img = this->image; count = this->imageCount;
    }
    if (count == 0 || img.width() == 0)
    {
      this->Event(_t, "WARNING: no camera frame available for " + this->stations[this->goal].name);
      return;
    }
    const std::string &d = img.data();
    const unsigned W = img.width(), H = img.height();
    double mean = 0;
    for (unsigned char c : d) mean += c;
    mean /= std::max<size_t>(1, d.size());
    auto file = std::filesystem::path(this->outDir) / ("inspection_" + this->stations[this->goal].name + ".ppm");
    std::ofstream f(file, std::ios::binary);
    f << "P6\n" << W << " " << H << "\n255\n";
    if (img.pixel_format_type() == gz::msgs::PixelFormatType::RGB_INT8 && d.size() >= W * H * 3)
      f.write(d.data(), W * H * 3);
    else
    {
      // fall back: write whatever 3 channels we can find
      size_t bpp = d.size() / std::max<size_t>(1, W * H);
      for (size_t k = 0; k < static_cast<size_t>(W) * H; ++k)
        for (int c = 0; c < 3; ++c) f.put(d[k * bpp + std::min<size_t>(c, bpp - 1)]);
    }
    std::ostringstream os;
    os << "Camera frame captured at " << this->stations[this->goal].name << ": " << W << "x" << H
       << ", mean intensity " << std::fixed << std::setprecision(1) << mean << ", saved " << file.filename().string();
    this->Event(_t, os.str());
  }

  // ---------------- outputs ----------------
  void Publish(double _t)
  {
    gz::msgs::Twist cmd;
    cmd.mutable_linear()->set_x(this->v);
    cmd.mutable_angular()->set_z(this->w);
    this->cmdPub.Publish(cmd);

    if (this->havePrev) this->distance += std::hypot(this->x - this->prevX, this->y - this->prevY);
    this->prevX = this->x; this->prevY = this->y; this->havePrev = true;

    if (_t - this->lastStatus >= 0.5)
    {
      this->lastStatus = _t;
      gz::msgs::Odometry od; gz::msgs::IMU im;
      uint64_t sc, ic, oc, cc;
      {
        std::lock_guard<std::mutex> lk(this->mtx);
        od = this->odom; im = this->imu;
        sc = this->scanCount; ic = this->imuCount; oc = this->odomCount; cc = this->imageCount;
      }
      double oyaw = gz::math::Quaterniond(od.pose().orientation().w(), od.pose().orientation().x(),
                                         od.pose().orientation().y(), od.pose().orientation().z()).Yaw();
      std::ostringstream st;
      st << std::fixed << std::setprecision(2)
         << "state=" << StateName(this->state) << " goal=" << this->GoalName()
         << " pose=(" << this->x << "," << this->y << "," << this->yaw << ")"
         << " front_clear=" << this->frontClear << " min_range=" << this->minRange
         << " inspected=" << this->inspected << "/" << this->stations.size()
         << " reroutes=" << this->reroutes << " msgs[scan=" << sc << " imu=" << ic
         << " odom=" << oc << " cam=" << cc << "]";
      gz::msgs::StringMsg sm; sm.set_data(st.str());
      this->statusPub.Publish(sm);

      this->traj << std::fixed << std::setprecision(3) << _t << "," << this->x << "," << this->y << ","
                 << this->yaw << "," << od.pose().position().x() << "," << od.pose().position().y() << ","
                 << oyaw << "," << im.angular_velocity().z() << "," << StateName(this->state) << ","
                 << this->GoalName() << "," << this->v << "," << this->w << ","
                 << std::min(this->frontClear, 99.0) << "," << std::min(this->minRange, 99.0) << "\n";
      this->traj.flush();
    }
  }

  void SetBeacon(double r, double g, double b)
  {
    if (this->beaconEntity == gz::sim::kNullEntity || this->visualService.empty()) return;
    if (r == this->br && g == this->bg && b == this->bb) return;
    this->br = r; this->bg = g; this->bb = b;
    gz::msgs::Visual msg;
    msg.set_id(this->beaconEntity);
    auto *m = msg.mutable_material();
    auto set = [&](gz::msgs::Color *c, double k) { c->set_r(r * k); c->set_g(g * k); c->set_b(b * k); c->set_a(1); };
    set(m->mutable_ambient(), 1.0);
    set(m->mutable_diffuse(), 1.0);
    set(m->mutable_emissive(), 1.0);
    this->node.Request(this->visualService, msg, this->visualCb);
  }

  void Event(double _t, const std::string &_s)
  {
    std::ostringstream os;
    os << "[t=" << std::fixed << std::setprecision(2) << _t << "s] " << _s;
    gzmsg << "[InspectionPatrol] " << os.str() << std::endl;
    if (this->log.is_open()) { this->log << os.str() << "\n"; this->log.flush(); }
  }

  static std::string Fmt(double v)
  {
    std::ostringstream os; os << std::fixed << std::setprecision(2) << v; return os.str();
  }
  static const char *StateName(State s)
  {
    switch (s)
    {
      case State::Startup: return "STARTUP";
      case State::Navigate: return "NAVIGATE";
      case State::Align: return "ALIGN";
      case State::Inspect: return "INSPECT";
      case State::Recover: return "RECOVER";
      case State::Blocked: return "BLOCKED";
      case State::Dock: return "DOCK";
      case State::Done: return "DONE";
    }
    return "?";
  }

  // ---------------- members ----------------
  gz::sim::Model model{gz::sim::kNullEntity};
  gz::sim::Link baseLink{gz::sim::kNullEntity};
  std::string modelName;
  gz::sim::Entity beaconEntity{gz::sim::kNullEntity};
  std::string beaconVisualName, visualService;
  std::function<void(const gz::msgs::Boolean &, const bool)> visualCb;
  double br{-1}, bg{-1}, bb{-1}, beaconHoldUntil{0};

  gz::transport::Node node;
  gz::transport::Node::Publisher cmdPub, statusPub;
  std::string scanTopic, cmdTopic, imuTopic, odomTopic, camTopic, statusTopic, outDir;

  std::mutex mtx;
  gz::msgs::LaserScan scan; bool newScan{false};
  gz::msgs::IMU imu; gz::msgs::Odometry odom; gz::msgs::Image image;
  uint64_t scanCount{0}, imuCount{0}, odomCount{0}, imageCount{0};

  Grid grid;
  std::vector<Station> stations;
  std::vector<gz::math::Vector2d> path; size_t pathIdx{0};

  double vMax, wMax, inspectTime, goalTol, lethal, soft, lidarX, frontReach, goalTimeout, startDelay;
  double x{0}, y{0}, yaw{0}, tilt{0};
  double frontClear{99}, rearClear{99}, minRange{99}, leftFree{0}, rightFree{0};
  bool scanIntegrated{false};
  double homeX{0}, homeY{0}, homeYaw{0};
  double v{0}, w{0};

  State state{State::Startup};
  size_t goal{0};
  double lastTick{-1}, lastPlan{-1}, lastStatus{-1}, goalStart{0}, inspectStart{0}, missionStart{-1};
  double recoverUntil{0}, blockedSince{0}, frontStopSince{-1};
  double progressT{-1}, progressX{0}, progressY{0};
  bool captured{false};
  int inspected{0}, reroutes{0}, recoveries{0};
  double distance{0}, prevX{0}, prevY{0}; bool havePrev{false};

  std::ofstream log, traj;
};

// ---------------------------------------------------------------------------
// Moving obstacle: ping-pong along waypoints (kinematic, pose commanded each step)
// ---------------------------------------------------------------------------
class ShuttleMover : public gz::sim::System,
                     public gz::sim::ISystemConfigure,
                     public gz::sim::ISystemPreUpdate
{
public:
  void Configure(const gz::sim::Entity &_entity,
                 const std::shared_ptr<const sdf::Element> &_sdf,
                 gz::sim::EntityComponentManager &_ecm,
                 gz::sim::EventManager &) override
  {
    this->model = gz::sim::Model(_entity);
    this->speed = Param<double>(_sdf, "speed", 0.5);
    this->pause = Param<double>(_sdf, "pause", 2.0);
    auto el = std::const_pointer_cast<sdf::Element>(_sdf)->FindElement("waypoint");
    while (el)
    {
      auto v = el->Get<gz::math::Vector3d>();
      this->pts.push_back(v);
      el = el->GetNextElement("waypoint");
    }
    if (this->pts.size() < 2)
      gzerr << "[ShuttleMover] needs at least two <waypoint>" << std::endl;
    // total route length (one way)
    for (size_t i = 1; i < this->pts.size(); ++i) this->len += (this->pts[i] - this->pts[i - 1]).Length();
    gzmsg << "[ShuttleMover] " << this->model.Name(_ecm) << ": " << this->pts.size()
          << " waypoints, " << this->len << " m, " << this->speed << " m/s" << std::endl;
  }

  void PreUpdate(const gz::sim::UpdateInfo &_info, gz::sim::EntityComponentManager &_ecm) override
  {
    if (_info.paused || this->pts.size() < 2 || this->len <= 0) return;
    const double t = SimSeconds(_info.simTime);
    const double legT = this->len / this->speed;
    const double period = 2 * (legT + this->pause);
    double ph = std::fmod(t, period);
    double s; int dir;
    if (ph < legT) { s = ph * this->speed; dir = 1; }
    else if (ph < legT + this->pause) { s = this->len; dir = -1; }
    else if (ph < 2 * legT + this->pause) { s = this->len - (ph - legT - this->pause) * this->speed; dir = -1; }
    else { s = 0; dir = 1; }
    // locate s on the polyline
    gz::math::Vector3d pos = this->pts.front(), d(1, 0, 0);
    double acc = 0;
    for (size_t i = 1; i < this->pts.size(); ++i)
    {
      double L = (this->pts[i] - this->pts[i - 1]).Length();
      if (acc + L >= s || i + 1 == this->pts.size())
      {
        double f = L > 0 ? std::clamp((s - acc) / L, 0.0, 1.0) : 0.0;
        pos = this->pts[i - 1] + (this->pts[i] - this->pts[i - 1]) * f;
        d = (this->pts[i] - this->pts[i - 1]) * dir;
        break;
      }
      acc += L;
    }
    double yaw = std::atan2(d.Y(), d.X());
    this->model.SetWorldPoseCmd(_ecm, gz::math::Pose3d(pos.X(), pos.Y(), pos.Z(), 0, 0, yaw));
  }

private:
  gz::sim::Model model{gz::sim::kNullEntity};
  std::vector<gz::math::Vector3d> pts;
  double speed{0.5}, pause{2.0}, len{0};
};

}  // namespace inspection

GZ_ADD_PLUGIN(inspection::InspectionPatrol, gz::sim::System,
              inspection::InspectionPatrol::ISystemConfigure,
              inspection::InspectionPatrol::ISystemPreUpdate)
GZ_ADD_PLUGIN(inspection::ShuttleMover, gz::sim::System,
              inspection::ShuttleMover::ISystemConfigure,
              inspection::ShuttleMover::ISystemPreUpdate)
