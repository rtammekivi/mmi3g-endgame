/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
#include "gremotectrl.h"

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GRemoteCtrl_LinkInit(void *link, void *cfg) __asm__("FUN_08114b94");
int GRemoteCtrl_LinkDeInit(void *link) __asm__("FUN_08114bdc");
int RcssSwDl_Done(struct GRemoteCtrl *rc) __asm__("FUN_0810006c");
int GRemoteCtrl_Init(struct GRemoteCtrl *grc, void *owner) __asm__("FUN_08107088");
int GRemote_DeInit(struct GRemoteCtrl *grc) __asm__("FUN_081070f4");
int RcssSwDl_DldCallback(struct GRemoteCtrl *grc) __asm__("FUN_0810713c");

int GRemoteCtrl_Init(struct GRemoteCtrl *grc, void *owner)
{
    int ret = -100;

    if (grc != 0) {
        if (grc->init)
            goto out;
        StarRec_PAL_memset(grc, 0, sizeof(*grc));
        grc->owner = owner;
        StarRec_PAL_memset(&grc->cfg, 0, sizeof(grc->cfg));
        grc->self = grc;
        ret = GRemoteCtrl_LinkInit(grc->link, &grc->cfg);
        if (ret == 0)
            grc->init = 1;
    }
out:
    return ret;
}

int GRemote_DeInit(struct GRemoteCtrl *grc)
{
    int ret = -100;

    if (grc != 0 && grc->init != 0) {
        ret = GRemoteCtrl_LinkDeInit(grc->link);
        grc->init = 0;
        RcssSwDl_Done(grc);
    }
    return ret;
}

int RcssSwDl_DldCallback(struct GRemoteCtrl *grc)
{
    if (grc == 0 || !grc->opened)
        return 1;
    return grc->open.func(grc->open.arg) == -1;
}
