/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCfg {
    char pad0[0x7c];
    int clcc;
};

struct ATCtx {
    char pad0[8];
    struct ATCfg *cfg;
    struct GRemoteCtrl *grc;
};

int AT_ParamInt(void *args, int idx, unsigned int *out) __asm__("FUN_0815852c");
int AT_Exec(struct ATCtx *at, unsigned int cmd) __asm__("FUN_08114c40");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");

int ATCmd_CLCCSet(struct ATCtx *at, void *args) __asm__("FUN_08115780");

int ATCmd_CLCCSet(struct ATCtx *at, void *args)
{
    unsigned int v;
    int rc;

    rc = AT_ParamInt(args, 0, &v);
    if (rc == 0) {
        if (v > 1)
            rc = 3;
        else {
            at->cfg->clcc = v != 0;
            if (AT_Exec(at, 94) != 0)
                rc = 2;
        }
    }
    return AT_Result(at, rc);
}
