#include "tasks.h"
#include "rtdb.h"
#include "hardware.h"
#include "config.h"

#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/sys/printk.h>

static inline bool is_button_pressed(const struct gpio_dt_spec *button)
{
    /* Nos devkits nRF, os botões normalmente estão activos a nível alto */
    return (gpio_pin_get_dt(button) == 1);
}

void ui_thread(void *arg1, void *arg2, void *arg3)
{
    ARG_UNUSED(arg1);
    ARG_UNUSED(arg2);
    ARG_UNUSED(arg3);

    bool last_sys = is_button_pressed(&button_system);
    bool last_up  = is_button_pressed(&button_up);
    bool last_low = is_button_pressed(&button_low);

    int64_t up_press_start  = 0;
    int64_t low_press_start = 0;
    int64_t up_last_rep     = 0;
    int64_t low_last_rep    = 0;

    const int64_t HOLD_MS   = 700;  /* a partir daqui começa auto-repeat */
    const int64_t REPEAT_MS = 200;  /* passo em auto-repeat */

    while (1) {
        bool b_sys = is_button_pressed(&button_system);
        bool b_up  = is_button_pressed(&button_up);
        bool b_low = is_button_pressed(&button_low);

        int64_t now = k_uptime_get();

        /* --- Botão de ON/OFF (SW0) --- */
        if (b_sys && !last_sys) {
            /* transição 0→1: toggle do sistema */
            rtdb_toggle_system();
            SystemState st = rtdb_read_all();
            printk("[UI] Sistema %s\n", st.system_on ? "ON" : "OFF");
        }

        /* --- Botão de aumento de setpoint (SW1) --- */
        if (b_up && !last_up) {
            /* Press curto: um incremento imediato */
            rtdb_change_setpoint(+SETPOINT_STEP_C);
            up_press_start = now;
            up_last_rep    = now;
        } else if (b_up && last_up) {
            /* Botão mantido: auto-repeat depois de HOLD_MS */
            if ((now - up_press_start) > HOLD_MS &&
                (now - up_last_rep)   > REPEAT_MS) {
                rtdb_change_setpoint(+SETPOINT_STEP_C);
                up_last_rep = now;
            }
        }

        /* --- Botão de diminuição de setpoint (SW2) --- */
        if (b_low && !last_low) {
            rtdb_change_setpoint(-SETPOINT_STEP_C);
            low_press_start = now;
            low_last_rep    = now;
        } else if (b_low && last_low) {
            if ((now - low_press_start) > HOLD_MS &&
                (now - low_last_rep)    > REPEAT_MS) {
                rtdb_change_setpoint(-SETPOINT_STEP_C);
                low_last_rep = now;
            }
        }

        /* Só para debug: mostrar novo setpoint se houver mudança */
        if ((b_up && !last_up) || (b_low && !last_low)) {
            SystemState st = rtdb_read_all();
            printk("[UI] Novo Setpoint = %d C\n", (int)st.setpoint_temp);
        }

        last_sys = b_sys;
        last_up  = b_up;
        last_low = b_low;

        k_msleep(PER_UI_MS);
    }
}
