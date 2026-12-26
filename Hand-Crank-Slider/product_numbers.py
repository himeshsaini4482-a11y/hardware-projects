"""Shared dimensions for a printable hand-cranked slider-crank; lengths in mm."""
from math import pi, sin, cos, sqrt

# User requirement and linkage geometry
STROKE = 40.0
CRANK_R = STROKE/2.0
ROD_L = 80.0                    # four times crank radius; avoids near-toggle angles

def slider_x(theta):
    """In-line slider position for crank angle theta in the X-Z side plane."""
    return CRANK_R*cos(theta)+sqrt(ROD_L**2-(CRANK_R*sin(theta))**2)

# FDM fits (assumptions; test on the target printer)
RUNNING_CLEARANCE = 0.35        # per side, printed sliding faces
PIN_CLEARANCE_D = 0.35          # diametral allowance over M3 pivot shank
MIN_WALL = 2.4

# Bought generic steel M3 screws + hex nuts
PIVOT_D = 3.0
PIVOT_SCREW_LENGTHS = (25.0, 35.0, 25.0)  # crank axle, crank/rod, rod/slider
PIVOT_COUNT = 3

# One product frame: X travel, Y width/outboard, Z up; base bottom z=0.
BASE_X0, BASE_X1 = -45.0, 126.0
BASE_Y0, BASE_Y1 = -55.0, 35.0
BASE_THICK = 6.0
BASE_SIZE = (BASE_X1-BASE_X0, BASE_Y1-BASE_Y0, BASE_THICK)
BASE_AT = (BASE_X0, BASE_Y0, 0.0)

# Slider guide and platform; the carriage rests on the base while rails enter its open-bottom channels.
RAIL_CENTRE_Y = 8.5
RAIL_W, RAIL_H = 4.5, 5.0   # stem width and total height
RAIL_HEAD_W, RAIL_HEAD_H = 7.0, 2.4  # T-head captures carriage against lift
RAIL_X0, RAIL_X1 = 30.0, 125.0
RAIL_LEN = RAIL_X1-RAIL_X0
RAIL_TOP_Z = BASE_THICK+RAIL_H
CARRIAGE_X, CARRIAGE_Y, CARRIAGE_T = 48.0, 40.0, 8.0
CARRIAGE_Z = BASE_THICK
CARRIAGE_TOP_Z = CARRIAGE_Z+CARRIAGE_T
CARRIAGE_X_MIN, CARRIAGE_X_MAX = ROD_L-CRANK_R, ROD_L+CRANK_R
CARRIAGE_AT_START = (CARRIAGE_X_MAX, 0.0, CARRIAGE_Z)

# Main pivot support and linkage planes, offset along Y to prevent rod/arm collision.
PIVOT_X, PIVOT_Y = 0.0, -45.0
PIVOT_Z = 52.0
SUPPORT_T, SUPPORT_X, SUPPORT_H = 8.0, 16.0, 56.0
CRANK_Y, CRANK_T = -32.5, 6.0
ROD_Y, ROD_T = -8.5, 6.0
LINK_Y = ROD_Y
CRANK_W = 8.4                  # in-plane arm width
CRANK_ARM_R = 32.0
CRANK_HUB_R = 7.0
CRANK_PIN_R = CRANK_R
ROD_W, ROD_END_R = 8.0, 5.5
ROD_HOLE_D = PIVOT_D+PIN_CLEARANCE_D
CRANK_HOLE_D = PIVOT_D+PIN_CLEARANCE_D

# Tangential cross-grip lies in the crank plane; it stays clear of the pivot support and rod.
GRIP_R, GRIP_D, GRIP_L = 32.0, 14.0, 30.0

# Carriage ear rises from platform to the slider pivot in rod plane.
LUG_Y, LUG_T, LUG_X_T = -20.0, 6.0, 8.5
SLIDER_PIN_Z = PIVOT_Z

# Whole-turn geometry and assembly clearances.
xs = [slider_x(2*pi*i/3600) for i in range(3601)]
assert abs(max(xs)-min(xs)-STROKE) < 1e-8
assert ROD_L > CRANK_R
assert RAIL_X0 <= CARRIAGE_X_MIN-CARRIAGE_X/2-1.0
assert RAIL_X1 >= CARRIAGE_X_MAX+CARRIAGE_X/2+1.0
assert PIVOT_Z-CRANK_R-ROD_END_R > BASE_THICK       # rod clears base at low crank angle
assert PIVOT_Z-CRANK_R-ROD_END_R > CARRIAGE_TOP_Z   # rod clears carriage through revolution
GRIP_SWEEP_R = sqrt(GRIP_R**2+(GRIP_L/2)**2)+GRIP_D/2
assert PIVOT_Z-GRIP_SWEEP_R >= BASE_THICK+2.0 # handle clears base through the full turn
assert abs(CRANK_Y-ROD_Y) > (CRANK_T+ROD_T)/2     # separate crank and rod planes
assert CRANK_Y-GRIP_D/2 >= PIVOT_Y+SUPPORT_T/2+1.0  # grip clears the support tower through its sweep
assert (RAIL_HEAD_W-(RAIL_W+0.7))/2 >= 0.8  # positive retaining lip on each side
assert CARRIAGE_Y/2-(RAIL_CENTRE_Y+(RAIL_HEAD_W+0.7)/2) >= MIN_WALL
assert CARRIAGE_T-(RAIL_TOP_Z+RUNNING_CLEARANCE-CARRIAGE_Z) >= MIN_WALL
assert ROD_HOLE_D > PIVOT_D

if __name__ == "__main__":
    print(f"Full-turn slider stroke: {max(xs)-min(xs):.3f} mm; range {min(xs):.3f}..{max(xs):.3f} mm")
    print(f"Rod/crank ratio: {ROD_L/CRANK_R:.2f}")
    print(f"Crank pin/rod plane gap: {abs(CRANK_Y-ROD_Y)-(CRANK_T+ROD_T)/2:.1f} mm")
    print(f"Rod underside clearance over carriage: {PIVOT_Z-CRANK_R-ROD_END_R-CARRIAGE_TOP_Z:.1f} mm")
    print(f"Handle full-sweep underside clearance over base: {PIVOT_Z-GRIP_SWEEP_R-BASE_THICK:.2f} mm")
