/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

int AT_ParamInt(void *args, int idx, unsigned int *out) __asm__("FUN_0815852c");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");
int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");
int ATCmd_CFUNSet(struct ATCtx *at, void *args) __asm__("FUN_08115008");

int ATCmd_CFUNSet(struct ATCtx *at, void *args)
{
    unsigned int n;
    int rc;

    rc = AT_ParamInt(args, 0, &n);
    if (rc == 0) {
        if (n > 1)
            rc = 3;
        else if (GRemoteCtrl_SendCmd(at->grc, 37, &n, 1) == 0)
            rc = 2;
    }
    return AT_Result(at, rc);
}
