#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>

#include "config.h"
#include "rtdb.h"
#include "hardware.h"

void leds_thread(void *arg1, void *arg2, void *arg3)
{
    ARG_UNUSED(arg1);
    ARG_UNUSED(arg2);
    ARG_UNUSED(arg3);

    while (1) {
        SystemState st = rtdb_read_all();

        /* LED de sistema: ligado se o sistema estiver ON */
        gpio_pin_set_dt(&led_system, st.system_on ? 1 : 0);

        /* LEDs de temperatura só fazem sentido se o sistema estiver ON */
        if (!st.system_on) {
            gpio_pin_set_dt(&led_ok,   0);
            gpio_pin_set_dt(&led_low,  0);
            gpio_pin_set_dt(&led_high, 0);
        } else {
            float err = st.current_temp - st.setpoint_temp;

            bool normal = (err >= -LED_DEADBAND_C && err <= LED_DEADBAND_C);
            bool low    = (err < -LED_DEADBAND_C);
            bool high   = (err >  LED_DEADBAND_C);

            gpio_pin_set_dt(&led_ok,   normal ? 1 : 0);
            gpio_pin_set_dt(&led_low,  low    ? 1 : 0);
            gpio_pin_set_dt(&led_high, high   ? 1 : 0);
        }

        k_msleep(PER_LEDS_MS);
    }
}
