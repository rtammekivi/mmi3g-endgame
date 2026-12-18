/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
typedef __builtin_va_list va_list;

void hbLogV(int module, int level, const char *fmt, va_list ap) __asm__("FUN_080465cc");
void hbLog(int module, int level, const char *fmt, ...) __asm__("FUN_08046300");

void hbLog(int module, int level, const char *fmt, ...)
{
    va_list ap;
    __builtin_va_start(ap, fmt);
    hbLogV(module, level, fmt, ap);
    __builtin_va_end(ap);
}
