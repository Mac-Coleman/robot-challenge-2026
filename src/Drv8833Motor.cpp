#include "Drv8833Motor.h"

Drv8833Motor::Drv8833Motor(uint8_t motor_pin_1, uint8_t motor_pin_2, uint8_t pwm_channel, uint8_t decay_mode, bool reversed)
{
    m_motor_pin_1 = motor_pin_1;
    m_motor_pin_2 = motor_pin_2;
    m_pwm_channel = pwm_channel;
    m_decay_mode = decay_mode;
    m_reversed = reversed;

    pinMode(m_motor_pin_1, OUTPUT);
    pinMode(m_motor_pin_2, OUTPUT);
}

Drv8833Motor::~Drv8833Motor()
{
    setPower(0);
}

bool Drv8833Motor::checkAndDetachLedc()
{
    bool ret1 = true;
    bool ret2 = true;

    if (m_ledc_attached_pin_1) {
        ret1 = ledcDetach(m_motor_pin_1);
        if (!ret1)
        {
            log_e("Failed to detach motor pin 1!");
        }
        else
        {
            m_ledc_attached_pin_1 = false;
        }
    }

    if (m_ledc_attached_pin_2) {
        ret2 = ledcDetach(m_motor_pin_2);
        if (!ret2)
        {
            log_e("Failed to detach motor pin 2!");
        }
        else
        {
            m_ledc_attached_pin_2 = false;
        }
    }

    pinMode(m_motor_pin_1, OUTPUT);
    pinMode(m_motor_pin_2, OUTPUT);

    return ret1 && ret2;
}

bool Drv8833Motor::coast()
{
    bool ret = checkAndDetachLedc();

    digitalWrite(m_motor_pin_1, LOW);
    digitalWrite(m_motor_pin_2, LOW);

    m_power = 0;

    return ret;
}

bool Drv8833Motor::brake()
{
    bool ret = checkAndDetachLedc();

    digitalWrite(m_motor_pin_1, HIGH);
    digitalWrite(m_motor_pin_2, HIGH);

    m_power = 0;

    return ret;
}

bool Drv8833Motor::detachIfNecessary(uint8_t sig_pin, uint8_t dig_pin)
{

    bool ret = true;
    if ((dig_pin == m_motor_pin_1) and m_ledc_attached_pin_1)
    {
        ret = ledcDetach(m_motor_pin_1);
        if (!ret)
        {
            log_e("Failed to detach pin %d", m_motor_pin_1);
            return ret;
        }
        m_ledc_attached_pin_1 = false;
        pinMode(m_motor_pin_1, OUTPUT);
    }

    if ((dig_pin == m_motor_pin_2) and m_ledc_attached_pin_2)
    {
        ret = ledcDetach(m_motor_pin_2);
        if (!ret)
        {
            log_e("Failed to detach pin %d", m_motor_pin_2);
            return ret;
        }
        m_ledc_attached_pin_2 = false;
        pinMode(m_motor_pin_2, OUTPUT);
    }

    return ret;
}

bool Drv8833Motor::attachIfNecessary(uint8_t sig_pin)
{
    bool ret = true;
    if ((sig_pin == m_motor_pin_1) and not m_ledc_attached_pin_1)
    {
        ret = ledcAttachChannel(sig_pin, DRV8833_MOTOR_FREQUENCY, DRV8833_MOTOR_RESOLUTION, m_pwm_channel);
        if (!ret)
        {
            log_e("Failed to attach LEDC to pin %d", sig_pin);
            return ret;
        }
        m_ledc_attached_pin_1 = true;
    }

    if ((sig_pin == m_motor_pin_2) and not m_ledc_attached_pin_2)
    {
        ret = ledcAttachChannel(sig_pin, DRV8833_MOTOR_FREQUENCY, DRV8833_MOTOR_RESOLUTION, m_pwm_channel);
        if (!ret)
        {
            log_e("Failed to attach LEDC to pin %d", sig_pin);
            return ret;
        }
        m_ledc_attached_pin_2 = true;
    }

    return ret;
}

bool Drv8833Motor::setPower(int power)
{
    if (power > 100 or power < -100)
    {
        log_e("Motor power of %d exceeds range of -100 to 100.", power);
        return false;
    }

    log_v("Setting motor power to %d", power);

    uint32_t duty = ((float) abs(power) / 100.0f) * (1 << DRV8833_MOTOR_RESOLUTION);
    bool forward = !m_reversed ? power > 0 : power < 0;

    if (m_decay_mode == DRV8833_SLOW_DECAY)
    {
        duty = (1 << DRV8833_MOTOR_RESOLUTION) - duty;
    }
    log_d("Motor duty cycle: %d forward %d", duty, forward);

    if (power == 0 && m_decay_mode == DRV8833_FAST_DECAY)
    {
        return coast();
    }

    if (power == 0 && m_decay_mode == DRV8833_SLOW_DECAY)
    {
        return brake();
    }

    // pinMode(m_motor_pin_1, OUTPUT);
    // pinMode(m_motor_pin_2, OUTPUT);

    bool non_ledc_pin_level = m_decay_mode == DRV8833_FAST_DECAY ? LOW : HIGH;
    bool in_2_is_signal_pin = (m_decay_mode == DRV8833_FAST_DECAY) != (forward);

    uint8_t signal_pin = m_motor_pin_1;
    uint8_t digital_pin = m_motor_pin_2;
    if (in_2_is_signal_pin)
    {
        signal_pin = m_motor_pin_2;
        digital_pin = m_motor_pin_1;
    }

    bool ret = detachIfNecessary(signal_pin, digital_pin);
    if (!ret)
    {
        log_e("Failed to detach LEDc");
        return ret;
    }

    digitalWrite(digital_pin, non_ledc_pin_level);
    ret = attachIfNecessary(signal_pin);
    if (!ret)
    {
        log_e("Failed to attach PWM %d to pin %d", m_pwm_channel, signal_pin);
        return ret;
    }

    m_ledc_attached_pin_1 = signal_pin == m_motor_pin_1;
    m_ledc_attached_pin_2 = signal_pin == m_motor_pin_2;

    ret = ledcWrite(signal_pin, duty);
    if (!ret)
    {
        log_e("Failed to write LEDC PWM duty cycle %d on pin %d", duty, signal_pin);
        return ret;
    }

    m_power = power;

    log_v("Successfully set motor duty cycle %d", duty);
    return true;
}

bool Drv8833Motor::setDecayMode(uint8_t decay_mode)
{
    if (decay_mode != DRV8833_FAST_DECAY and decay_mode != DRV8833_SLOW_DECAY)
    {
        log_e("Attempt to set decay mode to invalid value: %d", decay_mode);
        return false;
    }

    m_decay_mode = decay_mode;
    setPower(m_power); //Update GPIO so that it applies immediately.

    log_v("Set decay mode to %s", m_decay_mode == DRV8833_FAST_DECAY ? "fast" : "slow");
    return true;
}

bool Drv8833Motor::setReversed(bool reversed)
{
    m_reversed = reversed;
    setPower(m_power);

    log_v("Set reversed to %s", reversed);
}