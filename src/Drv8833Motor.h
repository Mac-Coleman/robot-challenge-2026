#ifndef DRV8833MOTOR_H
#define DRV8833MOTOR_H

#include "Arduino.h"

// Use this for coasting
#define DRV8833_FAST_DECAY 1
// Use this for higher torque
#define DRV8833_SLOW_DECAY 0

//Use 12 bit resolution for the PWM channel.
#define DRV8833_MOTOR_RESOLUTION 10
#define DRV8833_MOTOR_FREQUENCY 5000

class Drv8833Motor
{
  public:
    Drv8833Motor(uint8_t motor_pin_1, uint8_t motor_pin_2, uint8_t pwm_channel, uint8_t decay_mode, bool reversed);
    ~Drv8833Motor();
    bool setPower(int power);
    bool coast();
    bool brake();
    bool setDecayMode(uint8_t decay_mode);
    bool setReversed(bool reversed);
  private:
    uint8_t m_motor_pin_1;
    uint8_t m_motor_pin_2;
    uint8_t m_pwm_channel;
    uint8_t m_decay_mode;
    int m_power;
    bool m_reversed;
    bool m_ledc_attached_pin_1 = false;
    bool m_ledc_attached_pin_2 = false;
    bool checkAndDetachLedc();
    bool detachIfNecessary(uint8_t sig_pin, uint8_t dig_pin);
    bool attachIfNecessary(uint8_t sig_pin);
};

#endif