/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
#include "gremotectrl.h"

int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
const char *GRemoteCtrl_CurName(struct GRemoteCtrl *grc) __asm__("FUN_081075d8");
int GRemoteCtrl_GetCur(struct GRemoteCtrl *grc) __asm__("FUN_08107608");
void GRemoteCtrl_SetCur(struct GRemoteCtrl *grc, int v) __asm__("FUN_0810761a");
int GRemoteCtrl_NameToId(const char *name) __asm__("FUN_0810762c");
void GRemoteCtrl_SetF9c(struct GRemoteCtrl *grc, int v) __asm__("FUN_08107678");
int GRemoteCtrl_GetF9c(struct GRemoteCtrl *grc) __asm__("FUN_08107690");
void GRemoteCtrl_SetF98(struct GRemoteCtrl *grc, int v) __asm__("FUN_081076a2");
int GRemoteCtrl_GetF98(struct GRemoteCtrl *grc) __asm__("FUN_081076ba");
void GRemoteCtrl_SetFd54(struct GRemoteCtrl *grc, int v) __asm__("FUN_081076cc");
int GRemoteCtrl_GetFd54(struct GRemoteCtrl *grc) __asm__("FUN_081076e6");

extern const char *const GRemoteCtrl_names[] __asm__("d_083afefc");

const char *GRemoteCtrl_CurName(struct GRemoteCtrl *grc)
{
    struct GRemoteCtrl_Elem *e = &grc->data.elem[grc->cfg.f5c];

    return GRemoteCtrl_names[e->id];
}

int GRemoteCtrl_GetCur(struct GRemoteCtrl *grc)
{
    return grc->cfg.f5c;
}

void GRemoteCtrl_SetCur(struct GRemoteCtrl *grc, int v)
{
    grc->cfg.f5c = v;
}

int GRemoteCtrl_NameToId(const char *name)
{
    signed char i;

    if (name != 0)
        for (i = 0; i <= 12; i++)
            if (StarRec_PAL_strcmp(GRemoteCtrl_names[i], name) == 0)
                return i;
    return 13;
}

void GRemoteCtrl_SetF9c(struct GRemoteCtrl *grc, int v)
{
    grc->cfg.f9c = v != 0;
}

int GRemoteCtrl_GetF9c(struct GRemoteCtrl *grc)
{
    return grc->cfg.f9c;
}

void GRemoteCtrl_SetF98(struct GRemoteCtrl *grc, int v)
{
    grc->cfg.f98 = v != 0;
}

int GRemoteCtrl_GetF98(struct GRemoteCtrl *grc)
{
    return grc->cfg.f98;
}

void GRemoteCtrl_SetFd54(struct GRemoteCtrl *grc, int v)
{
    grc->data.fd54 = v != 0;
}

int GRemoteCtrl_GetFd54(struct GRemoteCtrl *grc)
{
    return grc->data.fd54;
}
