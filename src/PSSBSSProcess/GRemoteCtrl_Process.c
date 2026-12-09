/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void RcssSwDl_Poll(struct GRemoteCtrl *grc) __asm__("FUN_08100480");
void RcssSwDl_Step(struct GRemoteCtrl *grc) __asm__("FUN_08100530");
void GRemoteCtrl_AbortCmd(struct GRemoteCtrl *grc) __asm__("FUN_08107394");
int AT_Process(void *at, const char *line, unsigned int len) __asm__("FUN_08114d48");
void AT_CheckTimers(struct GRemoteCtrl *grc) __asm__("FUN_08119384");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GRemoteCtrl_SendMsg(struct GRemoteCtrl *grc, int id, const void *data, int len) __asm__("FUN_08107198");
int GRemoteCtrl_Process(struct GRemoteCtrl *grc) __asm__("FUN_081079b4");

extern const char msg_retry[] __asm__("s_082f43a4");
extern const char msg_error[] __asm__("s_082f43c8");

int GRemoteCtrl_Process(struct GRemoteCtrl *grc)
{
    int ret = 0;
    int two;

    if (grc == 0 || !grc->init) {
        ret = -100;
    } else if (grc->opened) {
        if (grc->swdl) {
            RcssSwDl_Poll(grc);
            RcssSwDl_Step(grc);
        } else {
            struct GRemoteCtrl *g = grc;
            int t;
            g->f92ec += g->open.f8(g->open.arg, g->rx + g->f92ec, 0x3ff - g->f92ec);
            if (g->f92ec != 0) {
                g->cfg.f28 = -1;
                if (g->f92ec == 1 && g->rx[g->f92ec - 1] != 0) {
                    GRemoteCtrl_AbortCmd(g);
                    g->f92ec = 0;
                } else {
                    char c = g->rx[g->f92ec - 1];
                    if (c != 13 && c != 10 && c != 26) {
                        if (g->f92ec > 0x3fe)
                            g->f92ec = 0;
                    } else {
                        while ((g->rx[g->f92ec - 1] == 13 || g->rx[g->f92ec - 1] == 10 || g->rx[g->f92ec - 1] == 26) && g->f92ec != 0)
                            g->f92ec--;
                        g->rx[g->f92ec] = 0;
                        AT_Process(&g->link, g->rx, g->f92ec);
                        g->f92ec = 0;
                    }
                }
            }
            if (grc->cfg.f2c == 1)
                AT_CheckTimers(grc);
            t = grc->cfg.f28;
            if (t > 0 && (grc->cfg.f28 = t - 1) == 0) {
                if (grc->cfg.f24 == 0) {
                    grc->cfg.f24 = t;
                    GRemoteCtrl_ATSend(grc, msg_retry, StarRec_PAL_strlen(msg_retry));
                    grc->cfg.f28 = 600;
                } else {
                    two = 2;
                    CDispatcher_SendError2Router(grc->owner->owner, msg_error);
                    grc->cfg.f24++;
                    GRemoteCtrl_SendMsg(grc, 85, &two, 0);
                    grc->cfg.f28 = -1;
                }
            }
        }
    }
    return ret;
}
