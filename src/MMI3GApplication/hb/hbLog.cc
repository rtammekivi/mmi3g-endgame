/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 getpid=0x0804968c sprintf=0x0804bf58 vsnprintf=0x08049d70 slogf=0x0804b660 __get_errno_ptr=0x0804acc0 strerror=0x080491bc fprintf=0x0804a7f0 */
typedef __builtin_va_list va_list;

extern "C" int getpid();
extern "C" int sprintf(char *buf, const char *fmt, ...);
extern "C" int vsnprintf(char *buf, unsigned size, const char *fmt, va_list ap);
extern "C" int slogf(int opcode, int severity, const char *fmt, ...);
extern "C" int *__get_errno_ptr();
extern "C" char *strerror(int err);
extern "C" int fprintf(void *stream, const char *fmt, ...);

extern const char msgPid[] __asm__("s_093d7f04");
extern const char logData[] __asm__("d_093d7f0d");
extern const char msgSyslogFailed[] __asm__("s_093d7f14");
extern char hbStderr[] __asm__("d_09a61720");

void hbLogV(int module, int level, const char *fmt, va_list ap) __asm__("FUN_08095d2c");
void hbLog(int module, int level, const char *fmt, ...) __asm__("FUN_08082e60");

void hbLog(int module, int level, const char *fmt, ...)
{
    va_list ap;
    __builtin_va_start(ap, fmt);
    hbLogV(module, level, fmt, ap);
    __builtin_va_end(ap);
}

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
