/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int GRemote_onSendResp(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074d0");
void GRemoteCtrl_ModeChanged(struct GRemoteCtrl *grc, int mode) __asm__("FUN_081076fc");
void GRemoteCtrl_AudioSwitched(struct GRemoteCtrl *grc, int mode) __asm__("FUN_0810776c");
int GRemoteCtrl_AudioActive(struct GRemoteCtrl *grc) __asm__("FUN_0810778a");
int GRemoteCtrl_GetFd40(struct GRemoteCtrl *grc) __asm__("FUN_081077a0");
void GRemoteCtrl_SetFa0(struct GRemoteCtrl *grc, int v) __asm__("FUN_081077b4");
int GRemoteCtrl_GetFa0(struct GRemoteCtrl *grc) __asm__("FUN_081077cc");
void GRemoteCtrl_SetF90(struct GRemoteCtrl *grc, int v) __asm__("FUN_081077de");
int GRemoteCtrl_GetF90(struct GRemoteCtrl *grc) __asm__("FUN_081077f6");
void GRemoteCtrl_SetF94(struct GRemoteCtrl *grc, int v) __asm__("FUN_08107808");
int GRemoteCtrl_GetF94(struct GRemoteCtrl *grc) __asm__("FUN_08107820");
void GRemoteCtrl_SetF8c(struct GRemoteCtrl *grc, int v) __asm__("FUN_08107832");
int GRemoteCtrl_GetF8c(struct GRemoteCtrl *grc) __asm__("FUN_0810784a");
void GRemoteCtrl_SetFa4(struct GRemoteCtrl *grc, int v) __asm__("FUN_0810785c");
int GRemoteCtrl_GetFa4(struct GRemoteCtrl *grc) __asm__("FUN_08107874");
int GRemoteCtrl_CallIdle(struct GRemoteCtrl *grc) __asm__("FUN_08107886");
int GRemoteCtrl_CallActive(struct GRemoteCtrl *grc) __asm__("FUN_081078d0");
int GRemoteCtrl_CallIncoming(struct GRemoteCtrl *grc) __asm__("FUN_0810791c");
int GRemoteCtrl_CallWaiting(struct GRemoteCtrl *grc) __asm__("FUN_08107968");

extern int GRemoteCtrl_mode __asm__("d_083aff34");

void GRemoteCtrl_ModeChanged(struct GRemoteCtrl *grc, int mode)
{
    grc->cfg.f88 = mode;
    if (GRemoteCtrl_mode == 5 && mode == 4) {
        GRemote_onSendResp(grc, 99, 0, 0);
        GRemote_onSendResp(grc, 108, 0, 0);
        GRemote_onSendResp(grc, 0xc4, grc->data.dimming, 0);
    }
    GRemoteCtrl_mode = mode;
}

void GRemoteCtrl_AudioSwitched(struct GRemoteCtrl *grc, int mode)
{
    if (mode != 0)
        grc->cfg.f84 = 2;
    else
        grc->cfg.f84 = mode;
}

int GRemoteCtrl_AudioActive(struct GRemoteCtrl *grc)
{
    return grc->cfg.f84 == 2;
}

int GRemoteCtrl_GetFd40(struct GRemoteCtrl *grc)
{
    return grc->data.fd40;
}

void GRemoteCtrl_SetFa0(struct GRemoteCtrl *grc, int v)
{
    grc->cfg.fa0 = v != 0;
}

int GRemoteCtrl_GetFa0(struct GRemoteCtrl *grc)
{
    return grc->cfg.fa0;
}

void GRemoteCtrl_SetF90(struct GRemoteCtrl *grc, int v)
{
    grc->cfg.f90 = v != 0;
}

int GRemoteCtrl_GetF90(struct GRemoteCtrl *grc)
{
    return grc->cfg.f90;
}

void GRemoteCtrl_SetF94(struct GRemoteCtrl *grc, int v)
{
    grc->cfg.f94 = v != 0;
}

int GRemoteCtrl_GetF94(struct GRemoteCtrl *grc)
{
    return grc->cfg.f94;
}

void GRemoteCtrl_SetF8c(struct GRemoteCtrl *grc, int v)
{
    grc->cfg.f8c = v != 0;
}

int GRemoteCtrl_GetF8c(struct GRemoteCtrl *grc)
{
    return grc->cfg.f8c;
}

void GRemoteCtrl_SetFa4(struct GRemoteCtrl *grc, int v)
{
    grc->cfg.fa4 = v != 0;
}

int GRemoteCtrl_GetFa4(struct GRemoteCtrl *grc)
{
    return grc->cfg.fa4;
}

int GRemoteCtrl_CallIdle(struct GRemoteCtrl *grc)
{
    unsigned int i;
    int found = 0;

    for (i = 0; i <= 6; i++)
        if (grc->data.call[i].used != 0 && grc->data.call[i].state == 0) {
            if (found == 0)
                found = i + 1;
            else
                return -1;
        }
    return found;
}

int GRemoteCtrl_CallActive(struct GRemoteCtrl *grc)
{
    unsigned int i;
    int found = 0;

    for (i = 0; i <= 6; i++)
        if (grc->data.call[i].used != 0 && grc->data.call[i].state == 1) {
            if (found == 0)
                found = i + 1;
            else
                return -1;
        }
    return found;
}

int GRemoteCtrl_CallIncoming(struct GRemoteCtrl *grc)
{
    unsigned int i;
    int found = 0;

    for (i = 0; i <= 6; i++)
        if (grc->data.call[i].used != 0 && grc->data.call[i].state == 4) {
            if (found == 0)
                found = i + 1;
            else
                return -1;
        }
    return found;
}

int GRemoteCtrl_CallWaiting(struct GRemoteCtrl *grc)
{
    unsigned int i;
    int found = 0;

    for (i = 0; i <= 6; i++)
        if (grc->data.call[i].used != 0 && grc->data.call[i].state == 5) {
            if (found == 0)
                found = i + 1;
            else
                return -1;
        }
    return found;
}
