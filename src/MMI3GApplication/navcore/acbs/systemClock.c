/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: __divdi3_i4=0x0804ab70 */
enum { MillisecondsPerSecond = 1000, MillisecondsPerTick = 10, NanosecondsPerMillisecond = 1000000 };

typedef struct {
    int m_seconds;
    int m_nanoseconds;
} SClockTime;

extern long long g_clockOffset __asm__("d_09a5bbac");

int readClock(SClockTime *time) __asm__("FUN_08555bec");
unsigned getUptimeMilliseconds() __asm__("FUN_08e882d8");
int lockClock() __asm__("FUN_08e87be4");
int unlockClock() __asm__("FUN_08e87c04");

int getSystemTime(int *milliseconds) __asm__("FUN_08e8b6bc");
void setSystemTime(int seconds, int milliseconds, int ticks) __asm__("FUN_08e8b78c");

int getSystemTime(int *milliseconds)
{
    SClockTime now;
    if (readClock(&now)) {
        long long time;
        lockClock();
        time = g_clockOffset;
        unlockClock();
        if (time == 0)
            return -1;
        time += getUptimeMilliseconds();
        if (milliseconds) {
            long long rest = time - time / MillisecondsPerSecond * MillisecondsPerSecond;
            *milliseconds = rest;
        }
        return time / MillisecondsPerSecond;
    }
    if (milliseconds)
        *milliseconds = now.m_nanoseconds / NanosecondsPerMillisecond;
    return now.m_seconds;
}

void setSystemTime(int seconds, int milliseconds, int ticks)
{
    long long offset = seconds;
    offset *= MillisecondsPerSecond;
    offset += milliseconds;
    offset -= ticks * MillisecondsPerTick;
    lockClock();
    g_clockOffset = offset;
    unlockClock();
}
