/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: ClockPeriod=0x080491f4 ClockAdjust=0x0804a1d0 __fixunssfdi=0x0804b3a4 __udivdi3_i4=0x0804ab70 __fpscr_values=0x09a61230 */

struct _clockperiod {
    unsigned long nsec;
    long fract;
};

struct _clockadjust {
    unsigned long tick_count;
    long tick_nsec_inc;
};

struct timespec {
    unsigned tv_sec;
    long tv_nsec;
};

extern "C" int ClockPeriod(int id, const _clockperiod *set, _clockperiod *get, int reserved);
extern "C" int ClockAdjust(int id, const _clockadjust *set, _clockadjust *get);

class CSGTimeClockHBTime {
public:
    int adjust(long long offset, timespec duration) __asm__("FUN_089c5f1c");
};

static inline int bothSet(long nanoseconds, long long offset)
{
    return nanoseconds != 0 && offset != 0;
}

int CSGTimeClockHBTime::adjust(long long offset, timespec duration)
{
    int result;
    if (duration.tv_sec != 0 && bothSet(duration.tv_nsec, offset)) {
        _clockperiod period;
        result = ClockPeriod(0, 0, &period, 0);
        if (result != -1) {
            float seconds = duration.tv_sec;
            float tick = period.nsec * 1e-9;
            float fraction = duration.tv_nsec * 1e-9;
            unsigned long long ticks = (unsigned long long)((seconds + fraction) / tick);
            if (ticks == 0) {
                result = -1;
            } else {
                _clockadjust adjustment;
                adjustment.tick_nsec_inc = offset / ticks;
                adjustment.tick_count = ticks;
                result = ClockAdjust(0, &adjustment, 0);
            }
        }
    } else {
        result = -1;
    }
    return result;
}
