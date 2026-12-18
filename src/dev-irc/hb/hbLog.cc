/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
typedef __builtin_va_list va_list;

void hbLogV(int module, int level, const char *fmt, va_list ap) __asm__("FUN_0806d038");
void hbLog(int module, int level, const char *fmt, ...) __asm__("FUN_0806b1dc");

void hbLog(int module, int level, const char *fmt, ...)
{
    va_list ap;
    __builtin_va_start(ap, fmt);
    hbLogV(module, level, fmt, ap);
    __builtin_va_end(ap);
}

extern "C" int getpid();
extern "C" int sprintf(char *buf, const char *fmt, ...);
extern "C" int vsnprintf(char *buf, unsigned size, const char *fmt, va_list ap);
extern "C" int slogf(int opcode, int severity, const char *fmt, ...);
extern "C" int *__get_errno_ptr();
extern "C" char *strerror(int err);
extern "C" int fprintf(void *stream, const char *fmt, ...);

extern const char msgPid[] __asm__("s_08073818");
extern const char logData[] __asm__("d_08073821");
extern const char msgSyslogFailed[] __asm__("s_08073828");
extern char hbStderr[] __asm__("d_08075560");

void hbLogV(int module, int level, const char *fmt, va_list ap)
{
    char buf[1028];
    if (!fmt)
        return;
    int n = sprintf(buf, msgPid, getpid());
    if (n >= 0)
        n = vsnprintf(buf + n, 1025 - n, fmt, ap);
    buf[1024] = 0;
    if (n >= 0) {
        n = slogf((module << 20) | 10000, level, logData + 3, buf);
        if (n == -1) {
            int *err = __get_errno_ptr();
            if (*err != 2)
                fprintf(hbStderr, msgSyslogFailed, getpid(), strerror(*err));
        }
    } else {
        fprintf(hbStderr, msgSyslogFailed, getpid(), strerror(*__get_errno_ptr()));
    }
}
