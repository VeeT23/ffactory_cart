#include <Arduino.h>

namespace Pins {
    const int VERTICAL_POT = A1; // Used for speed
    const int HORIZONTAL_POT = A0; // Used for steering

    const int LEFT_PWM = 8;
    const int LEFT_DIRECTION = 20;

    const int RIGHT_PWM = 10;
    const int RIGHT_DIRECTION = 9;

    void register_pins() {
        pinMode(VERTICAL_POT, INPUT);
        pinMode(HORIZONTAL_POT, INPUT);
    }
}