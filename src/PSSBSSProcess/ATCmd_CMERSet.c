/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

int AT_ParamInt(void *args, int idx, unsigned int *out) __asm__("FUN_0815852c");
int AT_ParamCount(void *args, unsigned int *count) __asm__("FUN_08158618");
int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");
int ATCmd_CMERSet(struct ATCtx *at, void *args) __asm__("FUN_08116e88");

int ATCmd_CMERSet(struct ATCtx *at, void *args)
{
    unsigned int mode;
    unsigned int n;
    int rc;
    int on;

    rc = AT_ParamInt(args, 0, &mode);
    if (rc != 0)
        goto out;
    if (mode == 0)
        on = 0;
    else {
        rc = AT_ParamCount(args, &n);
        if (rc != 0)
            goto out;
        if (n > 3)
            rc = AT_ParamInt(args, 3, &mode);
        if (rc != 0)
            goto out;
        on = 1;
        if (mode == 0)
            on = 0;
    }
    at->grc->cfg.fb0 = on;
    if (GRemoteCtrl_SendCmd(at->grc, 94, 0, 0) == 0)
        rc = 2;
out:
    return AT_Result(at, rc);
}
