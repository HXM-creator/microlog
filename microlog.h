/**
 * microlog — ultra-lightweight C logging for embedded systems
 *
 * Usage:
 *   #define MICROLOG_IMPL
 *   #include "microlog.h"
 *
 * Features:
 *   - 6 levels: TRACE..FATAL
 *   - Compile-time level filtering (MICROLOG_LEVEL)
 *   - Runtime level filtering
 *   - Optional ANSI colour output
 *   - Optional file:line tracking
 *   - Custom output function (default: printf over UART)
 *   - No malloc, no static buffers, C99
 *
 * Config macros (define before including):
 *   MICROLOG_LEVEL      — compile-time min level (default MICROLOG_INFO)
 *   MICROLOG_COLOR      — enable ANSI colours (default 0)
 *   MICROLOG_TICK_FN    — tick function returning uint32_t for timestamp
 *   MICROLOG_OUTPUT_FN  — custom output function (default puts via printf)
 *   MICROLOG_DISABLE    — completely disable all logging (default 0)
 */

#ifndef MICROLOG_H
#define MICROLOG_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ── Log levels ──────────────────────────────────────────── */
#define MICROLOG_TRACE  0
#define MICROLOG_DEBUG  1
#define MICROLOG_INFO   2
#define MICROLOG_WARN   3
#define MICROLOG_ERROR  4
#define MICROLOG_FATAL  5

/* ── Defaults ─────────────────────────────────────────────── */
#ifndef MICROLOG_LEVEL
#define MICROLOG_LEVEL MICROLOG_INFO
#endif

#ifndef MICROLOG_COLOR
#define MICROLOG_COLOR 0
#endif

/* ── Public API ───────────────────────────────────────────── */
int  microlog_get_level(void);
void microlog_set_level(int level);

#if !MICROLOG_DISABLE

void microlog_write(int level, const char *file, int line, const char *fmt, ...);

#if MICROLOG_LEVEL <= MICROLOG_TRACE
#define log_trace(...)  microlog_write(MICROLOG_TRACE, __FILE__, __LINE__, __VA_ARGS__)
#else
#define log_trace(...)  ((void)0)
#endif

#if MICROLOG_LEVEL <= MICROLOG_DEBUG
#define log_debug(...)  microlog_write(MICROLOG_DEBUG, __FILE__, __LINE__, __VA_ARGS__)
#else
#define log_debug(...)  ((void)0)
#endif

#if MICROLOG_LEVEL <= MICROLOG_INFO
#define log_info(...)   microlog_write(MICROLOG_INFO,  __FILE__, __LINE__, __VA_ARGS__)
#else
#define log_info(...)   ((void)0)
#endif

#if MICROLOG_LEVEL <= MICROLOG_WARN
#define log_warn(...)   microlog_write(MICROLOG_WARN,  __FILE__, __LINE__, __VA_ARGS__)
#else
#define log_warn(...)   ((void)0)
#endif

#if MICROLOG_LEVEL <= MICROLOG_ERROR
#define log_error(...)  microlog_write(MICROLOG_ERROR, __FILE__, __LINE__, __VA_ARGS__)
#else
#define log_error(...)  ((void)0)
#endif

#if MICROLOG_LEVEL <= MICROLOG_FATAL
#define log_fatal(...)  microlog_write(MICROLOG_FATAL, __FILE__, __LINE__, __VA_ARGS__)
#else
#define log_fatal(...)  ((void)0)
#endif

#else /* MICROLOG_DISABLE */

#define log_trace(...)  ((void)0)
#define log_debug(...)  ((void)0)
#define log_info(...)   ((void)0)
#define log_warn(...)   ((void)0)
#define log_error(...)  ((void)0)
#define log_fatal(...)  ((void)0)

#endif /* MICROLOG_DISABLE */

#ifdef __cplusplus
}
#endif

#endif /* MICROLOG_H */

/* ── Implementation ───────────────────────────────────────── */
#ifdef MICROLOG_IMPL

#include <stdio.h>
#include <stdarg.h>

static int ml_level = MICROLOG_LEVEL;

int microlog_get_level(void)       { return ml_level; }
void microlog_set_level(int level) { ml_level = level; }

#if !MICROLOG_DISABLE

static const char *ml_label(int level) {
    switch (level) {
        case MICROLOG_TRACE: return "TRACE";
        case MICROLOG_DEBUG: return "DEBUG";
        case MICROLOG_INFO:  return "INFO";
        case MICROLOG_WARN:  return "WARN";
        case MICROLOG_ERROR: return "ERROR";
        case MICROLOG_FATAL: return "FATAL";
        default:             return "?";
    }
}

#if MICROLOG_COLOR
static const char *ml_color(int level) {
    switch (level) {
        case MICROLOG_TRACE: return "\033[90m";      /* grey   */
        case MICROLOG_DEBUG: return "\033[36m";      /* cyan   */
        case MICROLOG_INFO:  return "\033[32m";      /* green  */
        case MICROLOG_WARN:  return "\033[33m";      /* yellow */
        case MICROLOG_ERROR: return "\033[31m";      /* red    */
        case MICROLOG_FATAL: return "\033[41;97m";   /* white-on-red */
        default:             return "\033[0m";
    }
}
#define ML_RESET "\033[0m"
#else
#define ML_RESET ""
#endif

#ifndef MICROLOG_OUTPUT_FN
#define MICROLOG_OUTPUT_FN  microlog_default_output
static void microlog_default_output(const char *s) {
    puts(s);
}
#endif

void microlog_write(int level, const char *file, int line, const char *fmt, ...) {
    if (level < ml_level) return;

    char buf[256];
    int pos = 0;

#if MICROLOG_COLOR
    pos += snprintf(buf + pos, sizeof(buf) - pos, "%s", ml_color(level));
#endif

#if defined(MICROLOG_TICK_FN)
    uint32_t tick = MICROLOG_TICK_FN();
    pos += snprintf(buf + pos, sizeof(buf) - pos, "[%6u] ", (unsigned)tick);
#endif

    pos += snprintf(buf + pos, sizeof(buf) - pos, "%-5s ", ml_label(level));

    if (file) {
        pos += snprintf(buf + pos, sizeof(buf) - pos, "%s:%d ", file, line);
    }

    va_list ap;
    va_start(ap, fmt);
    pos += vsnprintf(buf + pos, sizeof(buf) - pos, fmt, ap);
    va_end(ap);

#if MICROLOG_COLOR
    pos += snprintf(buf + pos, sizeof(buf) - pos, "%s", ML_RESET);
#endif

    MICROLOG_OUTPUT_FN(buf);
}

#endif /* !MICROLOG_DISABLE */
#endif /* MICROLOG_IMPL */
