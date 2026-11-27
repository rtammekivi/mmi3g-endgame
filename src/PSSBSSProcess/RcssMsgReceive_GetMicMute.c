/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssMsgIn {
    int type;
};

int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void GRemoteCtrl_SetFd54(struct GRemoteCtrl *grc, int v) __asm__("FUN_081076cc");
int GRemoteCtrl_GetFd54(struct GRemoteCtrl *grc) __asm__("FUN_081076e6");
int RcssMsgReceive_GetMicMute(struct RcssSrv *s, struct RcssMsgIn *msg) __asm__("FUN_0810ad70");

extern const char id_mmMode[] __asm__("s_082f74f8");
extern const char id_mmOff[] __asm__("s_082f9998");
extern const char id_mmOn[] __asm__("s_082f99a8");
extern const char msg_mmInvalid[] __asm__("s_082f9920");
extern const char msg_mmGet[] __asm__("s_082f9950");
extern const char msg_mmState[] __asm__("s_082f99b4");
extern const char msg_mmResp[] __asm__("s_082f99e8");

int RcssMsgReceive_GetMicMute(struct RcssSrv *s, struct RcssMsgIn *msg)
{
    const char *mode = 0;
    int ok = 1;
    int mute = 0;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_mmInvalid);
        ok = 0;
    } else {
        if (GCFStruct_GetIdentifier(msg, id_mmMode, &mode) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_mmGet);
            ok = 0;
        } else if (StarRec_PAL_strcmp(id_mmOff, mode) == 0)
            ;
        else if (StarRec_PAL_strcmp(id_mmOn, mode) == 0)
            mute = 1;
        else {
            CDispatcher_SendError2Router(s->owner, msg_mmState);
            ok = 0;
        }
        if (ok == 0)
            return 0;
        if (GRemoteCtrl_GetFd54(s->grc) != mute) {
            GRemoteCtrl_SetFd54(s->grc, mute);
            if (GRemote_onSendResp(s->grc, 101, 0, 0) == 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_mmResp);
                ok = 0;
            }
        } else if (msg->type == 2) {
            if (GRemote_onSendResp(s->grc, 101, 0, 0) == 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_mmResp);
                ok = 0;
            }
        }
    }
    if (ok != 0)
        return 3;
    return 0;
}
