/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int RemoteCtrl_DownloadAbort(void *pv) __asm__("FUN_080fddec");
int GRemoteCtrl_PostMsg(struct RcSrv *c, unsigned int id, const void *data, int len) __asm__("FUN_0810e414");
void AT_SendError(struct GRemoteCtrl *grc, unsigned int code) __asm__("FUN_081193e4");
void GRemoteCtrl_AbortCmd(struct GRemoteCtrl *grc) __asm__("FUN_08107394");

extern const char msg_cmdAborted[] __asm__("s_082f4304");

void GRemoteCtrl_AbortCmd(struct GRemoteCtrl *grc)
{
    char buf[100];
    struct RcSrv *s = grc->owner;
    int abort = 0;

    if (grc->opened) {
        { register int k __asm__ ("r8"); __asm__ ("" : "=r" (k)); __asm__ ("" : : "r" (k)); }
        if (RemoteCtrl_DownloadAbort(s) != 0)
            abort = 1;
        if (grc->cmd != 0) {
            StarRec_PAL_sprintf(buf, msg_cmdAborted, grc->cmd);
            abort = 1;
            CDispatcher_SendError2Router(s->owner, buf);
            grc->cmd = 0;
        }
        if (abort) {
            GRemoteCtrl_PostMsg(grc->owner, 91, 0, 0);
            AT_SendError(grc, 501);
        }
    }
}
