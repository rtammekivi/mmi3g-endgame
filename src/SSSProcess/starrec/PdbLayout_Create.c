/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "codecs.h"

struct PdbParams {
    int f0;
    int f4;
    int f8;
};

struct PdbLayout {
    short sizes[16];
    int count;
    int size;
    struct PdbParams params;
};

int PdbLayout_Create(struct PdbLayout **layout, const struct PdbParams *params) __asm__("FUN_080a49a4");

int PdbLayout_Create(struct PdbLayout **layout, const struct PdbParams *params)
{
    struct PdbLayout *p;
    int ret;
    int i;

    if (layout == 0 || params == 0)
        ret = 1;
    else {
        p = internStarRec_PAL_calloc(1, sizeof(*p));
        if (p == 0)
            ret = 1;
        else {
            p->params.f0 = params->f0;
            p->params.f4 = params->f4;
            p->params.f8 = params->f8;
            for (i = 0; i < 16; i++)
                p->sizes[i] = 0;
            p->count = 0;
            p->size = 8;
            *layout = p;
            ret = 0;
        }
    }
    return ret;
}
