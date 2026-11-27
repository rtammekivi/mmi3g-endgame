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
int ATCmd_CHSASet(struct ATCtx *at, void *args) __asm__("FUN_08115374");

int ATCmd_CHSASet(struct ATCtx *at, void *args)
{
    unsigned int n;
    int v;
    int rc;

    rc = AT_ParamInt(args, 0, &n);
    if (rc == 0) {
        if (n > 1)
            rc = 3;
        else {
            if (n == 1) {
                v = 0;
                if (GRemoteCtrl_SendCmd(at->grc, 38, &v, 1) == 0)
                    rc = 2;
            } else if (n == 0 && at->cfg->f54 != 0) {
                v = 1;
                if (GRemoteCtrl_SendCmd(at->grc, 38, &v, 1) == 0)
                    rc = 2;
            }
            at->cfg->f54 = n;
        }
    }
    return AT_Result(at, rc);
}
