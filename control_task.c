#include <zephyr/kernel.h>
#include "config.h"
#include "rtdb.h"

/* --- AFINAÇÃO DO PID --- */
/* KP: Proporcional - Reage ao erro imediato */
#define KP  15.0f   

/* KI: Integral - Elimina o erro estacionário (mantém a temp estável) */
/* Reduzi ligeiramente para evitar oscilações grandes */
#define KI  2.0f  

/* KD: Derivativo - Segura o overshoot (trava a subida) */
#define KD  5.0f   

/* Limites do termo integral para não acumular "infinitamente" */
#define INTEGRAL_MAX   50.0f
#define INTEGRAL_MIN    0.0f 

void control_thread(void *arg1, void *arg2, void *arg3)
{
    ARG_UNUSED(arg1);
    ARG_UNUSED(arg2);
    ARG_UNUSED(arg3);

    /* Tempo de amostragem em segundos */
    const float Ts = (float)PER_CONTROL_MS / 1000.0f;

    float integral = 0.0f;
    float prev_error = 0.0f;
    bool first_run = true;

    while (1) {
        SystemState st = rtdb_read_all();

        if (!st.system_on) {
            /* Reset total se desligado */
            integral = 0.0f;
            prev_error = 0.0f;
            first_run = true;
            rtdb_update_actuation(0);
        } else {
            /* 1. Calcular o Erro (Setpoint - Atual) */
            /* Ex: Queremos 30, temos 25 -> Erro +5 (Aquecer) */
            /* Ex: Queremos 30, temos 35 -> Erro -5 (Arrefecer) */
            float error = st.setpoint_temp - st.current_temp;

            /* 2. Lógica do Integral (Anti-Windup CRÍTICO) */
            if (error < 0.0f) {
                /* Se passámos a temperatura (está demasiado quente),
                   zeramos o integral para o PWM cortar imediatamente. */
                integral = 0.0f;
            } else {
                /* Só acumula se precisarmos de aquecer */
                integral += error * Ts * KI;
            }

            /* Saturação extra do Integral */
            if (integral > INTEGRAL_MAX) integral = INTEGRAL_MAX;
            if (integral < INTEGRAL_MIN) integral = INTEGRAL_MIN;

            /* 3. Calcular Derivativo (Resistência à mudança) */
            float derivative = 0.0f;
            if (!first_run) {
                derivative = (error - prev_error) / Ts;
            }

            /* 4. Calcular PID Final */
            float u = (KP * error) + integral + (KD * derivative);

            /* 5. CORREÇÃO DE SEGURANÇA: Limites do Atuador */
            /* A resistência não arrefece ativamente, por isso u < 0 é cortado para 0 */
            if (u > 100.0f) u = 100.0f;
            if (u < 0.0f)   u = 0.0f;

            prev_error = error;
            first_run = false;

            /* Envia valor limpo (0 a 100) para a RTDB */
            rtdb_update_actuation((int)u);
        }

        k_msleep(PER_CONTROL_MS);
    }
}