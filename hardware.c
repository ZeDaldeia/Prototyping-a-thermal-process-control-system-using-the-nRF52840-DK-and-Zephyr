#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/pwm.h>
#include <zephyr/devicetree.h>
#include <zephyr/sys/printk.h>
#include "hardware.h"

// Alias do devicetree
#define LED_SYSTEM_NODE DT_ALIAS(led0)
#define LED_OK_NODE     DT_ALIAS(led1)
#define LED_LOW_NODE    DT_ALIAS(led2)
#define LED_HIGH_NODE   DT_ALIAS(led3)

#define button_system_NODE DT_ALIAS(sw0)
#define button_up_NODE     DT_ALIAS(sw1)
#define button_low_NODE    DT_ALIAS(sw3)

#define HEATER_PWM_NODE DT_ALIAS(heater)

// Verificações de segurança de compilação
#if !DT_NODE_HAS_STATUS(HEATER_PWM_NODE, okay)
#error "DeviceTree: heater alias is not defined or not okay"
#endif

// Definições das estruturas
const struct gpio_dt_spec led_system = GPIO_DT_SPEC_GET(LED_SYSTEM_NODE, gpios);
const struct gpio_dt_spec led_ok     = GPIO_DT_SPEC_GET(LED_OK_NODE, gpios);
const struct gpio_dt_spec led_low    = GPIO_DT_SPEC_GET(LED_LOW_NODE, gpios);
const struct gpio_dt_spec led_high   = GPIO_DT_SPEC_GET(LED_HIGH_NODE, gpios);

const struct gpio_dt_spec button_system = GPIO_DT_SPEC_GET(button_system_NODE, gpios);
const struct gpio_dt_spec button_up     = GPIO_DT_SPEC_GET(button_up_NODE, gpios);
const struct gpio_dt_spec button_low    = GPIO_DT_SPEC_GET(button_low_NODE, gpios);

const struct pwm_dt_spec heater_pwm = PWM_DT_SPEC_GET(HEATER_PWM_NODE);

int hardware_init(void)
{
    /* Verificar se os dispositivos (drivers) estão prontos */
    if (!device_is_ready(led_system.port) ||
        !device_is_ready(led_ok.port)     ||
        !device_is_ready(led_low.port)    ||
        !device_is_ready(led_high.port)   ||
        !device_is_ready(button_system.port) ||
        !device_is_ready(button_low.port)    || 
        !device_is_ready(button_up.port)     || 
        !device_is_ready(heater_pwm.dev)) { /* Nota: PWM usa .dev, GPIO usa .port */
        
        printk("Erro: Hardware init falhou (device not ready)\n");
        return -1;
    }

    /* Configurar GPIOs dos LEDs */
    gpio_pin_configure_dt(&led_system, GPIO_OUTPUT_INACTIVE);
    gpio_pin_configure_dt(&led_ok,     GPIO_OUTPUT_INACTIVE);
    gpio_pin_configure_dt(&led_low,    GPIO_OUTPUT_INACTIVE);
    gpio_pin_configure_dt(&led_high,   GPIO_OUTPUT_INACTIVE);

    /* Configurar GPIOs dos Botões */
    gpio_pin_configure_dt(&button_system, GPIO_INPUT);
    gpio_pin_configure_dt(&button_low,    GPIO_INPUT);
    gpio_pin_configure_dt(&button_up,     GPIO_INPUT);

    return 0;
}