/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

extern "C" void abort() __attribute__((noreturn));

struct H0804625c {
    void (*fn)(void *);
    void *arg;
};

extern H0804625c hook0804625c __asm__("d_080504ac");
void log0804625c(int code, int level, const char *fmt, __builtin_va_list ap) __asm__("FUN_080465cc");
void fatal(int code, const char *fmt, ...) __asm__("FUN_0804625c") __attribute__((noreturn));

void fatal(int code, const char *fmt, ...)
{
    __builtin_va_list ap;
    __builtin_va_start(ap, fmt);
    log0804625c(code, 1, fmt, ap);
    hook0804625c.fn(hook0804625c.arg);
    abort();
}
