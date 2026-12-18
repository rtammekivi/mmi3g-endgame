/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
typedef __builtin_va_list va_list;

extern "C" void abort() __attribute__((noreturn));

void hbFatalExit(int code, int fatal, const char *fmt, va_list ap) __asm__("FUN_0806d038");
void hbFatal(int code, const char *fmt, ...) __asm__("FUN_0806b144") __attribute__((noreturn));

void hbFatal(int code, const char *fmt, ...)
{
    va_list ap;
    __builtin_va_start(ap, fmt);
    hbFatalExit(code, 1, fmt, ap);
    abort();
}
