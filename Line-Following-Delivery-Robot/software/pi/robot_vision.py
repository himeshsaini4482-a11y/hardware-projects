#!/usr/bin/env python3
"""Prototype vision/supervisor for the segregated line-following course.

Pi -> Teensy USB serial protocol (115200 baud):
  ARM\n
  CMD,<left_mm_s>,<right_mm_s>\n   (20 Hz nominal; zero velocities hold the robot)
  DISARM\n
Teensy -> Pi:
  STAT,<safety_ok 0/1>,<armed 0/1>,<command_fresh 0/1>,<mean_speed_mps>\n
All image thresholds, camera pose and curvature calibration are provisional.
Do not use this prototype on a live factory route or near people.
"""

from __future__ import annotations

import argparse
import dataclasses
import enum
import math
import signal
import sys
import time
from typing import Optional, Tuple

import cv2
import numpy as np
import serial
from picamera2 import Picamera2

MAX_SPEED_MPS = 10.0 / 3.6
MAX_LAT_ACCEL_MPS2 = 0.20 * 9.81
TRACK_M = 0.542
RED_HOLD_S = 10.0
FLAG_CLEAR_S = 1.0
LINE_REACQUIRE_S = 0.50
COMMAND_PERIOD_S = 0.05


@dataclasses.dataclass
class LineObservation:
    valid: bool
    confidence: float
    offset_norm: float
    heading_proxy: float
    curvature_proxy_1pm: float


@dataclasses.dataclass
class VisionObservation:
    line: LineObservation
    red_flag: bool
    red_pixels: int


@dataclasses.dataclass
class Decision:
    left_mps: float = 0.0
    right_mps: float = 0.0
    arm: bool = False
    disarm: bool = False
    mode: str = "WAIT_SAFETY"


class Mode(enum.Enum):
    WAIT_SAFETY = 0
    FOLLOW = 1
    RED_STOP = 2
    LOST_LINE = 3
    FAULT = 4


class Supervisor:
    """Fail-closed state machine; motion only follows valid safety and vision data."""

    def __init__(self) -> None:
        self.mode = Mode.WAIT_SAFETY
        self._safety_prev = False
        self._line_good_since: Optional[float] = None
        self._flag_clear_since: Optional[float] = None
        self._stop_started: Optional[float] = None
        self._armed = False

    @staticmethod
    def _zero(mode: Mode, arm: bool = False, disarm: bool = False) -> Decision:
        return Decision(0.0, 0.0, arm, disarm, mode.name)

    def update(self, now: float, safety_ok: bool, obs: VisionObservation) -> Decision:
        if not safety_ok:
            was_armed = self._armed
            self._armed = False
            self.mode = Mode.WAIT_SAFETY
            self._line_good_since = None
            self._flag_clear_since = None
            self._stop_started = None
            self._safety_prev = False
            return self._zero(self.mode, disarm=was_armed)

        if not self._safety_prev:
            self._line_good_since = None
            self._armed = False
        self._safety_prev = True

        line_good = obs.line.valid and obs.line.confidence >= 0.60
        if line_good:
            if self._line_good_since is None:
                self._line_good_since = now
        else:
            self._line_good_since = None

        # A red flag has priority over line reacquisition in every run state.
        if obs.red_flag and self.mode != Mode.RED_STOP:
            self.mode = Mode.RED_STOP
            self._stop_started = now
            self._flag_clear_since = None
            return self._zero(self.mode)

        if self.mode in (Mode.WAIT_SAFETY, Mode.LOST_LINE, Mode.FAULT):
            if line_good and self._line_good_since is not None and now - self._line_good_since >= LINE_REACQUIRE_S:
                self.mode = Mode.FOLLOW
                self._armed = True
                return self._zero(self.mode, arm=True)
            self.mode = Mode.WAIT_SAFETY if not self._armed else Mode.LOST_LINE
            return self._zero(self.mode)

        if self.mode == Mode.FOLLOW:
            if not line_good:
                self.mode = Mode.LOST_LINE
                self._armed = False
                return self._zero(self.mode, disarm=True)
            return self._wheel_command(obs.line)

        if self.mode == Mode.RED_STOP:
            if self._stop_started is None:
                self._stop_started = now
            if obs.red_flag:
                self._flag_clear_since = None
            elif self._flag_clear_since is None:
                self._flag_clear_since = now
            stop_elapsed = now - self._stop_started
            clear_elapsed = 0.0 if self._flag_clear_since is None else now - self._flag_clear_since
            if stop_elapsed >= RED_HOLD_S and clear_elapsed >= FLAG_CLEAR_S and line_good:
                self.mode = Mode.FOLLOW
                if not self._armed:
                    self._armed = True
                    return self._zero(self.mode, arm=True)
                return self._wheel_command(obs.line)
            # Stay in RED_STOP if line is temporarily lost; do not erase the
            # minimum stop time or allow a later line reacquisition to bypass it.
            return self._zero(self.mode)

        return self._zero(Mode.FAULT, disarm=True)

    def _wheel_command(self, line: LineObservation) -> Decision:
        # Curvature is a calibrated ground-plane estimate. The proxy is deliberately
        # conservative until camera height, pitch and intrinsics are measured.
        kappa = line.curvature_proxy_1pm
        speed = MAX_SPEED_MPS
        if abs(kappa) > 1.0e-3:
            speed = min(speed, math.sqrt(MAX_LAT_ACCEL_MPS2 / abs(kappa)))
        speed *= max(0.35, min(1.0, line.confidence))
        half_track = TRACK_M / 2.0
        left = speed * (1.0 - kappa * half_track)
        right = speed * (1.0 + kappa * half_track)
        peak = max(abs(left), abs(right))
        if peak > MAX_SPEED_MPS:
            scale = MAX_SPEED_MPS / peak
            left *= scale
            right *= scale
        return Decision(left, right, mode=self.mode.name)


def detect_line(frame_bgr: np.ndarray) -> LineObservation:
    """Find a dark line in several lower-image scan rows.

    This is an initial prototype detector for a black line on a light floor. It
    needs camera/floor calibration and recorded-course testing before use.
    """
    height, width = frame_bgr.shape[:2]
    gray = cv2.cvtColor(frame_bgr, cv2.COLOR_BGR2GRAY)
    roi_y0 = int(height * 0.42)
    roi = gray[roi_y0:int(height * 0.97), :]
    roi = cv2.GaussianBlur(roi, (5, 5), 0)
    mask = cv2.adaptiveThreshold(
        roi, 255, cv2.ADAPTIVE_THRESH_GAUSSIAN_C, cv2.THRESH_BINARY_INV, 31, 10
    )
    scan_fracs = (0.18, 0.36, 0.55, 0.74, 0.92)
    centres = []
    for frac in scan_fracs:
        y = min(mask.shape[0] - 1, int(mask.shape[0] * frac))
        xs = np.flatnonzero(mask[y] != 0)
        if 4 <= len(xs) <= int(width * 0.30):
            centres.append(float(np.median(xs)) / max(width - 1, 1))
    confidence = len(centres) / float(len(scan_fracs))
    if len(centres) < 3:
        return LineObservation(False, confidence, 0.0, 0.0, 0.0)

    offset = centres[-1] - 0.5
    heading = centres[-1] - centres[0]
    # Camera-to-ground scale is not calibrated yet. This proxy must be fitted on
    # the actual route and camera pose before the lateral-acceleration cap is trusted.
    curvature = max(-2.0, min(2.0, 2.0 * heading + 0.8 * offset))
    return LineObservation(True, confidence, offset, heading, curvature)


def detect_red_flag(frame_bgr: np.ndarray) -> Tuple[bool, int]:
    """Detect a large red target; range and confidence require physical validation."""
    height, width = frame_bgr.shape[:2]
    hsv = cv2.cvtColor(frame_bgr, cv2.COLOR_BGR2HSV)
    roi = hsv[int(height * 0.05):int(height * 0.82), :]
    low_red = cv2.inRange(roi, np.array((0, 100, 80)), np.array((10, 255, 255)))
    high_red = cv2.inRange(roi, np.array((170, 100, 80)), np.array((179, 255, 255)))
    mask = cv2.bitwise_or(low_red, high_red)
    mask = cv2.morphologyEx(mask, cv2.MORPH_OPEN, np.ones((3, 3), np.uint8))
    contours, _ = cv2.findContours(mask, cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_SIMPLE)
    best = 0
    for contour in contours:
        area = int(cv2.contourArea(contour))
        if area < 800:
            continue
        x, y, w, h = cv2.boundingRect(contour)
        aspect = w / float(max(h, 1))
        if 0.35 <= aspect <= 2.8 and y < int(roi.shape[0] * 0.90):
            best = max(best, area)
    # A solid 300 x 300 mm red flag should create a substantial blob; exact pixel
    # threshold depends on camera pose, light and range and is not yet proven at 7 m.
    min_area = max(800, int(width * height * 0.0008))
    return best >= min_area, best


def encode_command(left_mps: float, right_mps: float) -> bytes:
    left_mm_s = int(round(max(-MAX_SPEED_MPS, min(MAX_SPEED_MPS, left_mps)) * 1000.0))
    right_mm_s = int(round(max(-MAX_SPEED_MPS, min(MAX_SPEED_MPS, right_mps)) * 1000.0))
    return f"CMD,{left_mm_s},{right_mm_s}\n".encode("ascii")


def read_teensy_status(ser: serial.Serial) -> Optional[bool]:
    """Return safety_ok from the latest STAT line, or None when no status arrives."""
    safe = None
    while ser.in_waiting:
        line = ser.readline().decode("ascii", errors="ignore").strip()
        fields = line.split(",")
        if len(fields) >= 4 and fields[0] == "STAT":
            safe = fields[1] == "1"
    return safe


def run(port: str, camera_fps: int = 30) -> None:
    ser = serial.Serial(port, 115200, timeout=0.02, write_timeout=0.05)
    camera = Picamera2()
    camera.configure(camera.create_video_configuration(
        main={"size": (1280, 720), "format": "RGB888"},
        controls={"FrameRate": camera_fps},
    ))
    camera.start()
    supervisor = Supervisor()
    safety_ok = False
    last_status = time.monotonic()
    last_send = 0.0
    armed_sent = False
    try:
        while True:
            now = time.monotonic()
            new_safety = read_teensy_status(ser)
            if new_safety is not None:
                safety_ok = new_safety
                last_status = now
            if now - last_status > 0.75:
                safety_ok = False
                ser.write(b"DISARM\n")

            frame = camera.capture_array()
            # Picamera2 RGB888 produces RGB; OpenCV processing below is explicitly BGR.
            frame_bgr = cv2.cvtColor(frame, cv2.COLOR_RGB2BGR)
            line = detect_line(frame_bgr)
            red, red_pixels = detect_red_flag(frame_bgr)
            obs = VisionObservation(line=line, red_flag=red, red_pixels=red_pixels)
            decision = supervisor.update(now, safety_ok, obs)
            if decision.disarm:
                ser.write(b"DISARM\n")
                armed_sent = False
            if decision.arm and not armed_sent:
                ser.write(b"ARM\n")
                armed_sent = True
            if now - last_send >= COMMAND_PERIOD_S:
                ser.write(encode_command(decision.left_mps, decision.right_mps))
                last_send = now
            time.sleep(0.005)
    except KeyboardInterrupt:
        ser.write(b"DISARM\n")
        ser.write(encode_command(0.0, 0.0))
    finally:
        camera.stop()
        ser.close()


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("--port", default="/dev/ttyACM0", help="Teensy USB serial port")
    parser.add_argument("--fps", type=int, default=30)
    args = parser.parse_args()
    run(args.port, args.fps)


if __name__ == "__main__":
    main()
