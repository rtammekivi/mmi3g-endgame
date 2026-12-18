/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saip.h"

int SaopEndCb_Create(struct SaopCb **out, void *owner) __asm__("FUN_080f7af8");

int SaopEndCb_Create(struct SaopCb **out, void *owner)
{
    int ret = 0;
    struct SaopCb *c;

    if (out == 0 || *out != 0 || owner == 0)
        ret = 1;
    else {
        c = internStarRec_PAL_calloc(1, sizeof(*c));
        if (c == 0)
            ret = 2;
        else {
            c->owner = owner;
            c->fn = 0;
            c->arg = 0;
            *out = c;
        }
    }
    return ret;
}
