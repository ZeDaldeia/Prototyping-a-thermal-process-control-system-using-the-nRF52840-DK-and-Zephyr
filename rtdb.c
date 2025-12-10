// Implementa a base de dados em tempo real (RTDB) com mutex,
// guardando system_on, setpoint_temp, current_temp e actuation
// para serem partilhados de forma segura entre tasks.

#include "rtdb.h"
#include "config.h"
#include <zephyr/kernel.h>
#include <zephyr/sys/mutex.h>

static struct k_mutex rtdb_mutex;   /* Mutex para proteger o acesso */
static SystemState rtdb;            /* Estrutura com o estado global */

void rtdb_init(void)
{
    k_mutex_init(&rtdb_mutex);

    k_mutex_lock(&rtdb_mutex, K_FOREVER);

    rtdb.system_on     = false;                 /* Sistema começa desligado */
    rtdb.setpoint_temp = INITIAL_SETPOINT_C;    /* Setpoint inicial */
    rtdb.current_temp  = 25.0f;                 /* valor "plausível" inicial */
    rtdb.actuation     = 0;                     /* PWM a 0% */

    k_mutex_unlock(&rtdb_mutex);
}

/* Devolve uma cópia do estado inteiro */
SystemState rtdb_read_all(void)
{
    SystemState copy;

    k_mutex_lock(&rtdb_mutex, K_FOREVER);
    copy = rtdb;
    k_mutex_unlock(&rtdb_mutex);

    return copy;
}

/* Alterna o estado do sistema (ON/OFF) */
void rtdb_toggle_system(void)
{
    k_mutex_lock(&rtdb_mutex, K_FOREVER);
    rtdb.system_on = !rtdb.system_on;

    /* Se desligarmos o sistema, coloca também a atuação a 0 */
    if (!rtdb.system_on) {
        rtdb.actuation = 0;
    }

    k_mutex_unlock(&rtdb_mutex);
}

/* Altera o setpoint em "delta" graus (pode ser positivo ou negativo) */
void rtdb_change_setpoint(int delta)
{
    k_mutex_lock(&rtdb_mutex, K_FOREVER);
    rtdb.setpoint_temp += (float)delta;

    if (rtdb.setpoint_temp < MIN_SETPOINT_C) rtdb.setpoint_temp = MIN_SETPOINT_C;
    if (rtdb.setpoint_temp > MAX_SETPOINT_C) rtdb.setpoint_temp = MAX_SETPOINT_C;

    k_mutex_unlock(&rtdb_mutex);
}

/* Atualiza a temperatura medida (em ºC, inteiro) */
void rtdb_update_temp(int new_temp)
{
    k_mutex_lock(&rtdb_mutex, K_FOREVER);
    rtdb.current_temp = (float)new_temp;
    k_mutex_unlock(&rtdb_mutex);
}

/* Atualiza o nível de atuação (0–100 %) com saturação */
void rtdb_update_actuation(int new_actuation)
{
    if (new_actuation < 0)   new_actuation = 0;
    if (new_actuation > 100) new_actuation = 100;

    k_mutex_lock(&rtdb_mutex, K_FOREVER);
    rtdb.actuation = new_actuation;
    k_mutex_unlock(&rtdb_mutex);
}
