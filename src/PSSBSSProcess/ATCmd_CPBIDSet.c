/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCtx {
    char pad0[8];
    struct GRemoteCtrl_Cfg *cfg;
    struct GRemoteCtrl *grc;
};

int AT_ParamInt(void *args, int idx, unsigned int *out) __asm__("FUN_0815852c");
int AT_Exec(struct ATCtx *at, unsigned int cmd) __asm__("FUN_08114c40");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");
int ATCmd_CPBIDSet(struct ATCtx *at, void *args) __asm__("FUN_08115200");

int ATCmd_CPBIDSet(struct ATCtx *at, void *args)
{
    unsigned int n;
    int rc;

    rc = AT_ParamInt(args, 0, &n);
    if (rc == 0) {
        if (n > 1)
            rc = 3;
        else {
            at->cfg->f8c = n != 0;
            if (AT_Exec(at, 121) != 0)
                rc = 2;
        }
    }
    return AT_Result(at, rc);
}
