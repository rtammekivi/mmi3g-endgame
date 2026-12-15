/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdm.h"

int GdmDb_Count(void *db) __asm__("FUN_080533a4");
int GdmDb_Loaded(void *db) __asm__("FUN_0805367e");

int GDM_IsComplete(struct Gdm *g, void *arg, int *out) __asm__("FUN_08051380");

int GDM_IsComplete(struct Gdm *g, void *arg, int *out)
{
    int ret = 0;
    int n;
    int m;

    if (g == 0 || arg == 0 || out == 0) {
        ret = 7;
    } else {
        *out = 0;
        n = GdmDb_Count(g->f8);
        if (n < 0) {
            ret = 11;
        } else {
            m = GdmDb_Loaded(g->f8);
            if (m < 0)
                ret = 11;
            else if (m == n)
                *out = 1;
        }
    }
    return ret;
}
