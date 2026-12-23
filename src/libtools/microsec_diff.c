#include "cc_log.h"

typedef struct CCClock {
    long long (*diff)(long long a, long long b);
    long long freq;
    int w12[4];
    int errors;
} CCClock;

typedef struct CCC {
    int w0[16];
    CCClock clock;
} CCC;

const char microsec_error[] __attribute__((visibility("hidden"), aligned(4))) =
    "*** Fatal Error *** Microsec_Diff: Out of bounds exception.\n";
const char log_format[] __attribute__((visibility("hidden"), aligned(4))) = " VL%d %6d.%06d %s";

int microsec_diff(CCC *c, long long t, long long q) __asm__("FUN_00029c08");

int microsec_diff(CCC *c, long long t, long long q)
{
    CC_LOG_BUFFERS;
    long long d = c->clock.diff(q, t);

    if (d <= -(2000LL << 32) || d >= (2000LL << 32)) {
        c->clock.errors++;
        CC_LOG(1, microsec_error);
        return (int)(d * 1000 / c->clock.freq) * 1000;
    }
    return d * 1000000 / c->clock.freq;
}
