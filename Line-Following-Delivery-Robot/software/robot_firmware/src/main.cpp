#include <Arduino.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "control_core.h"

// Teensy 4.1 pins from PJRC pinout card; verify on the built harness.
static const uint8_t ENC_A[4] = {2, 4, 6, 8};
static const uint8_t ENC_B[4] = {3, 5, 7, 9};
static const uint8_t PWM_PIN[4] = {14, 15, 16, 17};
static const uint8_t DIR_PIN[4] = {22, 23, 24, 25};
static const uint8_t SAFETY_OK_PIN = 30; // active-low through VO617A
static const int8_t MOTOR_SIGN[4] = {1, 1, -1, -1}; // verify wheels on stands
static const int8_t ENCODER_SIGN[4] = {1, 1, -1, -1}; // verify direction during bring-up

static constexpr float kWheelDiameterM = 0.080f;
static constexpr float kTrackM = 0.542f; // measured from WheelLF/RF centers in CAD
static constexpr float kCountsPerWheelRev = 464.64f; // N23; bench calibration required
static constexpr float kMaxSpeedMps = 2.77778f; // 10 km/h target
static constexpr float kNoLoadSpeedMps = 4.18879f; // 1000 rpm × 80 mm wheel, N29/C70
static constexpr float kMaxAccelMps2 = 0.40f; // provisional smooth start
static constexpr float kMaxDecelMps2 = 1.00f; // A14, controlled braking limit
static constexpr float kMaxLatAccelMps2 = 1.962f; // A3/R8
static constexpr uint32_t kCommandTimeoutMs = 250;
static constexpr uint32_t kControlPeriodMs = 20;
static constexpr uint16_t kPwmMax = 900; // leave driver input headroom
static constexpr float kKp = 170.0f; // provisional; tune on stands with current limits
static constexpr float kKi = 20.0f;  // provisional; tune on stands with current limits

static volatile int32_t encoderTicks[4] = {0, 0, 0, 0};
static volatile uint8_t encoderPrev[4] = {0, 0, 0, 0};
static const int8_t kQuadTable[16] = {0, -1, 1, 0, 1, 0, 0, -1,
                                     -1, 0, 0, 1, 0, 1, -1, 0};
static float targetMps[4] = {0, 0, 0, 0};
static float rampedMps[4] = {0, 0, 0, 0};
static float measuredMps[4] = {0, 0, 0, 0};
static float integral[4] = {0, 0, 0, 0};
static int32_t priorTicks[4] = {0, 0, 0, 0};
static uint32_t stallSinceMs[4] = {0, 0, 0, 0};
static bool armed = false;
static bool haveCommand = false;
static uint32_t lastCommandMs = 0;
static uint32_t lastControlMs = 0;
static uint32_t lastStatusMs = 0;
static char rxLine[64];
static uint8_t rxLength = 0;

static inline uint8_t readQuadrature(uint8_t i) {
  return (static_cast<uint8_t>(digitalRead(ENC_A[i])) << 1) |
         static_cast<uint8_t>(digitalRead(ENC_B[i]));
}

static inline void updateEncoder(uint8_t i) {
  const uint8_t current = readQuadrature(i);
  const uint8_t previous = encoderPrev[i];
  encoderTicks[i] += kQuadTable[(previous << 2) | current];
  encoderPrev[i] = current;
}

void isrLFA() { updateEncoder(0); }
void isrLFB() { updateEncoder(0); }
void isrLRA() { updateEncoder(1); }
void isrLRB() { updateEncoder(1); }
void isrRFA() { updateEncoder(2); }
void isrRFB() { updateEncoder(2); }
void isrRRA() { updateEncoder(3); }
void isrRRB() { updateEncoder(3); }

static bool safetyOk() { return digitalRead(SAFETY_OK_PIN) == LOW; }

static void setBridge(uint8_t i, float command) {
  const float signedCommand = command * static_cast<float>(MOTOR_SIGN[i]);
  const bool forward = signedCommand >= 0.0f;
  const uint16_t duty = static_cast<uint16_t>(clampFloat(std::fabs(signedCommand), 0.0f,
                                                         static_cast<float>(kPwmMax)));
  digitalWrite(DIR_PIN[i], forward ? HIGH : LOW);
  analogWrite(PWM_PIN[i], duty);
}

static float updateWheelController(uint8_t i, float dt_s) {
  const float error = rampedMps[i] - measuredMps[i];
  integral[i] = clampFloat(integral[i] + error * kKi * dt_s, -250.0f, 250.0f);
  const float feedForward = (rampedMps[i] / kNoLoadSpeedMps) * kPwmMax;
  const float output = feedForward + (kKp * error) + integral[i];
  return clampFloat(output, -static_cast<float>(kPwmMax), static_cast<float>(kPwmMax));
}

static void applySafeStopImmediately() {
  for (uint8_t i = 0; i < 4; ++i) {
    targetMps[i] = 0.0f;
    rampedMps[i] = 0.0f;
    integral[i] = 0.0f;
    stallSinceMs[i] = 0;
    analogWrite(PWM_PIN[i], 0);
  }
  armed = false;
}

static void processLine(char *line) {
  if (strcmp(line, "ARM") == 0) {
    if (safetyOk()) {
      armed = true;
      haveCommand = false;
      lastCommandMs = millis();
      for (uint8_t i = 0; i < 4; ++i) targetMps[i] = 0.0f;
    }
    return;
  }
  if (strcmp(line, "DISARM") == 0) {
    armed = false;
    haveCommand = false;
    for (uint8_t i = 0; i < 4; ++i) targetMps[i] = 0.0f;
    return;
  }
  int leftMmS = 0;
  int rightMmS = 0;
  if (sscanf(line, "CMD,%d,%d", &leftMmS, &rightMmS) == 2) {
    if (!safetyOk() || !armed) return;
    targetMps[0] = clampFloat(leftMmS / 1000.0f, -kMaxSpeedMps, kMaxSpeedMps);
    targetMps[1] = targetMps[0];
    targetMps[2] = clampFloat(rightMmS / 1000.0f, -kMaxSpeedMps, kMaxSpeedMps);
    targetMps[3] = targetMps[2];
    lastCommandMs = millis();
    haveCommand = true;
  }
}

static void serviceSerial() {
  while (Serial.available() > 0) {
    const char c = static_cast<char>(Serial.read());
    if (c == '\r') continue;
    if (c == '\n') {
      rxLine[rxLength] = '\0';
      processLine(rxLine);
      rxLength = 0;
    } else if (rxLength < sizeof(rxLine) - 1) {
      rxLine[rxLength++] = c;
    } else {
      rxLength = 0; // discard overlong or corrupt command
    }
  }
}

static void sampleEncoders(float dt_s) {
  int32_t snapshot[4];
  noInterrupts();
  for (uint8_t i = 0; i < 4; ++i) snapshot[i] = encoderTicks[i];
  interrupts();
  const float circumference = PI * kWheelDiameterM;
  for (uint8_t i = 0; i < 4; ++i) {
    const int32_t delta = snapshot[i] - priorTicks[i];
    priorTicks[i] = snapshot[i];
    measuredMps[i] = ENCODER_SIGN[i] * (static_cast<float>(delta) / kCountsPerWheelRev) *
                     circumference / dt_s;
  }
}

static void controlTick(uint32_t now) {
  const float dt_s = kControlPeriodMs / 1000.0f;
  if (!safetyOk()) {
    applySafeStopImmediately();
    return;
  }
  const bool fresh = haveCommand && ((now - lastCommandMs) <= kCommandTimeoutMs);
  if (!fresh) {
    for (uint8_t i = 0; i < 4; ++i) targetMps[i] = 0.0f;
  }
  if (!armed) {
    for (uint8_t i = 0; i < 4; ++i) analogWrite(PWM_PIN[i], 0);
    return;
  }
  sampleEncoders(dt_s);
  for (uint8_t i = 0; i < 4; ++i) {
    rampedMps[i] = slewSpeed(rampedMps[i], targetMps[i], kMaxAccelMps2,
                             kMaxDecelMps2, dt_s);
    const float command = updateWheelController(i, dt_s);
    setBridge(i, command);
    const bool stallCondition = fresh && (fabsf(targetMps[i]) > 0.25f) &&
                                (fabsf(measuredMps[i]) < 0.05f) &&
                                (fabsf(command) > 350.0f);
    if (stallCondition) {
      if (stallSinceMs[i] == 0) stallSinceMs[i] = now;
      else if ((now - stallSinceMs[i]) >= 200) {
        applySafeStopImmediately();
        Serial.println("FAULT,STALL");
        return;
      }
    } else {
      stallSinceMs[i] = 0;
    }
  }
  if (!fresh) {
    bool stopped = true;
    for (uint8_t i = 0; i < 4; ++i) stopped = stopped && (fabsf(measuredMps[i]) < 0.03f);
    if (stopped) {
      for (uint8_t i = 0; i < 4; ++i) analogWrite(PWM_PIN[i], 0);
      armed = false;
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(SAFETY_OK_PIN, INPUT_PULLUP);
  analogWriteResolution(10);
  for (uint8_t i = 0; i < 4; ++i) {
    pinMode(ENC_A[i], INPUT);
    pinMode(ENC_B[i], INPUT);
    pinMode(PWM_PIN[i], OUTPUT);
    pinMode(DIR_PIN[i], OUTPUT);
    analogWriteFrequency(PWM_PIN[i], 20000);
    analogWrite(PWM_PIN[i], 0);
    encoderPrev[i] = readQuadrature(i);
  }
  attachInterrupt(digitalPinToInterrupt(ENC_A[0]), isrLFA, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENC_B[0]), isrLFB, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENC_A[1]), isrLRA, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENC_B[1]), isrLRB, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENC_A[2]), isrRFA, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENC_B[2]), isrRFB, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENC_A[3]), isrRRA, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENC_B[3]), isrRRB, CHANGE);
  lastControlMs = millis();
  lastStatusMs = millis();
}

void loop() {
  serviceSerial();
  const uint32_t now = millis();
  if ((now - lastControlMs) >= kControlPeriodMs) {
    lastControlMs = now;
    controlTick(now);
  }
  if ((now - lastStatusMs) >= 250) {
    lastStatusMs = now;
    Serial.print("STAT,");
    Serial.print(safetyOk() ? 1 : 0);
    Serial.print(',');
    Serial.print(armed ? 1 : 0);
    Serial.print(',');
    Serial.print(haveCommand && ((now - lastCommandMs) <= kCommandTimeoutMs) ? 1 : 0);
    Serial.print(',');
    Serial.println((fabsf(measuredMps[0]) + fabsf(measuredMps[1]) + fabsf(measuredMps[2]) + fabsf(measuredMps[3])) * 0.25f, 3);
  }
}
