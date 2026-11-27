/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

int GRemoteCtrl_CallIdle(struct GRemoteCtrl *grc) __asm__("FUN_08107886");
int RcssMsgSend_MPYRelease(struct RcssSrv *s, void *msg) __asm__("FUN_0810ed00");
int RcssMsgSend_HangupCall(struct RcssSrv *s, const unsigned char *callId) __asm__("FUN_0810ee1c");
int RcssMsgSend_HangupActive(struct RcssSrv *s, void *msg) __asm__("FUN_0810ef60");
int RcssMsgSend_Hangup(struct RcssSrv *s, void *msg) __asm__("FUN_0810edb8");

int RcssMsgSend_Hangup(struct RcssSrv *s, void *msg)
{
    int callId;

    if (s == 0)
        return 0;
    callId = GRemoteCtrl_CallIdle(s->grc);
    if (callId == -1)
        return RcssMsgSend_MPYRelease(s, msg);
    if (callId != 0)
        return RcssMsgSend_HangupCall(s, (const unsigned char *)&callId);
    return RcssMsgSend_HangupActive(s, msg);
}
