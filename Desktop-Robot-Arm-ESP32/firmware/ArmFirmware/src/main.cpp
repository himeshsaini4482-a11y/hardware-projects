#include <Arduino.h>
#include <ESP32Servo.h>
#include "pins.h"
#include "arm_protocol.h"

namespace {
constexpr unsigned long kMotionPeriodMs = 20;
constexpr float kStepPerTickDeg = 1.0F;
constexpr std::size_t kLineCapacity = 96;
constexpr int kServoMinUs = 500;
constexpr int kServoMaxUs = 2500;

const int kServoPins[arm::kChannelCount] = {
    PIN_BASE_PWM, PIN_SHOULDER_PWM, PIN_ELBOW_PWM, PIN_GRIPPER_PWM
};
Servo servos[arm::kChannelCount];
arm::Motion motion(0.0F);
char line[kLineCapacity];
std::size_t lineLength = 0;
bool discardUntilNewline = false;
unsigned long lastMotionMs = 0;

float joint_to_servo_deg(std::size_t channel, float joint_deg) {
    switch (channel) {
    case 0: return 90.0F + joint_deg;          // base yaw, 1:1
    case 1: return 90.0F + 2.0F * joint_deg;   // 2:1 shoulder reduction
    case 2: return 90.0F + 2.5F * joint_deg;   // 2.5:1 elbow reduction
    default: return 90.0F + joint_deg;         // gripper command, 1:1
    }
}

void write_servo_positions() {
    const arm::Positions& position = motion.current();
    for (std::size_t i = 0; i < arm::kChannelCount; ++i) {
        const float servo_deg = joint_to_servo_deg(i, position[i]);
        servos[i].write(static_cast<int>(servo_deg + 0.5F));
    }
}

void reply_error(arm::ParseError error) {
    switch (error) {
    case arm::ParseError::empty: Serial.println("ERR,empty"); break;
    case arm::ParseError::field_count: Serial.println("ERR,field_count"); break;
    case arm::ParseError::non_numeric: Serial.println("ERR,non_numeric"); break;
    case arm::ParseError::non_finite: Serial.println("ERR,non_finite"); break;
    case arm::ParseError::out_of_range: Serial.println("ERR,out_of_range"); break;
    case arm::ParseError::none: Serial.println("ERR,unknown"); break;
    }
}

void handle_line() {
    const arm::ParseResult parsed = arm::parse_command(line, lineLength);
    if (!parsed) {
        reply_error(parsed.error);
        return;
    }
    motion.set_target(parsed.positions);
    Serial.print("OK,");
    for (std::size_t i = 0; i < arm::kChannelCount; ++i) {
        if (i != 0) Serial.print(',');
        Serial.print(parsed.positions[i], 1);
    }
    Serial.println();
}

void receive_serial() {
    while (Serial.available() > 0) {
        const char ch = static_cast<char>(Serial.read());
        if (ch == '\n') {
            if (!discardUntilNewline) handle_line();
            else Serial.println("ERR,line_too_long");
            lineLength = 0;
            discardUntilNewline = false;
        } else if (!discardUntilNewline) {
            if (lineLength + 1 >= kLineCapacity) {
                discardUntilNewline = true;
                lineLength = 0;
            } else {
                line[lineLength++] = ch;
            }
        }
    }
}
} // namespace

void setup() {
    Serial.begin(115200);
    for (std::size_t i = 0; i < arm::kChannelCount; ++i) {
        servos[i].setPeriodHertz(50);
        servos[i].attach(kServoPins[i], kServoMinUs, kServoMaxUs);
    }
    write_servo_positions();
    Serial.println("BOOT_OK,Ready");
}

void loop() {
    receive_serial();
    const unsigned long now = millis();
    if (static_cast<unsigned long>(now - lastMotionMs) >= kMotionPeriodMs) {
        lastMotionMs = now;
        if (motion.advance(kStepPerTickDeg)) write_servo_positions();
    }
}
