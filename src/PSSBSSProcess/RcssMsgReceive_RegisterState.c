/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssEnum;

int RcssEnum_ToValue(const struct RcssEnum *t, const char *name) __asm__("FUN_08107b68");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int RcssMsgReceive_RegisterState(struct RcssSrv *s, void *msg) __asm__("FUN_081085e4");

extern const struct RcssEnum Rcss_registerStateEnum[] __asm__("d_083042f0");
extern const char id_registerState[] __asm__("s_082f63e8");
extern const char msg_registerInvalid[] __asm__("s_082f63b8");
extern const char msg_registerState[] __asm__("s_082f63f8");
extern const char msg_registerResp[] __asm__("s_082f644c");
extern const char msg_registerNetwork[] __asm__("s_082f64a4");

int RcssMsgReceive_RegisterState(struct RcssSrv *s, void *msg)
{
    const char *state = 0;
    int ok = 1;
    int old;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_registerInvalid);
        ok = 0;
    } else {
        if (GCFStruct_GetIdentifier(msg, id_registerState, &state) != 0) {
            ok = 0;
            CDispatcher_SendError2Router(s->owner, msg_registerState);
        }
        if (ok != 0) {
            old = s->grc->data.f304;
            s->grc->data.f304 = RcssEnum_ToValue(Rcss_registerStateEnum, state);
            if (s->grc->data.f304 != old) {
                if (s->grc->data.f304 == 2 || s->grc->data.f304 == 0)
                    StarRec_PAL_memset(&s->grc->data.oper, 0, sizeof(s->grc->data.oper));
                if (GRemote_onSendResp(s->grc, 102, 0, 0) == 0) {
                    CDispatcher_SendError2Router(s->owner, msg_registerResp);
                    ok = 0;
                } else if (s->grc->data.f304 != 2 && s->grc->data.f304 != 0 && s->grc->data.oper.name[0] != 0
                           && GRemote_onSendResp(s->grc, 108, 0, 0) == 0) {
                    CDispatcher_SendError2Router(s->owner, msg_registerNetwork);
                    ok = 0;
                }
            }
        }
    }
    if (ok != 0)
        return 3;
    return 0;
}
