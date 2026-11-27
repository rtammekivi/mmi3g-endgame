/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

void AT_SendError(struct GRemoteCtrl *grc, unsigned int code) __asm__("FUN_081193e4");
void AT_Error(struct ATCtx *at, unsigned int code) __asm__("FUN_08114bf8");

void AT_Error(struct ATCtx *at, unsigned int code)
{
    AT_SendError(at->grc, code);
}
