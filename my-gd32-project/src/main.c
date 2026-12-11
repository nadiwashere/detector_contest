
#include "gd32l23x.h"
#include "gd32l23x_gpio.h"
#include "gd32l23x_rcu.h"
#include "tinyml.h"

#define LED_PORT GPIOA
#define LED_PIN  GPIO_PIN_1

#define BTN_PORT GPIOA
#define BTN_PIN  GPIO_PIN_12

// Debug variables
volatile uint32_t press_duration = 0;
volatile uint8_t predicted_class = 0;

// Delay without interrupts
static void delay_ms(uint32_t ms)
{
    SysTick->LOAD =
        SystemCoreClock / 1000U - 1U;

    SysTick->VAL = 0;

    SysTick->CTRL =
        SysTick_CTRL_CLKSOURCE_Msk |
        SysTick_CTRL_ENABLE_Msk;

    while (ms--)
    {
        while (!(SysTick->CTRL &
                 SysTick_CTRL_COUNTFLAG_Msk))
        {
        }
    }

    SysTick->CTRL = 0;
}

static void hardware_init(void)
{
    rcu_periph_clock_enable(RCU_GPIOA);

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

    gpio_mode_set(
        BTN_PORT,
        GPIO_MODE_INPUT,
        GPIO_PUPD_PULLUP,
        BTN_PIN
    );
}

static uint8_t button_pressed(void)
{
    return gpio_input_bit_get(
        BTN_PORT, BTN_PIN
    ) == RESET;
}

static void show_result(uint8_t result)
{
    switch (result)
    {
        case 0:
            gpio_bit_reset(LED_PORT, LED_PIN);
            break;

        case 1:
            gpio_bit_set(LED_PORT, LED_PIN);
            break;

        case 2:
            for (uint8_t i = 0; i < 3; i++)
            {
                gpio_bit_set(LED_PORT, LED_PIN);
                delay_ms(200);

                gpio_bit_reset(LED_PORT, LED_PIN);
                delay_ms(200);
            }
            break;

        default:
            gpio_bit_reset(LED_PORT, LED_PIN);
            break;
    }
}

int main(void)
{
    SystemCoreClockUpdate();
    hardware_init();

    while (1)
    {
        if (button_pressed())
        {
            delay_ms(20);

            if (!button_pressed())
                continue;

            press_duration = 20;

            while (button_pressed())
            {
                delay_ms(10);

                if (press_duration < 5000)
                {
                    press_duration += 10;
                }
            }

            delay_ms(20);

            // TinyML inference
            predicted_class =
                tinyml_predict(press_duration);

            // Display classification result
            show_result(predicted_class);
        }

        delay_ms(5);
    }
}