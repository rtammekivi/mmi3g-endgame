/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include <stdarg.h>

unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int vsnprintf(char *buf, unsigned int n, const char *fmt, va_list ap) __asm__("FUN_08046940");
char *DialUp_FormatAlloc(const char *fmt, int extra, ...) __asm__("FUN_0816180c");

char *DialUp_FormatAlloc(const char *fmt, int extra, ...)
{
    va_list ap;
    unsigned int len;
    char *buf;

    len = StarRec_PAL_strlen(fmt) + extra;
    buf = internStarRec_PAL_malloc(len + 1);
    if (buf == 0)
        return 0;
    va_start(ap, extra);
    if (vsnprintf(buf, len, fmt, ap) < 0) {
        internStarRec_PAL_free(buf);
        return 0;
    }
    return buf;
}
