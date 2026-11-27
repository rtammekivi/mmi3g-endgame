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

int ATCmd_CCWASet(struct ATCtx *at, void *args) __asm__("FUN_08116140");

int ATCmd_CCWASet(struct ATCtx *at, void *args)
{
    unsigned int count;
    unsigned int v[2];
    int rc;

    rc = AT_ParamCount(args, (int *)&count);
    if (rc != 0)
        goto out;
    rc = AT_ParamInt(args, 0, &v[0]);
    if (rc != 0)
        goto out;
    if (v[0] > 2) {
        rc = 3;
        goto out;
    }
    v[1] = 1;
    if (count > 1) {
        rc = AT_ParamInt(args, 1, &v[1]);
        if (rc != 0)
            goto out;
    }
    switch (v[1]) {
    case 1:
        v[1] = 0;
        break;
    case 2:
        v[1] = 1;
        break;
    case 4:
        v[1] = 2;
        break;
    default:
        rc = 3;
        break;
    }
    if (rc == 0 && GRemoteCtrl_SendCmd(at->grc, 41, v, 8) == 0)
        rc = 2;
out:
    return AT_Result(at, rc);
}
