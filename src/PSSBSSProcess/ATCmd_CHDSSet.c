/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCtx {
    char pad0[8];
    struct GRemoteCtrl_Cfg *cfg;
    struct GRemoteCtrl *grc;
};

int AT_ParamInt(void *args, int idx, unsigned int *out) __asm__("FUN_0815852c");
int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");
int ATCmd_CHDSSet(struct ATCtx *at, void *args) __asm__("FUN_08115308");

int ATCmd_CHDSSet(struct ATCtx *at, void *args)
{
    unsigned int n;
    int rc;

    rc = AT_ParamInt(args, 0, &n);
    if (rc == 0) {
        if (n > 1)
            rc = 3;
        else {
            at->cfg->f58 = n != 0;
            if (GRemoteCtrl_SendCmd(at->grc, 22, &n, 1) == 0)
                rc = 2;
        }
    }
    return AT_Result(at, rc);
}
