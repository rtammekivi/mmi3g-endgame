/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssEnum;

int RcssEnum_ToValue(const struct RcssEnum *t, const char *name) __asm__("FUN_08107b68");
int RcssMsgReceive_SmsBufferState(struct RcssSrv *s, void *msg) __asm__("FUN_08109830");

extern const struct RcssEnum Rcss_smsBufferEnum[] __asm__("d_08303e40");
extern const char id_sbBuffer[] __asm__("s_082f7d14");
extern const char msg_sbInvalid[] __asm__("s_082f7ce4");
extern const char msg_sbBuffer[] __asm__("s_082f7d1c");
extern const char msg_sbResp[] __asm__("s_082f7d88");

int RcssMsgReceive_SmsBufferState(struct RcssSrv *s, void *msg)
{
    int ok = 1;
    const char *id = 0;
    int buffer = 1;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_sbInvalid);
        ok = 0;
    } else {
        if (GCFStruct_GetIdentifier(msg, id_sbBuffer, &id) != 0)
            CDispatcher_SendInfo2Router(s->owner, msg_sbBuffer);
        else
            buffer = RcssEnum_ToValue(Rcss_smsBufferEnum, id);
        if (ok == 0)
            return 0;
        if (s->grc->data.f8e98 != buffer) {
            s->grc->data.f8e98 = buffer;
            if (GRemote_onSendResp(s->grc, 0xa4, &buffer, buffer) == 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_sbResp);
                ok = 0;
            }
        }
    }
    if (ok != 0)
        return 3;
    return 0;
}
