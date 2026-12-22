/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

void Text_AppendNumber(char *dest, int size, const char *prefix, int number,
                       const char *suffix) __asm__("FUN_080af6c4");

void Text_AppendNumber(char *dest, int size, const char *prefix, int number, const char *suffix)
{
    StarRec_PAL_strcpy(dest, prefix);
    int2dezstr(number, dest + StarRec_PAL_strlen(dest));
    StarRec_PAL_strcat(dest, suffix);
}
