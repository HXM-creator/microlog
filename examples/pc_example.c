/**
 * microlog — desktop / PC example
 *
 * Build:
 *   gcc -I. -DMICROLOG_COLOR=1 -DMICROLOG_LEVEL=0 \
 *       pc_example.c -o pc_example
 *
 * Run:
 *   ./pc_example
 *
 * No custom output needed — microlog's built-in puts() works on desktops.
 */

#define MICROLOG_COLOR 1
#define MICROLOG_IMPL
#include "microlog.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* Demo: a fake sensor reading task */
static int read_sensor(void) {
    return rand() % 1024;
}

static void process_data(int val) {
    if (val > 800) {
        log_warn("Sensor value %d above threshold", val);
    } else {
        log_debug("Sensor value %d OK", val);
    }
}

int main(void) {
    srand((unsigned)time(NULL));

    microlog_set_level(MICROLOG_DEBUG);
    log_info("PC example started");

    for (int i = 0; i < 5; i++) {
        log_info("Iteration %d/5", i + 1);
        int val = read_sensor();
        process_data(val);
    }

    log_error("Simulated error: device not responding");
    log_fatal("Out of memory");

    return 0;
}
