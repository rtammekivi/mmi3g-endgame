/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
extern "C" {
int TimerTimeout(int id, int flags, const void *notify, const unsigned long long *ntime, unsigned long long *otime);
int ClockTime(int id, const unsigned long long *nsec, unsigned long long *old);
int *__get_errno_ptr();
}

int hbTimeoutAt(unsigned long long deadline, int flags) __asm__("FUN_08057060");

int hbTimeoutAt(unsigned long long deadline, int flags)
{
    int r;
    do
        r = TimerTimeout(2, flags, 0, &deadline, 0);
    while (r == -1 && *__get_errno_ptr() == 4);
    return r != -1;
}

unsigned long long hbClockGet(int id) __asm__("FUN_080570b8");

unsigned long long hbClockGet(int id)
{
    unsigned long long t = 0;
    int failed = ClockTime(id, 0, &t) == -1;
    if (t == 0)
        t++;
    if (failed)
        return 0;
    return t;
}

unsigned long long hbDeadline(int ms) __asm__("FUN_0805739c");

unsigned long long hbDeadline(int ms)
{
    unsigned long long r = ~0ULL;
    if (ms >= 0) {
        if (ms != -1) {
            r = hbClockGet(2);
            int bad = r == 0;
            r += (unsigned long long)(unsigned int)ms * 1000000;
            if (bad)
                return 0;
        }
    }
    return r;
}
