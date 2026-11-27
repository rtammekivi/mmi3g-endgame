/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

int GRemoteCtrl_CMEESet(struct GRemoteCtrl *grc, void *args) __asm__("FUN_081149ec");
int ATCmd_VGSSet(struct ATCtx *at, void *args) __asm__("FUN_08116de0");

int ATCmd_VGSSet(struct ATCtx *at, void *args)
{
    return GRemoteCtrl_CMEESet(at->grc, args);
}
