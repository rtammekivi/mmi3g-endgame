/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdm.h"

int GDM_GetBuffers(struct Gdm *g, void **a, void **b) __asm__("FUN_0805141c");

int GDM_GetBuffers(struct Gdm *g, void **a, void **b)
{
    int ret = 0;

    if (g == 0 || a == 0 || b == 0) {
        ret = 7;
    } else {
        *a = g->f12;
        *b = g->f20;
    }
    return ret;
}
