/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-cse-skip-blocks */
#include "rcssmsg.h"

struct RcssEnum;

int RcssEnum_ToValue(const struct RcssEnum *t, const char *name) __asm__("FUN_08107b68");
int RcssMsgReceive_LockState(struct RcssSrv *s, void *msg) __asm__("FUN_081089f0");

extern const struct RcssEnum Rcss_lockStateEnum[] __asm__("d_083043b8");
extern const char msg_lockInvalid[] __asm__("s_082f687c");
extern const char id_lockState[] __asm__("s_082f68a8");
extern const char msg_lockState[] __asm__("s_082f68b4");
extern const char msg_lockResp[] __asm__("s_082f68fc");
extern const char msg_lockRegister[] __asm__("s_082f694c");
extern const char msg_lockNetwork[] __asm__("s_082f69a0");
extern const char msg_lockSim[] __asm__("s_082f69fc");

int RcssMsgReceive_LockState(struct RcssSrv *s, void *msg)
{
    const char *state = 0;
    int ok = 1;
    int old;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_lockInvalid);
        ok = 0;
    } else {
        if (GCFStruct_GetIdentifier(msg, id_lockState, &state) != 0) {
            ok = 0;
            CDispatcher_SendError2Router(s->owner, msg_lockState);
        }
        if (ok == 0)
            return 0;
        old = s->grc->data.f310;
        s->grc->data.f310 = RcssEnum_ToValue(Rcss_lockStateEnum, state);
        if (GRemote_onSendResp(s->grc, 100, 0, 0) == 0) {
            CDispatcher_SendError2Router(s->owner, msg_lockResp);
            ok = 0;
        }
        if (old != s->grc->data.f310) {
            if (s->grc->data.f310 == 1 || s->grc->data.f310 == 11)
                s->grc->data.f304 = 4;
            else if (s->grc->data.f310 == 2) {
                if (s->grc->data.f304 != 4) {
                    if (GRemote_onSendResp(s->grc, 102, 0, 0) == 0) {
                        if (s != 0)
                            CDispatcher_SendError2Router(s->owner, msg_lockRegister);
                        ok = 0;
                    } else if (s->grc->data.oper.name[0] != 0 && GRemote_onSendResp(s->grc, 108, 0, 0) == 0) {
                        if (s != 0)
                            CDispatcher_SendError2Router(s->owner, msg_lockNetwork);
                        ok = 0;
                    }
                }
                if (GRemote_onSendResp(s->grc, 101, 0, 0) == 0) {
                    if (s != 0)
                        CDispatcher_SendError2Router(s->owner, msg_lockSim);
                    ok = 0;
                }
            }
        }
    }
    if (ok != 0)
        return 3;
    return 0;
}
