/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

void GRemoteCtrl_SetF8c(struct GRemoteCtrl *grc, int v) __asm__("FUN_08107832");
void GRemoteCtrl_SetF90(struct GRemoteCtrl *grc, int v) __asm__("FUN_081077de");
void GRemoteCtrl_SetF94(struct GRemoteCtrl *grc, int v) __asm__("FUN_08107808");
void GRemoteCtrl_SetF9c(struct GRemoteCtrl *grc, int v) __asm__("FUN_08107678");
void GRemoteCtrl_SetFa0(struct GRemoteCtrl *grc, int v) __asm__("FUN_081077b4");
void GRemoteCtrl_SetFa4(struct GRemoteCtrl *grc, int v) __asm__("FUN_0810785c");
int GRemoteCtrl_SendMsg(struct GRemoteCtrl *grc, int id, const void *data, int len) __asm__("FUN_08107198");

int ATResp_IndicatorsEnable(struct GRemoteCtrl *grc, const int *on) __asm__("FUN_0811b3cc");

int ATResp_IndicatorsEnable(struct GRemoteCtrl *grc, const int *on)
{
    if (grc->cfg.f80 == 0)
        return 1;
    if (grc->data.fd50 == 1 && *on != 1) {
        GRemoteCtrl_SetF8c(grc, 0);
        GRemoteCtrl_SetF90(grc, 0);
        GRemoteCtrl_SetF94(grc, 0);
        grc->cfg.fb4 = 0;
        GRemoteCtrl_SetF9c(grc, 0);
        GRemoteCtrl_SetFa0(grc, 0);
        GRemoteCtrl_SetFa4(grc, 0);
        grc->cfg.fa8 = 0;
        grc->cfg.fac = 0;
        grc->cfg.fb0 = 0;
    } else if (grc->data.fd50 != 1 && *on == 1) {
        GRemoteCtrl_SetF8c(grc, 1);
        GRemoteCtrl_SetF90(grc, 1);
        GRemoteCtrl_SetF94(grc, 1);
        grc->cfg.fb4 = 1;
        GRemoteCtrl_SetF9c(grc, 1);
        GRemoteCtrl_SetFa0(grc, 1);
        GRemoteCtrl_SetFa4(grc, 1);
        grc->cfg.fa8 = 1;
        grc->cfg.fac = 1;
        grc->cfg.fb0 = 1;
        GRemoteCtrl_SendMsg(grc, 6, 0, 0);
    }
    return 1;
}
