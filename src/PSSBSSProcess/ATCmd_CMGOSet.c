/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCfg {
    char pad0[0x84];
    int smsOrder;
};

struct ATCtx {
    char pad0[8];
    struct ATCfg *cfg;
    struct GRemoteCtrl *grc;
};

int AT_ParamInt(void *args, int idx, unsigned int *out) __asm__("FUN_0815852c");
int AT_Exec(struct ATCtx *at, unsigned int cmd) __asm__("FUN_08114c40");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");

int ATCmd_CMGOSet(struct ATCtx *at, void *args) __asm__("FUN_0811693c");

int ATCmd_CMGOSet(struct ATCtx *at, void *args)
{
    unsigned int mode;
    int rc;

    rc = AT_ParamInt(args, 0, &mode);
    if (rc == 0) {
        if (mode > 1)
            rc = 3;
        else {
            at->cfg->smsOrder = mode != 0;
            if (AT_Exec(at, 163) != 0)
                rc = 2;
        }
    }
    return AT_Result(at, rc);
}
