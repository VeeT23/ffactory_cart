#include <Arduino.h>

namespace Pins {
    const int VERTICAL_POT = A0; // Used for speed
    const int HORIZONTAL_POT = A1; // Used for steering

    const int LEFT_FOWARD_PWM = 6;
    const int LEFT_BACKWARD_PWM = 7;

    const int RIGHT_FOWARD_PWM = 9;
    const int RIGHT_BACKWARD_PWM = 8;

    void register_pins() {
        pinMode(VERTICAL_POT, INPUT);
        pinMode(HORIZONTAL_POT, INPUT);

        pinMode(LEFT_FOWARD_PWM, OUTPUT);
        pinMode(LEFT_BACKWARD_PWM, OUTPUT);

        pinMode(RIGHT_FOWARD_PWM, OUTPUT);
        pinMode(RIGHT_BACKWARD_PWM, OUTPUT);
    }
}