/**
 * microlog — ESP-IDF example
 *
 * Build:
 *   idf.py build
 *
 * Prints via the custom output function over ESP-IDF's console.
 */

#include "microlog.h"

/* ── Custom output: route to ESP-IDF console ──────────────── */
#include "driver/uart.h"
#include "esp_rom_sys.h"

void log_output(const char *s) {
    esp_rom_printf("%s\n", s);
}

#define MICROLOG_OUTPUT_FN log_output
#define MICROLOG_TICK_FN()  esp_timer_get_time() / 1000   /* ms tick */
#define MICROLOG_LEVEL MICROLOG_VERBOSE
#define MICROLOG_COLOR 1       /* ESP-IDF terminal usually supports ANSI */

#define MICROLOG_IMPL
#include "microlog.h"

/* ── Demo ─────────────────────────────────────────────────── */
void app_main(void) {
    log_info("ESP32 booted, heap:%u", (unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT));

    int wifi_retries = 0;
    while (wifi_retries < 3) {
        log_debug("WiFi connect attempt %d/3", wifi_retries + 1);
        wifi_retries++;
    }

    log_warn("WiFi not connected, falling back to AP mode");
    log_info("AP started on 192.168.4.1");

    log_trace("Entering main loop");
    while (1) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
