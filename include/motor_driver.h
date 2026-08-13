#include <Arduino.h>

class MotorDriver {
  public:
    MotorDriver(uint8_t pwm_pin, uint8_t direction_pin, uint32_t drive_frequency_hz = 20000)
        : pwm_pin(pwm_pin), direction_pin(direction_pin), drive_frequency_hz(drive_frequency_hz) {
    }

    void setup() {
        if (is_setup) {
            return;
        }

        static uint8_t next_channel = 0;
        pwm_channel = next_channel++;

        pinMode(pwm_pin, OUTPUT);
        pinMode(direction_pin, OUTPUT);
        ledcSetup(pwm_channel, drive_frequency_hz, kPwmResolutionBits);
        ledcAttachPin(pwm_pin, pwm_channel);
        coast();
        is_setup = true;
    }

    void set_drive_frequency(uint32_t frequency_hz) {
        drive_frequency_hz = frequency_hz;

        if (!is_setup) {
            return;
        }

        ledcSetup(pwm_channel, drive_frequency_hz, kPwmResolutionBits);

    }

    void drive(int16_t speed) {
        if (!is_setup) {
            return;
        }

        speed = constrain(speed, -kPwmMaxDuty, kPwmMaxDuty);

        if (speed > 0) {
            digitalWrite(direction_pin, HIGH);
            ledcWrite(pwm_channel, speed);
        } else if (speed < 0) {
            digitalWrite(direction_pin, LOW);
            ledcWrite(pwm_channel, -speed);
        } else {
            coast();
        }
    }

  private:
    static constexpr uint8_t kPwmResolutionBits = 8;
    static constexpr int16_t kPwmMaxDuty = (1 << kPwmResolutionBits) - 1;

    void coast() {
        ledcWrite(pwm_channel, 0);
    }

    uint8_t pwm_pin;
    uint8_t direction_pin;
    uint8_t pwm_channel = 0;
    uint32_t drive_frequency_hz = 20000;
    bool is_setup = false;
};