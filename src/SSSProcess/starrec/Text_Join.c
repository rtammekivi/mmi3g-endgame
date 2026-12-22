/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

#include <stdarg.h>

void Text_Join(char *text, unsigned int size, const char *part, ...) __asm__("FUN_080aa430");

extern char s_0815ea78[];

void Text_Join(char *text, unsigned int size, const char *part, ...)
{
    va_list args;
    unsigned int len;

    StarRec_PAL_strcpy(text, s_0815ea78);
    va_start(args, part);
    while (part != 0) {
        len = StarRec_PAL_strlen(part);
        if (len > size)
            break;
        size -= len;
        StarRec_PAL_strcat(text, part);
        text += len;
        part = va_arg(args, const char *);
    }
    va_end(args);
}
