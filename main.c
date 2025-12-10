#include <zephyr/kernel.h>

#include "config.h"
#include "hardware.h"
#include "rtdb.h"

/* Declaração externa das threads (implementadas nos .c respetivos) */
extern void ui_thread(void *, void *, void *);
extern void adc_thread(void *, void *, void *);
extern void leds_thread(void *, void *, void *);
extern void display_thread(void *, void *, void *);
extern void control_thread(void *, void *, void *);
extern void actuator_thread(void *, void *, void *);

/* Definição das threads e stacks */
K_THREAD_DEFINE(ui_id,   STACK_SIZE_UI,   ui_thread,   NULL, NULL, NULL, PRIORITY_UI,          0, 0);
K_THREAD_DEFINE(adc_id,  STACK_SIZE_ADC,  adc_thread,  NULL, NULL, NULL, PRIORITY_ADC,         0, 0);
K_THREAD_DEFINE(leds_id, STACK_SIZE_LEDS, leds_thread, NULL, NULL, NULL, PRIORITY_LEDS,        0, 0);
K_THREAD_DEFINE(disp_id, STACK_SIZE_DISPLAY, display_thread, NULL, NULL, NULL, PRIORITY_DISPLAY,   0, 0);
K_THREAD_DEFINE(ctrl_id, STACK_SIZE_CONTROL, control_thread, NULL, NULL, NULL, PRIORITY_CONTROL,  0, 0);
K_THREAD_DEFINE(act_id,  STACK_SIZE_ACTUATOR, actuator_thread, NULL, NULL, NULL, PRIORITY_ACTUATOR, 0, 0);

int main(void)
{
    /* Inicializa hardware e base de dados antes de arrancar o resto das tasks */
    if (hardware_init() != 0) {
        /* Se o hardware falhar, não há muito a fazer... */
        return -1;
    }

    rtdb_init();

    /* As threads arrancam automaticamente por causa do K_THREAD_DEFINE().
     * main pode simplesmente terminar. */
    return 0;
}
