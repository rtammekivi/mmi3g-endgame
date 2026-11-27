/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

unsigned short bt_os_strlen(const char *s) __asm__("FUN_081d5cac");

unsigned short bt_os_strlen(const char *s)
{
    return StarRec_PAL_strlen(s);
}
