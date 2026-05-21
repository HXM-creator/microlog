/**
 * microlog — STM32 + HAL_UART example (bare-metal)
 *
 * Build:
 *   arm-none-eabi-gcc -c -I. -DMICROLOG_LEVEL=0 -DMICROLOG_COLOR=0 \
 *       microlog.c stm32_example.c
 *
 * UART2 is used; adjust the handle and baud to match your board.
 */

#include "microlog.h"
#include <stdio.h>

/* ── UART handle (your project provides this) ────────────── */
extern UART_HandleTypeDef huart2;

/* ── Custom output: send via UART2 ────────────────────────── */
void log_putchar(char c) {
    HAL_UART_Transmit(&huart2, (uint8_t *)&c, 1, HAL_MAX_DELAY);
}

void log_output(const char *s) {
    while (*s) log_putchar(*s++);
    log_putchar('\r');
    log_putchar('\n');
}

/* Tell microlog to use our output function */
#define MICROLOG_OUTPUT_FN log_output

/* Provide a 1 ms tick */
extern volatile uint32_t uwTick;
#define MICROLOG_TICK_FN() uwTick

#define MICROLOG_IMPL
#include "microlog.h"

/* ── Demo ─────────────────────────────────────────────────── */
int main(void) {
    HAL_Init();
    SystemClock_Config();
    MX_USART2_UART_Init();

    microlog_set_level(MICROLOG_DEBUG);

    log_info("System booted");
    log_debug("GPIO initialized, ports A-B-C");

    uint32_t sensor_val = 0x4A2;
    log_warn("Sensor %d: value 0x%04X exceeds threshold", 1, sensor_val);

    log_error("I2C timeout on bus 2, restarting");

    for (int retry = 0; retry < 3; retry++) {
        log_debug("Retry %d/3", retry + 1);
    }

    log_info("Calibration complete");

    while (1) {
        log_trace("Idle loop tick");  /* compiled out unless MICROLOG_LEVEL ≤ 0 */
    }
}
