#include <Arduino.h>
#include "pins.h"

namespace {
constexpr int kAdcMax = 4095;
constexpr int kPwmMax = 255;
constexpr float kDeadzone = 0.08f;
constexpr bool kInvertThrottle = false;
constexpr int kCalibrationSamples = 32;
constexpr int kCalibrationDelayMs = 10;

int verticalCenter = kAdcMax / 2;
int horizontalCenter = kAdcMax / 2;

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

void driveMotor(int forwardPin, int backwardPin, float command) {
    command = constrain(command, -1.0f, 1.0f);

    int pwm = static_cast<int>(abs(command) * kPwmMax + 0.5f);

    if (pwm == 0) {
        analogWrite(forwardPin, 0);
        analogWrite(backwardPin, 0);
        return;
    }

    if (command > 0.0f) {
        analogWrite(forwardPin, pwm);
        analogWrite(backwardPin, 0);
    } else {
        analogWrite(forwardPin, 0);
        analogWrite(backwardPin, pwm);
    }
}
}

void setup() {
    // Initialize serial communication at 9600 baud rate
    Serial.begin(9600);
    Serial.println("Serial communication started.");
    // Register the pins
    Pins::register_pins();
    Serial.println("Pins registered.");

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

    driveMotor(Pins::LEFT_FOWARD_PWM, Pins::LEFT_BACKWARD_PWM, leftCommand);
    driveMotor(Pins::RIGHT_FOWARD_PWM, Pins::RIGHT_BACKWARD_PWM, rightCommand);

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