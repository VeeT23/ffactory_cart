#include <Arduino.h>
#include "motor_driver.h"
#include "pins.h"

namespace {
constexpr int kAdcMax = 4095;
constexpr int kPwmMax = 255;
constexpr uint32_t kDriveFrequencyHz = 20000;
constexpr float kDeadzone = 0.08f;
constexpr bool kInvertThrottle = false;
constexpr int kCalibrationSamples = 32;
constexpr int kCalibrationDelayMs = 10;

int verticalCenter = kAdcMax / 2;
int horizontalCenter = kAdcMax / 2;
MotorDriver leftMotor(Pins::LEFT_PWM, Pins::LEFT_DIRECTION);
MotorDriver rightMotor(Pins::RIGHT_PWM, Pins::RIGHT_DIRECTION);

float applyDeadzone(float value) {
    if (value > -kDeadzone && value < kDeadzone) {
        return 0.0f;
    }

    if (value > 0.0f) {
        return (value - kDeadzone) / (1.0f - kDeadzone);
    }

    return (value + kDeadzone) / (1.0f - kDeadzone);
}

int calibrateAxisCenter(int pin) {
    long total = 0;

    for (int i = 0; i < kCalibrationSamples; ++i) {
        total += analogRead(pin);
        delay(kCalibrationDelayMs);
    }

    return static_cast<int>((total + (kCalibrationSamples / 2)) / kCalibrationSamples);
}

float readAxis(int pin, int center, bool invert) {
    int raw = analogRead(pin);
    float normalized;

    if (raw >= center) {
        int span = max(1, kAdcMax - center);
        normalized = static_cast<float>(raw - center) / span;
    } else {
        int span = max(1, center);
        normalized = -static_cast<float>(center - raw) / span;
    }

    normalized = constrain(normalized, -1.0f, 1.0f);

    if (invert) {
        normalized = -normalized;
    }

    return applyDeadzone(normalized);
}

int16_t toMotorDuty(float command) {
    command = constrain(command, -1.0f, 1.0f);
    return static_cast<int16_t>(command * kPwmMax + (command >= 0.0f ? 0.5f : -0.5f));
}
}

void setup() {
    // Initialize serial communication at 9600 baud rate
    Serial.begin(9600);
    Serial.println("Serial communication started.");
    // Register the pins
    Pins::register_pins();
    Serial.println("Pins registered.");

    leftMotor.setup();
    rightMotor.setup();
    Serial.println("Motor drivers initialized.");

    leftMotor.set_drive_frequency(kDriveFrequencyHz);
    rightMotor.set_drive_frequency(kDriveFrequencyHz);
    Serial.print("Motor PWM frequency set to ");
    Serial.print(kDriveFrequencyHz);
    Serial.println(" Hz.");

    Serial.println("Centering joystick, keep it at rest...");
    verticalCenter = calibrateAxisCenter(Pins::VERTICAL_POT);
    horizontalCenter = calibrateAxisCenter(Pins::HORIZONTAL_POT);
    Serial.print("Calibrated vertical center: ");
    Serial.println(verticalCenter);
    Serial.print("Calibrated horizontal center: ");
    Serial.println(horizontalCenter);

    Serial.println("Setup complete, beginning control loop.");
}

void loop() {
    float throttle = readAxis(Pins::VERTICAL_POT, verticalCenter, kInvertThrottle);
    float steering = readAxis(Pins::HORIZONTAL_POT, horizontalCenter, false);

    float leftCommand = throttle + steering;
    float rightCommand = throttle - steering;

    float maxMagnitude = max(1.0f, max(abs(leftCommand), abs(rightCommand)));
    leftCommand /= maxMagnitude;
    rightCommand /= maxMagnitude;

    leftMotor.drive(toMotorDuty(leftCommand));
    rightMotor.drive(toMotorDuty(rightCommand));

    Serial.print("Throttle: ");
    Serial.print(throttle, 3);
    Serial.print(" | Steering: ");
    Serial.print(steering, 3);
    Serial.print(" | Left PWM: ");
    Serial.print(static_cast<int>(abs(leftCommand) * kPwmMax + 0.5f));
    Serial.print(" | Right PWM: ");
    Serial.println(static_cast<int>(abs(rightCommand) * kPwmMax + 0.5f));

    // Add a small delay to avoid overwhelming the serial output
    delay(50);
}