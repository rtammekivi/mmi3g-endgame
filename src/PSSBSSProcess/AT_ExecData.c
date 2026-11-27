/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");
void AT_Error(struct ATCtx *at, unsigned int code) __asm__("FUN_08114bf8");
int AT_ExecData(struct ATCtx *at, unsigned int cmd, const void *data, int len) __asm__("FUN_08114c10");

int AT_ExecData(struct ATCtx *at, unsigned int cmd, const void *data, int len)
{
    if (GRemoteCtrl_SendCmd(at->grc, cmd, data, len) == 0)
        AT_Error(at, 100);
    return 0;
}
