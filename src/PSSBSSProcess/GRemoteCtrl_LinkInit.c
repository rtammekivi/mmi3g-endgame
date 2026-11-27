/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCtx {
    char pad0[4];
    int f4;
    struct GRemoteCtrl_Cfg *cfg;
    struct GRemoteCtrl *grc;
};

int AT_Init(struct ATCtx *at, const void *cmds) __asm__("FUN_081577c0");
void GRemoteCtrl_LinkSet(struct GRemoteCtrl *grc, int v) __asm__("FUN_08107574");
int GRemoteCtrl_LinkInit(struct ATCtx *at, struct GRemoteCtrl_Cfg *cfg) __asm__("FUN_08114b94");

extern const char AT_cmdSet[] __asm__("d_083044f8");

int GRemoteCtrl_LinkInit(struct ATCtx *at, struct GRemoteCtrl_Cfg *cfg)
{
    at->cfg = cfg;
    at->f4 = 0;
    if (AT_Init(at, AT_cmdSet) != 0)
        return 1;
    at->grc->cfg.fcc = 200;
    GRemoteCtrl_LinkSet(at->grc, 1);
    return 0;
}
