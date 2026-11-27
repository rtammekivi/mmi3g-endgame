/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

int AT_ParamInt(void *args, int idx, unsigned int *out) __asm__("FUN_0815852c");
int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");
int ATCmd_CSMSSet(struct ATCtx *at, void *args) __asm__("FUN_08117000");

int ATCmd_CSMSSet(struct ATCtx *at, void *args)
{
    unsigned int v[4];
    int rc;

    rc = AT_ParamInt(args, 0, &v[1]);
    if (rc == 0) {
        rc = AT_ParamInt(args, 1, &v[2]);
        if (rc == 0) {
            rc = AT_ParamInt(args, 2, &v[3]);
            if (rc == 0 && GRemoteCtrl_SendCmd(at->grc, 58, v, 0) == 0)
                rc = 2;
        }
    }
    return AT_Result(at, rc);
}
