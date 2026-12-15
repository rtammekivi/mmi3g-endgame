/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdm.h"

const char *GDM_GetErrorText(struct Gdm *g) __asm__("FUN_0805144a");

const char *GDM_GetErrorText(struct Gdm *g)
{
    const char *s = 0;

    if (g != 0)
        s = g->err->str;
    return s;
}
