#ifndef HARDWARE_H
#define HARDWARE_H

#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/pwm.h>

extern const struct gpio_dt_spec led_system;
extern const struct gpio_dt_spec led_ok;
extern const struct gpio_dt_spec led_low;
extern const struct gpio_dt_spec led_high;

extern const struct gpio_dt_spec button_system;
extern const struct gpio_dt_spec button_up;
extern const struct gpio_dt_spec button_low;

extern const struct pwm_dt_spec heater_pwm;

/* Inicializa e valida todos os periféricos */
int hardware_init(void);

#endif // HARDWARE_H