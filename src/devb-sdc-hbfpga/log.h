#ifndef LOG_H
#define LOG_H

#include <stdint.h>
#include <stdlib.h>
#include <sys/slog.h>
#include <sys/slogcodes.h>

typedef struct {
    int severity;
    int level;
    int vendor;
    int device;
    uint32_t id;
    int index;
    int irq;
    unsigned dma_channel;
    unsigned dma_offset;
    unsigned clock;
    unsigned max_freq;
    int priority;
    int medialauncher;
    int clock_gate;
} options_t;

#ifdef OPTIONS_OWNER
extern options_t options;
#else
extern const options_t options;
#endif

#define LOG(lvl, sev, args...)                                                                                       \
    do {                                                                                                             \
        uint8_t module = 0;                                                                                          \
        unsigned shift;                                                                                              \
        if (options.id == 0xffffffff)                                                                                \
            module = 99;                                                                                             \
        else                                                                                                         \
            for (shift = 0; shift < 32; shift += 4)                                                                  \
                module += (options.id >> shift) & 0xf;                                                               \
        if (options.level >= (lvl))                                                                                  \
            slogf(_SLOG_SETCODE(20002, 2200 + module), options.severity | (sev), ##args);                            \
    } while (0)
#define LOG_ERROR(args...) LOG(0, _SLOG_ERROR, ##args)
#define LOG_INFO(args...) LOG(3, _SLOG_INFO, ##args)
#define LOG_DEBUG(args...) LOG(0, _SLOG_DEBUG1, ##args)
#define ASSERT(cond)                                                                                                 \
    do {                                                                                                             \
        if (cond)                                                                                                    \
            ;                                                                                                        \
        else {                                                                                                       \
            LOG_ERROR("%s: assert", __FUNCTION__);                                                                   \
            abort();                                                                                                 \
        }                                                                                                            \
    } while (0)

#endif
