#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/drivers/pwm.h>

#include "config.h"
#include "hardware.h"
#include "rtdb.h"

void actuator_thread(void *arg1, void *arg2, void *arg3)
{
    ARG_UNUSED(arg1);
    ARG_UNUSED(arg2);
    ARG_UNUSED(arg3);

    if (!pwm_is_ready_dt(&heater_pwm)) {
        printk("[ACT] PWM do aquecedor não está pronto!\n");
        return;
    }

    int  last_act  = -1;
    bool last_sys  = false;

    while (1) {
        SystemState st = rtdb_read_all();
        int act = st.actuation;

        /* SEGURANÇA 1: Se sistema OFF, força 0 */
        if (!st.system_on) {
            act = 0;
        }

        /* SEGURANÇA 2 (CRÍTICA): Clamping de valores */
        /* Isto resolve o problema do "sinal -3" virar aquecimento máximo */
        if (act < 0)   act = 0;
        if (act > 100) act = 100;

        if (act != last_act || st.system_on != last_sys) {
            
            /* Conversão segura agora que 'act' é positivo */
            uint32_t period_ns = heater_pwm.period;
            uint32_t pulse_ns  = (uint32_t)((period_ns * (uint32_t)act) / 100U);

            int err = pwm_set_dt(&heater_pwm, period_ns, pulse_ns);
            
            if (err != 0) {
                printk("[ACT] Erro pwm_set_dt (%d)\n", err);
            } else {
                /* Log reduzido para não encher a consola */
                /* printk("[ACT] Atuacao = %d %%\n", act); */
            }
            
            last_act  = act;
            last_sys  = st.system_on;
        }

        k_msleep(PER_ACTUATOR_MS);
    }
}