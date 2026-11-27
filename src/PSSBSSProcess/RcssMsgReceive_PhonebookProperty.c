/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssEnum;

struct RcssMsgIn {
    int type;
};

int RcssEnum_ToValue(const struct RcssEnum *t, const char *name) __asm__("FUN_08107b68");
struct GRemoteCtrl_Elem *GRemoteCtrl_Elem(struct GRemoteCtrl *grc, unsigned int i) __asm__("FUN_081075b0");
int RcssMsgReceive_PhonebookProperty(struct RcssSrv *s, struct RcssMsgIn *msg) __asm__("FUN_0810b800");

extern const struct RcssEnum Rcss_pbTypeEnum[] __asm__("d_08304050");
extern const char id_ppBook[] __asm__("s_082fa83c");
extern const char id_ppIdent[] __asm__("s_082fa8b4");
extern const char id_ppEditable[] __asm__("s_082fa910");
extern const char id_ppUsed[] __asm__("s_082f7be0");
extern const char id_ppTotal[] __asm__("s_082f7c34");
extern const char id_ppNLength[] __asm__("s_082fa9fc");
extern const char id_ppTLength[] __asm__("s_082faa04");
extern const char msg_ppInvalid[] __asm__("s_082fa804");
extern const char msg_ppBook[] __asm__("s_082fa848");
extern const char msg_ppIdent[] __asm__("s_082fa8c0");
extern const char msg_ppEditable[] __asm__("s_082fa91c");
extern const char msg_ppUsed[] __asm__("s_082fa968");
extern const char msg_ppTotal[] __asm__("s_082fa9b0");
extern const char msg_ppState[] __asm__("s_082faa0c");
extern const char msg_ppResponse[] __asm__("s_082faa6c");

int RcssMsgReceive_PhonebookProperty(struct RcssSrv *s, struct RcssMsgIn *msg)
{
    const char *book = 0;
    int *ident = 0;
    int *editable = 0;
    int *used = 0;
    int *total = 0;
    int *nlength = 0;
    int *tlength = 0;
    int ok = 1;
    int type;
    struct GRemoteCtrl_Elem *e;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_ppInvalid);
        ok = 0;
    } else {
        type = s->grc->cfg.f5c;
        if (GCFStruct_GetIdentifier(msg, id_ppBook, &book) != 0)
            CDispatcher_SendInfo2Router(s->owner, msg_ppBook);
        else
            type = RcssEnum_ToValue(Rcss_pbTypeEnum, book);
        if (GCFStruct_GetInteger(msg, id_ppIdent, &ident) != 0) {
            if (s != 0)
                CDispatcher_SendInfo2Router(s->owner, msg_ppIdent);
        }
        if (GCFStruct_GetInteger(msg, id_ppEditable, &editable) != 0) {
            if (s != 0)
                CDispatcher_SendInfo2Router(s->owner, msg_ppEditable);
        }
        if (GCFStruct_GetInteger(msg, id_ppUsed, &used) != 0) {
            if (s != 0)
                CDispatcher_SendInfo2Router(s->owner, msg_ppUsed);
        }
        if (GCFStruct_GetInteger(msg, id_ppTotal, &total) != 0) {
            if (s != 0)
                CDispatcher_SendInfo2Router(s->owner, msg_ppTotal);
        }
        GCFStruct_GetInteger(msg, id_ppNLength, &nlength);
        GCFStruct_GetInteger(msg, id_ppTLength, &tlength);
        if (ok == 0)
            return 0;
        e = GRemoteCtrl_Elem(s->grc, type);
        if (ident != 0)
            e->ident = *ident;
        if (editable != 0)
            e->editable = *editable;
        if (used != 0)
            e->used = *used;
        if (total != 0)
            e->total = *total;
        if (nlength != 0)
            e->nlength = *nlength;
        if (tlength != 0)
            e->tlength = *tlength;
        if (msg->type == 4) {
            if (GRemote_onSendResp(s->grc, 124, e, 0) == 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_ppState);
                ok = 0;
            }
        } else if (GRemote_onSendResp(s->grc, 123, e, 0) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_ppResponse);
            ok = 0;
        }
    }
    if (ok != 0)
        return 3;
    return 0;
}
