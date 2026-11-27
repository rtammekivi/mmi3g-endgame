/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssEnum;

int RcssEnum_ToValue(const struct RcssEnum *t, const char *name) __asm__("FUN_08107b68");
struct GRemoteCtrl_Elem *GRemoteCtrl_Elem(struct GRemoteCtrl *grc, unsigned int i) __asm__("FUN_081075b0");
int RcssMsgReceive_PhonebookIdent(struct RcssSrv *s, void *msg) __asm__("FUN_0810ba00");

extern const struct RcssEnum Rcss_pbTypeEnum[] __asm__("d_08304050");
extern const char id_piBook[] __asm__("s_082fa83c");
extern const char id_piIdent[] __asm__("s_082fa8b4");
extern const char id_piEditable[] __asm__("s_082fa910");
extern const char msg_piInvalid[] __asm__("s_082faad0");
extern const char msg_piBook[] __asm__("s_082fab04");
extern const char msg_piIdent[] __asm__("s_082fab6c");
extern const char msg_piEditable[] __asm__("s_082fabb8");
extern const char msg_piResp[] __asm__("s_082fac04");

int RcssMsgReceive_PhonebookIdent(struct RcssSrv *s, void *msg)
{
    const char *book = 0;
    int *ident = 0;
    int *editable = 0;
    int ok = 1;
    int type;
    struct GRemoteCtrl_Elem *e;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_piInvalid);
        ok = 0;
    } else {
        type = s->grc->cfg.f5c;
        if (GCFStruct_GetIdentifier(msg, id_piBook, &book) != 0)
            CDispatcher_SendInfo2Router(s->owner, msg_piBook);
        else
            type = RcssEnum_ToValue(Rcss_pbTypeEnum, book);
        if (GCFStruct_GetInteger(msg, id_piIdent, &ident) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_piIdent);
            ok = 0;
        } else if (GCFStruct_GetInteger(msg, id_piEditable, &editable) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_piEditable);
            ok = 0;
        }
        if (ok == 0)
            return 0;
        e = GRemoteCtrl_Elem(s->grc, type);
        e->ident = *ident;
        e->editable = *editable;
        if (GRemote_onSendResp(s->grc, 125, e, 0) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_piResp);
            ok = 0;
        }
    }
    if (ok != 0)
        return 3;
    return 0;
}
