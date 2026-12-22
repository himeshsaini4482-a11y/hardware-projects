# Raspberry Pi vision controller

`robot_vision.py` is the Pi 5 camera/perception process. It detects the black line and red flag, applies a curvature-based speed cap, and sends signed left/right wheel-speed targets to the Teensy over USB serial.

## Install on Raspberry Pi OS Bookworm

Install the camera and OpenCV packages from the OS repositories (Picamera2 is not reliably installable from PyPI):

```bash
sudo apt update
sudo apt install -y python3-picamera2 python3-opencv python3-serial
```

Then connect the Camera Module 3 Wide using the Pi 5 22-pin to camera 15-pin CSI cable. Connect the Pi USB-A host port to the Teensy 4.1 micro-USB port. The Pi powers the Teensy over USB; 5 V also enters the Pi through GPIO header pins 2/4 from the buck converter, with ground on pins 6/9. Check polarity before connecting battery power.

Run only on the segregated test route:

```bash
python3 software/pi/robot_vision.py --port /dev/ttyACM0 --fps 30
```

## Serial protocol

At 115200 baud the Pi sends `ARM`, `DISARM`, and repeated `CMD,<left_mm_s>,<right_mm_s>` lines. The Teensy returns `STAT,<safety_ok>,<armed>,<command_fresh>,<mean_speed_mps>`. If the Pi stops sending commands for 250 ms, the Teensy ramps to zero and disarms. A red flag produces zero-speed commands for at least 10 s; the Pi resumes only after the flag is absent for 1 s and the line is reacquired.

## Calibration and required tests

The default image threshold, red-area threshold, camera pose, line-curvature proxy, speed gains, motor direction signs and encoder counts/revolution are provisional. Calibrate them with the robot raised on stands, then on a taped indoor course. Verify the camera sees the 300 × 300 mm red panel at 7 m, the 25 mm line under glare/shadow, actual stop distance from 10 km/h, and motor-bus voltage during every braking and E-stop test. Do not use this prototype around people or in a live factory route. The EV200/PNOZ feedback and battery-fuse-holder holds in the wiring schematic must be resolved before powered traction testing.
