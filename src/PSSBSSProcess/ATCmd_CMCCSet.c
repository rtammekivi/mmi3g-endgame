/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCfg {
    char pad0[0x88];
    int cmcc;
};

struct ATCtx {
    char pad0[8];
    struct ATCfg *cfg;
    struct GRemoteCtrl *grc;
};

int AT_ParamCount(void *args, int *count) __asm__("FUN_08158618");
int AT_ParamInt(void *args, int idx, unsigned int *out) __asm__("FUN_0815852c");
int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");
int AT_Exec(struct ATCtx *at, unsigned int cmd) __asm__("FUN_08114c40");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");

int ATCmd_CMCCSet(struct ATCtx *at, void *args) __asm__("FUN_08116c10");

int ATCmd_CMCCSet(struct ATCtx *at, void *args)
{
    unsigned int count;
    unsigned int mode;
    unsigned int v;
    int rc;

    rc = AT_ParamCount(args, (int *)&count);
    if (rc != 0)
        goto out;
    rc = AT_ParamInt(args, 0, &mode);
    if (rc != 0)
        goto out;
    if (mode > 1) {
        rc = 3;
        goto out;
    }
    if (count > 1) {
        rc = AT_ParamInt(args, 1, &v);
        if (rc != 0)
            goto out;
        if (GRemoteCtrl_SendCmd(at->grc, 31, &v, 1) == 0)
            rc = 2;
        else
            at->cfg->cmcc = mode != 0;
    } else if (AT_Exec(at, 31) != 0)
        rc = 2;
    else
        at->cfg->cmcc = mode != 0;
out:
    return AT_Result(at, rc);
}
