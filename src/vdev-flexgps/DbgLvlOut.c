#include <stdarg.h>

int DbgLvlOutput(int fd, int lvl, const char *fmt, va_list ap) __asm__("FUN_08040220");

int DbgLvlOut(int fd, int lvl, const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    return DbgLvlOutput(fd, lvl, fmt, ap);
}
