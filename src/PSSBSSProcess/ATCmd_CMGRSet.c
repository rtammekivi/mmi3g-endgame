/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

int AT_ParamInt(void *args, int idx, unsigned int *out) __asm__("FUN_0815852c");
int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");

int ATCmd_CMGRSet(struct ATCtx *at, void *args) __asm__("FUN_08116754");

int ATCmd_CMGRSet(struct ATCtx *at, void *args)
{
    unsigned int index;
    int rc;

    rc = AT_ParamInt(args, 0, &index);
    if (rc == 0) {
        if (at->grc->cfg.fcc > 199) {
            if (GRemoteCtrl_SendCmd(at->grc, 59, 0, index) == 0)
                rc = 2;
        } else if (GRemoteCtrl_SendCmd(at->grc, 49, &index, 2) == 0)
            rc = 2;
    }
    return AT_Result(at, rc);
}
