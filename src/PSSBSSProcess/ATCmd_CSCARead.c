/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");
void AT_Error(struct ATCtx *at, unsigned int code) __asm__("FUN_08114bf8");
int ATCmd_CSCARead(struct ATCtx *at, void *arg) __asm__("FUN_08116ce4");

int ATCmd_CSCARead(struct ATCtx *at, void *arg)
{
    char sca[88];
    int ret = 1;

    StarRec_PAL_memset(sca, 0, sizeof sca);
    if (GRemoteCtrl_SendCmd(at->grc, 56, sca, sizeof sca) == 0)
        AT_Error(at, 100);
    else
        ret = 0;
    return ret;
}
