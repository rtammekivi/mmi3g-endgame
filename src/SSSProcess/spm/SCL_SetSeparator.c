/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "scl.h"

int SCL_SetSeparator(struct SCL *scl, unsigned char separator) __asm__("FUN_080846ec");

int SCL_SetSeparator(struct SCL *scl, unsigned char separator)
{
    int ret = 1;

    if (scl == 0)
        ret = 0;
    else
        scl->separator = separator;
    return ret;
}
