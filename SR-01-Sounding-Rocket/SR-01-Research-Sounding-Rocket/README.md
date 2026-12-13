# SR-01 Research Sounding Rocket

**A single-stage, G-class educational sounding rocket designed, simulated and optimized entirely in OpenRocket.**

![SR-01 in OpenRocket](images/rocket_design.png)

*SR-01 in OpenRocket 24.12: component tree and side profile with CG (blue) and CP (red). The window shows the alternative G54W configuration; the primary configuration is G80-9.*

> [!WARNING]
> **Conceptual, simulation-only project.** Every performance figure here is an OpenRocket *prediction*. SR-01 has not been built, ground-tested or flown. Do not treat these numbers as verified flight performance.

---

## Overview
SR-01 carries a 90 g simulated scientific instrument in a dedicated payload bay to roughly 650 m and recovers it under a parachute. The whole engineering workflow was done in **OpenRocket**:
- the model;
- motor selection from OpenRocket's motor database;
- stability and aerodynamics;
- baseline, environmental, alternative-motor and Monte Carlo flight simulations;
- fin-flutter screening;
- data export and the printed design report.

## Objectives
- Carry a simulated instrument payload in a dedicated payload bay.
- Use conventional model-rocket construction and a commercial motor from the OpenRocket database, within the NAR Model Rocket Safety Code (≤ 1500 g, ≤ 160 N·s).
- Stability of 1–2 cal in calm air, and never below 1 cal in powered flight, including in crosswind.
- Rail exit ≥ 15 m/s, parachute deployment near apogee, landing at 3.5–5 m/s.
- Subsonic flight (Mach < 0.8), fin flutter margin ≥ 1.5.

## Rocket specifications (final design)
| Item | Value |
|:--|:--|
| Length / diameter | 837.7 mm / 56.31 mm (BT-70), 14.9 calibers |
| Nose cone | FlisKits NCB-70AD balsa tangent ogive, 211.6 mm (3.76:1) |
| Payload bay | Estes BT-70H 181.6 mm, 100 mm coupler, birch bulkhead, 90 g instrument mass (assumed) |
| Booster | Estes BT-70 444.5 mm, 29 mm × 160 mm motor mount, 3 birch centering rings |
| Fins | 3 × birch plywood 3.2 mm, airfoiled; root 110, tip 45, span 78, sweep 55 mm |
| Motor | **Cesaroni 93G80-14A** (OpenRocket database): 94.39 N·s, 84.04 N avg, 1.122 s burn, delay set to 9 s |
| Recovery | 760 mm round parachute (Cd 0.8 assumed), 2.5 m Kevlar shock cord, Nomex protector; motor ejection |
| Launch rail | 2.44 m (8 ft) 1010 rail, two rail buttons |
| Mass | 397.0 g empty, 540.2 g at launch, 483.8 g after burnout |
| CG / CP (rail exit) | 555.8 mm / 674.9 mm from the nose tip |

## Engineering methodology
1. **Initial design:** airframe sized around a 29 mm G motor, using real parts from OpenRocket's component database (Estes BT-70 tubes, FlisKits nose cone).
2. **OpenRocket model:** every structural, payload and recovery component placed and massed, plus a 10 % build allowance.
3. **Motor selection:** 52 database G motors fit the mount. The G80 was chosen for thrust, a matching delay and a model-rocket propellant mass.
4. **Stability:** CG and CP through the flight, in calm air and in wind.
5. **Aerodynamics:** Cd against Mach number, drag, and the fin and nose contributions.
6. **Flight simulation:** baseline, environmental matrix (wind 0/4/8 m/s, −5 °C to 38 °C, 0 m and 1500 m sites, tilted rail), rail length and an alternative motor.
7. **Monte Carlo dispersion:** 150 flights at 4 m/s and 100 at 8 m/s. Fin flutter screening.
8. **Optimization:** three iterations, each re-simulated; the baseline is preserved for comparison.

## Simulation results (OpenRocket predictions)
| Run | Condition (2.44 m rail) | Apogee | Max velocity | Min stability | Deploy speed | Descent / ground hit | Drift |
|:--|:--|--:|--:|--:|--:|--:|--:|
| F0 | calm, 15 °C | **659.7 m** | 159.9 m/s (M 0.47) | 2.11 cal | 4.71 m/s | 4.62 m/s | 0.5 m |
| F1 | 4 m/s wind | 652.3 m | 159.5 m/s | 1.42 cal | 6.26 m/s | 5.92 m/s | 482.6 m |
| F2 | 8 m/s wind | 640.4 m | 159.0 m/s | 1.05 cal | 7.25 m/s | 8.39 m/s | 1007 m |
| F3 | 4 m/s, 38 °C | 677.2 m | 160.5 m/s | 1.46 cal | 7.98 m/s | 6.54 m/s | 484.1 m |
| F4 | 4 m/s, 1500 m site | 719.6 m | 161.9 m/s | 1.47 cal | 12.0 m/s | 6.46 m/s | 472.6 m |
| F5 | 4 m/s, −5 °C, rail 5° | 614.2 m | 158.5 m/s | 1.36 cal | 11.29 m/s | 5.55 m/s | 374.8 m |
| M1 | AeroTech G54W-10, 4 m/s | 560.3 m | 129.8 m/s | 1.41 cal | 13.7 m/s | 6.61 m/s | 394.9 m |

Baseline (before optimization, calm): 636.5 m apogee; the parachute opened at **25.1 m/s** before apogee; 1.38 cal static margin.

**Monte Carlo at 4 m/s** (150 flights):
- apogee 649.3 ± 11.0 m (p5–p95 630–666 m);
- minimum stability 1.18 cal, with 0 flights below 1 cal;
- landing p95 605.5 m from the pad.

![Flight simulation graphs](images/simulation_graphs.png)

| Stability through the flight | Landing dispersion, 4 m/s |
|:--:|:--:|
| ![Stability](images/stability_visualization.png) | ![Dispersion](images/dispersion_4mps.png) |

![Trajectory](images/flight_simulation.png)

## Key findings
- **Crosswind at rail exit is the governing stability case, not propellant burn.** The margin rises from 2.11 to 2.53 cal as the propellant burns. In crosswind it drops to 1.42 cal at 4 m/s and 1.05 cal at 8 m/s.
- **The static margin alone was misleading.** The baseline's 1.38 cal fell to 0.89 cal in 4 m/s wind. The fixes were larger airfoiled fins (60 → 78 mm span) and a 2.44 m rail (rail exit 19.9 → 26.2 m/s).
- **The delay matters:** 7 s opened the chute at 25.1 m/s; 9 s opens it at 4.7 m/s, 0.35 s before apogee.
- **Wind limit 4 m/s.** At 8 m/s, 44 % of dispersed flights left the rail below 1 cal, so SR-01 is flagged as not acceptable above 4 m/s.
- **Drift is the main recovery constraint:** about 480 m at 4 m/s (up to 671 m in Monte Carlo). A field of at least 700 m downwind is needed.
- Subsonic (Mach ≤ 0.49); fin flutter margin 1.61; within the NAR model-rocket limits (540 g, 94.4 N·s, 56.4 g propellant).

## Repository structure
```
SR-01-Research-Sounding-Rocket/
├── README.md
├── SR-01-Technical-Report.pdf          Full technical report (16 sections)
├── design/
│   ├── SR-01.ork                       Final OpenRocket model with all simulations
│   └── SR-01_baseline.ork              Original design and baseline simulation, kept for comparison
├── simulations/
│   ├── flight_results.csv              OpenRocket time-series export, final design, 4 m/s (F1)
│   ├── baseline_flight_data.csv        OpenRocket time-series export, baseline (S1)
│   ├── environment_comparison.csv      Every final-design run and its conditions
│   ├── design_iterations.csv           The four design iterations
│   └── simulation_summary.pdf
├── analysis/
│   ├── stability_analysis.pdf
│   ├── aerodynamic_analysis.pdf
│   ├── design_validation.pdf
│   └── openrocket_design_report.pdf    OpenRocket's own report: drawing, parts list, 1:1 templates
└── images/
    ├── rocket_design.png               OpenRocket window screenshot
    ├── component_breakdown.png         OpenRocket window screenshot (component tree + profile)
    ├── stability_visualization.png
    ├── flight_simulation.png
    ├── simulation_graphs.png
    ├── aerodynamics_graphs.png
    ├── baseline_flight_graphs.png
    ├── dispersion_4mps.png
    └── dispersion_8mps.png
```

## Software requirement
- **OpenRocket 24.12** or later (free, open source): https://openrocket.info. It needs Java, which the official installers include.

## Opening the model
1. Install OpenRocket 24.12.
2. **File → Open** and select `design/SR-01.ork`.
3. **Rocket design** tab: the component tree and side profile with CG and CP. In **Flight configuration**, select `[93G80-14A-9]` (primary) or `[G54W-10]` (alternative).
4. **Flight simulations** tab: select all and press **Run simulations** to reproduce the results. Turbulence is random, so re-runs differ by a few metres.
5. Open `design/SR-01_baseline.ork` the same way to see the original design.

> [!NOTE]
> In `SR-01.ork`, the simulation named "S1 Baseline" now runs on the final geometry, because OpenRocket simulations always use the current rocket. The true baseline result is saved in `SR-01_baseline.ork`.

## Limitations and disclaimer
- **Simulation only.** Values come from OpenRocket's Barrowman aerodynamics and 6-DOF model, typically within 10–15 % of real flights for well-built rockets. Nothing has been flight-tested.
- **Assumed:** instrument 90 g, motor retainer 18 g, Nomex 12 g, build allowance 36 g, parachute Cd 0.8, ISA atmosphere, launch latitude 28.6°.
- **Not modelled:** structural strength of the paper airframe and fin joints, ejection-charge sizing, parachute opening shock, motor thrust scatter, separation dynamics. The flutter margin is a screening estimate.
- **Images:**
  - `rocket_design.png` and `component_breakdown.png` are the same OpenRocket window view. The integration could not change the window's view or selected configuration; the full component breakdown is the parts list in `analysis/openrocket_design_report.pdf`.
  - The graph PNGs were plotted from OpenRocket simulation data by Forge's OpenRocket integration.
  - The PDF analyses were typeset from OpenRocket outputs. OpenRocket's own report covers the design and templates, not analysis write-ups.
- **Regulations:** check your national rocketry code, club rules and airspace law (for example FAA Part 101 in the US) before building or flying anything. Reloadable motors may need certification or a minimum age.

*Prepared with Forge (AI engineering assistant) using OpenRocket 24.12. Revision A, December 2026.*
