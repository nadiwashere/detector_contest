
#include "gd32l23x.h"
#include "gd32l23x_gpio.h"
#include "gd32l23x_rcu.h"

#define LED_PORT GPIOA
#define LED_PIN  GPIO_PIN_1

#define BTN_PORT GPIOA
#define BTN_PIN  GPIO_PIN_12

static void hardware_init(void)
{
    rcu_periph_clock_enable(RCU_GPIOA);

    // LED configuration
    gpio_mode_set(
        LED_PORT,
        GPIO_MODE_OUTPUT,
        GPIO_PUPD_NONE,
        LED_PIN
    );

    gpio_output_options_set(
        LED_PORT,
        GPIO_OTYPE_PP,
        GPIO_OSPEED_2MHZ,
        LED_PIN
    );

    gpio_bit_reset(LED_PORT, LED_PIN);

    // Button configuration
    gpio_mode_set(
        BTN_PORT,
        GPIO_MODE_INPUT,
        GPIO_PUPD_PULLUP,
        BTN_PIN
    );
}

int main(void)
{
    SystemCoreClockUpdate();
    hardware_init();

    while (1)
    {
        if (gpio_input_bit_get(
                BTN_PORT, BTN_PIN) == RESET)
        {
            gpio_bit_set(LED_PORT, LED_PIN);
        }
        else
        {
            gpio_bit_reset(LED_PORT, LED_PIN);
        }
    }
}