/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdm.h"

int GCFParse_DeInit(void **parser);
void internStarRec_PAL_free(void *p);
int dynstring_deInit(dynstring_t **ds);
int GdmRes_Free(void *r) __asm__("FUN_080a8278");
int GdmDb_Free(void **db) __asm__("FUN_08052d1c");

int GDM_Free(struct Gdm **pg) __asm__("FUN_08050070");

int GDM_Free(struct Gdm **pg)
{
    int ret = 0;
    struct Gdm *g;

    if (pg == 0) {
        ret = 7;
    } else {
        g = *pg;
        *pg = 0;
        if (g != 0) {
            if (g->f0 != 0 && GdmRes_Free(g->f0) != 0)
                ret = 28;
            if (g->f8 != 0 && GdmDb_Free(&g->f8) != 0)
                ret = 28;
            if (g->parser != 0 && GCFParse_DeInit(&g->parser) != 0)
                ret = 28;
            if (g->err != 0 && dynstring_deInit(&g->err) != 0)
                ret = 28;
            internStarRec_PAL_free(g);
        }
    }
    return ret;
}
