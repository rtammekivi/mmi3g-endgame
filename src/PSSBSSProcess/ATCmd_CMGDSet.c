/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

int AT_ParamCount(void *args, int *count) __asm__("FUN_08158618");
int AT_ParamInt(void *args, int idx, unsigned int *out) __asm__("FUN_0815852c");
int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");

int ATCmd_CMGDSet(struct ATCtx *at, void *args) __asm__("FUN_08116814");

int ATCmd_CMGDSet(struct ATCtx *at, void *args)
{
    unsigned int count;
    unsigned int index;
    unsigned int flag;
    int rc;

    rc = AT_ParamCount(args, (int *)&count);
    if (rc != 0)
        goto out;
    rc = AT_ParamInt(args, 0, &index);
    if (rc != 0)
        goto out;
    flag = 0;
    if (count > 1) {
        rc = AT_ParamInt(args, 1, &flag);
        if (rc != 0)
            goto out;
    }
    if (GRemoteCtrl_SendCmd(at->grc, 50, &index, flag) == 0)
        rc = 2;
out:
    return AT_Result(at, rc);
}
