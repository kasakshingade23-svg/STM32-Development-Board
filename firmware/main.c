/* STM32G030F6P6 LED blink, written for this board.
 * References: ST RM0454 memory map, RCC, GPIO and Cortex-M0+ SysTick.
 * Assumes reset-default HSI16 system clock (16 MHz) and /1 dividers.
 */
#include <stdint.h>
#define REG32(addr) (*(volatile uint32_t *)(uintptr_t)(addr))
#define RCC_IOPENR  REG32(0x40021034u)
#define GPIOA_MODER REG32(0x50000000u)
#define GPIOA_OTYPER REG32(0x50000004u)
#define GPIOA_OSPEEDR REG32(0x50000008u)
#define GPIOA_PUPDR REG32(0x5000000Cu)
#define GPIOA_BSRR  REG32(0x50000018u)
#define SYST_CSR    REG32(0xE000E010u)
#define SYST_RVR    REG32(0xE000E014u)
#define SYST_CVR    REG32(0xE000E018u)
#define LED_PIN     5u
#define LED_MASK    (1u << LED_PIN)

static void led_init(void)
{
    RCC_IOPENR |= 1u;                 /* Enable GPIOA peripheral clock. */
    (void)RCC_IOPENR;                 /* Complete clock enable before GPIO access. */
    GPIOA_BSRR = LED_MASK << 16u;      /* Start with output latch low. */
    GPIOA_OTYPER &= ~LED_MASK;         /* Push-pull. */
    GPIOA_OSPEEDR &= ~(3u << (LED_PIN * 2u)); /* Low speed. */
    GPIOA_PUPDR &= ~(3u << (LED_PIN * 2u));   /* No pull-up or pull-down. */
    GPIOA_MODER = (GPIOA_MODER & ~(3u << (LED_PIN * 2u))) |
                   (1u << (LED_PIN * 2u));  /* General-purpose output. */
}

static void delay_half_second(void)
{
    /* 16 MHz * 0.5 s = 8,000,000 ticks; fits the 24-bit SysTick. */
    SYST_CSR = 0u;
    SYST_RVR = 8000000u - 1u;
    SYST_CVR = 0u;
    SYST_CSR = 5u; /* ENABLE + CLKSOURCE=processor; no interrupts. */
    while ((SYST_CSR & (1u << 16u)) == 0u) { }
    SYST_CSR = 0u;
}

int main(void)
{
    led_init();
    for (;;) {
        GPIOA_BSRR = LED_MASK;         /* Active-high LED ON. */
        delay_half_second();
        GPIOA_BSRR = LED_MASK << 16u;  /* OFF. */
        delay_half_second();
    }
}
