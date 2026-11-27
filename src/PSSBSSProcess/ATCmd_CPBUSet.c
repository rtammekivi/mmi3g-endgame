/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCfg {
    char pad0[0x80];
    int f80;
};

struct ATCtx {
    char pad0[8];
    struct ATCfg *cfg;
    struct GRemoteCtrl *grc;
};

int AT_ParamInt(void *args, int idx, unsigned int *out) __asm__("FUN_0815852c");
void AT_Ok(struct ATCtx *at) __asm__("FUN_08114d30");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");

int ATCmd_CPBUSet(struct ATCtx *at, void *args) __asm__("FUN_08115ffc");

int ATCmd_CPBUSet(struct ATCtx *at, void *args)
{
    unsigned int v;
    int rc;

    rc = AT_ParamInt(args, 0, &v);
    if (rc == 0) {
        if (v > 1)
            rc = 3;
        else {
            at->cfg->f80 = v != 0;
            AT_Ok(at);
        }
    }
    return AT_Result(at, rc);
}
