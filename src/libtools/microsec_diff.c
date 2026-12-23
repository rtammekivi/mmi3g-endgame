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

extern int log_level __attribute__((visibility("hidden")));
extern long long (*log_clock)(void) __attribute__((visibility("hidden")));
extern int StarRec_PAL_sprintf(char *s, const char *f, ...);
extern void ring_put(const char *s) __asm__("FUN_00029ae4") __attribute__((visibility("hidden")));

int microsec_diff(CCC *c, long long t, long long q) __asm__("FUN_00029c08");

int microsec_diff(CCC *c, long long t, long long q)
{
    long long d = c->clock.diff(q, t);

    if (d <= -(2000LL << 32) || d >= (2000LL << 32)) {
        c->clock.errors++;
        if (log_level > 0) {
            char msg[400];
            char line[500];
            long long now = log_clock();
            int sec = now / 1000000;

            StarRec_PAL_sprintf(msg, "*** Fatal Error *** Microsec_Diff: Out of bounds exception.\n");
            StarRec_PAL_sprintf(line, " VL%d %6d.%06d %s", 1, sec, (int)(now - sec * 1000000LL), msg);
            ring_put(line);
        }
        return (int)(d * 1000 / c->clock.freq) * 1000;
    }
    return d * 1000000 / c->clock.freq;
}
