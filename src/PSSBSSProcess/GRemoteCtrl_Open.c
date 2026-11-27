/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int RcssSwDl_Init(struct GRemoteCtrl *grc, int mode) __asm__("FUN_08100178");
int GRemoteCtrl_SendMsg(struct GRemoteCtrl *grc, int id, const void *data, int len) __asm__("FUN_08107198");
int GRemoteCtrl_Open(struct GRemoteCtrl *grc, const struct GRemoteCtrl_Open *open) __asm__("FUN_0810722c");

int GRemoteCtrl_Open(struct GRemoteCtrl *grc, const struct GRemoteCtrl_Open *open)
{
    int ret = 0;
    unsigned int i;

    if (grc == 0)
        ret = -100;
    else if (open == 0)
        ret = -1001;
    else if (open->f8 == 0)
        ret = -1002;
    else if (open->func == 0)
        ret = -1003;
    else if (!grc->init)
        ret = -100;
    else if (grc->opened)
        ret = -101;
    else {
        i = 0;
        grc->open = *open;
        grc->opened = 1;
        grc->f92ec = ret;
        grc->cmd = ret;
        StarRec_PAL_memset(&grc->data, 0, sizeof(grc->data));
        grc->data.fd8c = 99;
        grc->data.f310 = 12;
        grc->data.f304 = 4;
        grc->data.f8e98 = 0xff;
        grc->data.fd40 = 1;
        for (i = 0; i <= 12; i++) {
            grc->data.elem[i].id = i;
            grc->data.elem[i].editable = 1;
        }
        StarRec_PAL_memset(&grc->cfg, 0, sizeof(grc->cfg));
        grc->cfg.f28 = 50;
        grc->cfg.f58 = 2;
        grc->cfg.f5c = 3;
        grc->cfg.f2c = 1;
        grc->cfg.f88 = 8;
        grc->cfg.f54 = 0xff;
        if (!grc->swdl) {
            GRemoteCtrl_SendMsg(grc, 5, 0, 1);
        } else {
            GRemoteCtrl_SendMsg(grc, 5, 0, 2);
            if (RcssSwDl_Init(grc, 2) == 0) {
                grc->swdl = 0;
                GRemoteCtrl_SendMsg(grc, 5, 0, 1);
            }
        }
    }
    return ret;
}
