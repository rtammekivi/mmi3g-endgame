/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

void GRemoteCtrl_SetF8c(struct GRemoteCtrl *grc, int v) __asm__("FUN_08107832");
void GRemoteCtrl_SetF90(struct GRemoteCtrl *grc, int v) __asm__("FUN_081077de");
void GRemoteCtrl_SetF94(struct GRemoteCtrl *grc, int v) __asm__("FUN_08107808");
void GRemoteCtrl_SetF98(struct GRemoteCtrl *grc, int v) __asm__("FUN_081076a2");
void GRemoteCtrl_SetF9c(struct GRemoteCtrl *grc, int v) __asm__("FUN_08107678");
void GRemoteCtrl_SetFa0(struct GRemoteCtrl *grc, int v) __asm__("FUN_081077b4");
void GRemoteCtrl_SetFa4(struct GRemoteCtrl *grc, int v) __asm__("FUN_0810785c");
int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");

int ATCmd_AmpF1(struct ATCtx *at, void *args) __asm__("FUN_08115698");

int ATCmd_AmpF1(struct ATCtx *at, void *args)
{
    at->grc->cfg.f80 = 1;
    GRemoteCtrl_SetF8c(at->grc, 1);
    GRemoteCtrl_SetF90(at->grc, 1);
    GRemoteCtrl_SetF94(at->grc, 1);
    GRemoteCtrl_SetF98(at->grc, 1);
    at->grc->cfg.fb4 = 1;
    GRemoteCtrl_SetF9c(at->grc, 1);
    GRemoteCtrl_SetFa0(at->grc, 1);
    GRemoteCtrl_SetFa4(at->grc, 1);
    at->grc->cfg.fa8 = 1;
    at->grc->cfg.fac = 1;
    at->grc->cfg.fc8 = 1;
    at->grc->cfg.fb0 = 1;
    return GRemoteCtrl_SendCmd(at->grc, 6, 0, 0) == 0;
}
