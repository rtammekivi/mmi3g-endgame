/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

#include <stdarg.h>

void Text_Invert(char *dest, unsigned int size, const char *text) __asm__("FUN_080a8d7c");
void Text_JoinInverted(char *text, unsigned int size, const char *part, ...) __asm__("FUN_080a8da0");

extern char s_0815ea78[];

void Text_JoinInverted(char *text, unsigned int size, const char *part, ...)
{
    va_list args;
    unsigned int pos;

    text = StarRec_PAL_strcpy(text, s_0815ea78);
    pos = StarRec_PAL_strlen(text);
    va_start(args, part);
    while (part != 0 && pos < size) {
        Text_Invert(text + pos, size - pos, part);
        pos += StarRec_PAL_strlen(part);
        part = va_arg(args, const char *);
    }
    va_end(args);
}
