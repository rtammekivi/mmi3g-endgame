/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-rerun-cse-after-loop -fweb */
#include <stdarg.h>

int mcEnabled(char module, int level) __asm__("FUN_0806d7f4");
void mcPut(char module, const char *fmt, va_list ap) __asm__("FUN_0806eb98");

void multicoreLog(char module, int level, const char *fmt, ...) __asm__("FUN_0806ee38");

void multicoreLog(char module, int level, const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    if (mcEnabled(module, level))
        mcPut(module, fmt, ap);
    va_end(ap);
}
