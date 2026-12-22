/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: ClockTime=0x0804aa74 ClockId=0x0804ca2c delay=0x0804be08 clock_gettime=0x08048c28 vsnprintf=0x08049d70 memcpy=0x08049910 */
typedef __builtin_va_list va_list;

struct CHBTimeSpec {
    unsigned m_seconds;
    int m_nanoseconds;
};

extern "C" {
int ClockTime(int id, const unsigned long long *next, unsigned long long *old);
int ClockId(int process, int thread);
unsigned delay(unsigned milliseconds);
int clock_gettime(int id, CHBTimeSpec *time);
int vsnprintf(char *buffer, unsigned size, const char *format, va_list arguments);
}
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char operatingSystemFile[] __asm__("s_093d5f08");

unsigned long long hbClockGet(int id) __asm__("FUN_08080730");
void hbSleep(unsigned milliseconds) __asm__("FUN_08080784");
unsigned hbMilliseconds() __asm__("FUN_080807ac");
int hbFormatV(char *buffer, unsigned size, const char *format, va_list arguments) __asm__("FUN_08080870");
unsigned long long hbDeadline(int timeout) __asm__("FUN_08080a58");

unsigned long long hbClockGet(int id)
{
    unsigned long long now = 0;
    int failed = ClockTime(id, 0, &now) == -1;
    if (now == 0)
        ++now;
    if (failed)
        return 0;
    return now;
}

void hbSleep(unsigned milliseconds)
{
    while (milliseconds != 0)
        milliseconds = delay(milliseconds);
}

unsigned hbMilliseconds()
{
    CHBTimeSpec time;
    clock_gettime(0, &time);
    unsigned milliseconds = time.m_seconds * 1000;
    milliseconds += (unsigned long long)((unsigned)time.m_nanoseconds / 1000000);
    return milliseconds;
}

int hbFormatV(char *buffer, unsigned size, const char *format, va_list arguments)
{
    int length = 0;
    int invalid = buffer == 0 && size != 0;
    if (invalid)
        hbAssertFailed(298, operatingSystemFile);
    else if (size != 0) {
        length = vsnprintf(buffer, size, format, arguments);
        if ((int)size >= length)
            return length;
        length = size - 1;
    }
    return length;
}

unsigned long long hbDeadline(int timeout)
{
    unsigned long long deadline = (unsigned long long)-1;
    if (timeout >= 0) {
        if (timeout != -1) {
        deadline = hbClockGet(2);
        int failed = deadline == 0;
        deadline += (unsigned long long)(unsigned)timeout * 1000000;
        if (failed)
            return 0;
        }
    }
    return deadline;
}
