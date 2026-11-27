/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssEnum;

int RcssEnum_ToValue(const struct RcssEnum *t, const char *name) __asm__("FUN_08107b68");
int RcssMsgReceive_SourceSelection(struct RcssSrv *s, void *msg) __asm__("FUN_0810e19c");

extern const struct RcssEnum Rcss_sourceSelectionEnum[] __asm__("d_08303df0");
extern const char id_ssSelection[] __asm__("s_082fe08c");
extern const char msg_ssSelInvalid[] __asm__("s_082fe058");
extern const char msg_ssSelGet[] __asm__("s_082fe0a0");
extern const char msg_ssSelResp[] __asm__("s_082fe0f4");

int RcssMsgReceive_SourceSelection(struct RcssSrv *s, void *msg)
{
    const char *sel = 0;
    int ok = 1;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_ssSelInvalid);
        ok = 0;
    } else {
        if (GCFStruct_GetIdentifier(msg, id_ssSelection, &sel) != 0) {
            ok = 0;
            CDispatcher_SendError2Router(s->owner, msg_ssSelGet);
        }
        if (ok != 0) {
            s->grc->data.sourceSelection = RcssEnum_ToValue(Rcss_sourceSelectionEnum, sel);
            if (GRemote_onSendResp(s->grc, 197, 0, 0) == 0) {
                CDispatcher_SendError2Router(s->owner, msg_ssSelResp);
                ok = 0;
            }
        }
    }
    if (ok != 0)
        return 3;
    return 0;
}
