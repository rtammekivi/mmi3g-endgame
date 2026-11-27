/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

int GRemoteCtrl_CallActive(struct GRemoteCtrl *grc) __asm__("FUN_081078d0");
int GRemoteCtrl_CallIncoming(struct GRemoteCtrl *grc) __asm__("FUN_0810791c");
int GRemoteCtrl_CallWaiting(struct GRemoteCtrl *grc) __asm__("FUN_08107968");
int RcssMsgSend_MPYRelease(struct RcssSrv *s, void *msg) __asm__("FUN_0810ed00");
int RcssMsgSend_HangupCall(struct RcssSrv *s, const unsigned char *callId) __asm__("FUN_0810ee1c");
int RcssMsgSend_HangupActive(struct RcssSrv *s, void *msg) __asm__("FUN_0810ef60");

int RcssMsgSend_HangupActive(struct RcssSrv *s, void *msg)
{
    int callId;

    if (s == 0)
        return 0;
    callId = GRemoteCtrl_CallIncoming(s->grc);
    if (callId == 0) {
        callId = GRemoteCtrl_CallWaiting(s->grc);
        if (callId == 0)
            callId = GRemoteCtrl_CallActive(s->grc);
    }
    if (callId == -1)
        return RcssMsgSend_MPYRelease(s, msg);
    if (callId != 0)
        return RcssMsgSend_HangupCall(s, (const unsigned char *)&callId);
    return 0;
}
