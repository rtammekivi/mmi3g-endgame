/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

unsigned char bt_os_strcmp(const char *a, const char *b) __asm__("FUN_081d5c94");

unsigned char bt_os_strcmp(const char *a, const char *b)
{
    return StarRec_PAL_strcmp(a, b);
}
