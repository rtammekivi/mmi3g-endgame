/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");
void AT_Error(struct ATCtx *at, unsigned int code) __asm__("FUN_08114bf8");

int ATCmd_COPSManual(struct ATCtx *at, void *args) __asm__("FUN_08115890");

int ATCmd_COPSManual(struct ATCtx *at, void *args)
{
    int ok = 1;
    char mode = 1;

    if (GRemoteCtrl_SendCmd(at->grc, 36, &mode, 1) == 0)
        AT_Error(at, 100);
    else
        ok = 0;
    return ok;
}
