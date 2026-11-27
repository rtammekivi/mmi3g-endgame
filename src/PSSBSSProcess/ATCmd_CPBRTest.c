/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCfg {
    char pad0[0x38];
    int f38;
};

struct ATCtx {
    char pad0[8];
    struct ATCfg *cfg;
    struct GRemoteCtrl *grc;
};

int AT_Exec(struct ATCtx *at, unsigned int cmd) __asm__("FUN_08114c40");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");

int ATCmd_CPBRTest(struct ATCtx *at, void *args) __asm__("FUN_08115f38");

int ATCmd_CPBRTest(struct ATCtx *at, void *args)
{
    if (at->cfg->f38 == 4)
        return AT_Result(at, 3);
    return AT_Exec(at, 127);
}
