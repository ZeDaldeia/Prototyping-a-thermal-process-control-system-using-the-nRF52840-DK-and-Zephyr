// Lista os protótipos de todas as tasks (UI, temperatura, LEDs, display, controlo PID e atuador PWM), 
// para o main.c poder criá-las.

#ifndef TASKS_H
#define TASKS_H

// Protótipos das threads (nomes alinhados com a implementação nos .c)
void ui_thread(void *arg1, void *arg2, void *arg3);
void adc_thread(void *arg1, void *arg2, void *arg3);
void leds_thread(void *arg1, void *arg2, void *arg3);
void display_thread(void *arg1, void *arg2, void *arg3);
void control_thread(void *arg1, void *arg2, void *arg3);
void actuator_thread(void *arg1, void *arg2, void *arg3);

#endif // TASKS_H