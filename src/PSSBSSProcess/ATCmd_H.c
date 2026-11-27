/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");
void AT_Error(struct ATCtx *at, unsigned int code) __asm__("FUN_08114bf8");
int ATCmd_H(struct ATCtx *at, void *arg) __asm__("FUN_08114ea8");

int ATCmd_H(struct ATCtx *at, void *arg)
{
    int ret = 1;

    if (GRemoteCtrl_SendCmd(at->grc, 10, 0, 0) == 0)
        AT_Error(at, 100);
    else
        ret = 0;
    return ret;
}
