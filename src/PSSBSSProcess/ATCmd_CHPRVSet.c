/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCtx {
    char pad0[8];
    struct GRemoteCtrl_Cfg *cfg;
    struct GRemoteCtrl *grc;
};

int AT_ParamInt(void *args, int idx, unsigned int *out) __asm__("FUN_0815852c");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");
int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");
int ATCmd_CHPRVSet(struct ATCtx *at, void *args) __asm__("FUN_08115068");

int ATCmd_CHPRVSet(struct ATCtx *at, void *args)
{
    unsigned int n;
    int rc;

    rc = AT_ParamInt(args, 0, &n);
    if (rc == 0) {
        if (n > 2)
            n = 2;
        at->cfg->f60 = n != 0;
        if (GRemoteCtrl_SendCmd(at->grc, 14, &n, 1) == 0)
            rc = 2;
    }
    return AT_Result(at, rc);
}
