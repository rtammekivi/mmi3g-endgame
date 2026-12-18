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
