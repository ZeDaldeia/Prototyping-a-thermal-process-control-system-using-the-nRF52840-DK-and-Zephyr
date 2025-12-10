#ifndef CONFIG_H_
#define CONFIG_H_

/* --- Períodos --- */
#define PER_UI_MS        50
#define PER_ADC_MS       200
#define PER_CONTROL_MS   200
#define PER_ACTUATOR_MS  200
#define PER_LEDS_MS      100
#define PER_DISPLAY_MS   1000

/* --- Temperatura --- */
#define INITIAL_SETPOINT_C   30.0f
#define MIN_SETPOINT_C       00.0f
#define MAX_SETPOINT_C       80.0f
#define SETPOINT_STEP_C      1
#define LED_DEADBAND_C       5.0f

/* --- Sensor --- */
#define MCP9700_V_OFFSET_MV  500
#define MCP9700_TC_MV_PER_C  10
#define FILTER_ALPHA         0.3f

/* --- Configuração das Stacks --- */
#define STACK_SIZE_UI        1024
#define STACK_SIZE_ADC       1024
#define STACK_SIZE_CONTROL   2048 /* Aumentado ligeiramente por segurança */
#define STACK_SIZE_ACTUATOR  1024
#define STACK_SIZE_LEDS      1024
#define STACK_SIZE_DISPLAY   1024

/* --- Prioridades --- */
#define PRIORITY_UI          1
#define PRIORITY_ADC         2
#define PRIORITY_CONTROL     3
#define PRIORITY_ACTUATOR    4
#define PRIORITY_LEDS        5
#define PRIORITY_DISPLAY     6

#endif /* CONFIG_H_ */