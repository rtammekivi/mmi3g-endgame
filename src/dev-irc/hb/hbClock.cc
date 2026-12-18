/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
extern "C" int *__get_errno_ptr() __attribute__((__const__));
extern "C" int ClockTime(int id, const unsigned long long *set, unsigned long long *old);

void hbAssertFailed(int line, const char *file) __asm__("FUN_0806bc78");
unsigned long long hbClockTime(unsigned long long *time) __asm__("FUN_0806abd8");
unsigned long long hbClockGet(int id) __asm__("FUN_0806ab84");
extern const char sourceFileClock[] __asm__("s_08072f44");

unsigned long long hbClockGet(int id)
{
    unsigned long long t = 0;
    int failed = ClockTime(id, 0, &t) == -1;
    if (t == 0)
        t++;
    return failed ? 0 : t;
}

unsigned long long hbClockTime(unsigned long long *time)
{
    unsigned long long now = hbClockGet(2);
    int *errnoPtr = __get_errno_ptr();
    int saved = *errnoPtr;
    if (now == 0)
        hbAssertFailed(199, sourceFileClock);
    *errnoPtr = saved;
    if (time)
        *time = now;
    return now;
}
