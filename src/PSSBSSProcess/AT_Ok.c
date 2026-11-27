/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

void AT_SendOk(struct GRemoteCtrl *grc) __asm__("FUN_08119488");
void AT_Ok(struct ATCtx *at) __asm__("FUN_08114d30");

void AT_Ok(struct ATCtx *at)
{
    AT_SendOk(at->grc);
}
