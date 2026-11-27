/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int RemoteCtrl_WriteFuncExt(void *s, const void *data, unsigned int len, int dnl) __asm__("FUN_080ff3c8");
int GRemoteCtrl_PostMsg(void *c, int id, const void *data, int len) __asm__("FUN_0810e414");
int RcssSwDl_IsActive(struct GRemoteCtrl *grc) __asm__("FUN_081003dc");
int GRemoteCtrl_Write(struct GRemoteCtrl *grc, const void *data, unsigned int len, int dnl) __asm__("FUN_08107168");
int GRemoteCtrl_SendMsg(struct GRemoteCtrl *grc, int id, const void *data, int len) __asm__("FUN_08107198");
int GRemote_Close(struct GRemoteCtrl *grc) __asm__("FUN_081071b8");

int GRemoteCtrl_Write(struct GRemoteCtrl *grc, const void *data, unsigned int len, int dnl)
{
    if (grc == 0 || !grc->opened)
        return 1;
    return RemoteCtrl_WriteFuncExt(grc->owner, data, len, dnl) == -1;
}

int GRemoteCtrl_SendMsg(struct GRemoteCtrl *grc, int id, const void *data, int len)
{
    return GRemoteCtrl_PostMsg(grc->owner, id, data, len) != 0;
}

int GRemote_Close(struct GRemoteCtrl *grc)
{
    int ret = 0;

    if (grc == 0 || !grc->opened)
        ret = -100;
    else {
        if (!grc->swdl)
            GRemoteCtrl_SendMsg(grc, 5, 0, 0);
        else
            RcssSwDl_IsActive(grc);
        grc->opened = 0;
        grc->swdl = 0;
        StarRec_PAL_memset(&grc->cfg, 0, sizeof(grc->cfg));
    }
    return ret;
}
