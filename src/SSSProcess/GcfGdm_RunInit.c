/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gcfgdm.h"

struct GdmChan {
    int f0;
    int f4;
    int f8;
    int f12;
    struct GdmData *ctx;
};

struct GdmInst {
    struct GdmChan *chan;
};

typedef int (*GdmInitFn)(struct GdmInst *inst);

int GcfGdmData_GetInitFn(struct GdmData *d, GdmInitFn *out) __asm__("FUN_0804e160");

int GcfGdm_RunInit(struct GdmInst *inst) __asm__("FUN_0804c24c");

int GcfGdm_RunInit(struct GdmInst *inst)
{
    int ret = 4;
    GdmInitFn fn = 0;

    if (inst != 0 && inst->chan != 0 && inst->chan->ctx != 0) {
        GcfGdmData_GetInitFn(inst->chan->ctx, &fn);
        if (fn != 0)
            ret = fn(inst);
    }
    return ret;
}
