
#include "gd32l23x.h"
#include "gd32l23x_gpio.h"
#include "gd32l23x_rcu.h"

#define LED_PORT GPIOA
#define LED_PIN  GPIO_PIN_1

// Задержка в миллисекундах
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

// Инициализация светодиода
static void led_init(void)
{
    rcu_periph_clock_enable(RCU_GPIOA);

    gpio_bit_reset(LED_PORT, LED_PIN);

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
}

// Основная программа
int main(void)
{
    SystemCoreClockUpdate();

    led_init();

    while (1)
    {
        gpio_bit_set(LED_PORT, LED_PIN);
        delay_ms(500);

        gpio_bit_reset(LED_PORT, LED_PIN);
        delay_ms(500);
    }
}