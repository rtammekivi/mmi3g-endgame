/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssEnum;

struct RcssMsgIn {
    int type;
};

int RcssEnum_ToValue(const struct RcssEnum *t, const char *name) __asm__("FUN_08107b68");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
struct GRemoteCtrl_Elem *GRemoteCtrl_Elem(struct GRemoteCtrl *grc, unsigned int i) __asm__("FUN_081075b0");
int GetPhonebookEntryFromGCF(struct GRemoteCtrl_Elem **out, struct RcssSrv *s, struct RcssMsgIn *msg, int mode)
    __asm__("FUN_0810bb38");

extern const struct RcssEnum Rcss_pbTypeEnum[] __asm__("d_08304050");
extern const char id_peBook[] __asm__("s_082fa83c");
extern const char id_peIdent[] __asm__("s_082fa8b4");
extern const char id_peIndex[] __asm__("s_082fadb0");
extern const char id_peNumType[] __asm__("s_082fadfc");
extern const char id_peNumber[] __asm__("s_082fae50");
extern const char id_peName[] __asm__("s_082f7434");
extern const char id_peCategory[] __asm__("s_082fae9c");
extern const char id_peEntryId[] __asm__("s_082faef4");
extern const char id_peMotherId[] __asm__("s_082faf48");
extern const char msg_peInvalid[] __asm__("s_082fac58");
extern const char msg_peBook[] __asm__("s_082fac88");
extern const char msg_peContext[] __asm__("s_082facec");
extern const char msg_peIdent[] __asm__("s_082fad24");
extern const char msg_peNoEntry[] __asm__("s_082fad70");
extern const char msg_peIndex[] __asm__("s_082fadb8");
extern const char msg_peNumType[] __asm__("s_082fae08");
extern const char msg_peNumber[] __asm__("s_082fae58");
extern const char msg_peCategory[] __asm__("s_082faea8");
extern const char msg_peEntryId[] __asm__("s_082faf00");
extern const char msg_peMotherId[] __asm__("s_082faf54");

int GetPhonebookEntryFromGCF(struct GRemoteCtrl_Elem **out, struct RcssSrv *s, struct RcssMsgIn *msg, int mode)
{
    int type = 0;
    const char *book = 0;
    int *ident = 0;
    int *index = 0;
    int *numType = 0;
    const char *number = 0;
    const char *name = 0;
    const char *category = 0;
    int *entryId = 0;
    int *motherId = 0;
    int ok = 1;
    struct GRemoteCtrl_Elem *e;
    struct GRemoteCtrl_Pb *pd;

    *out = 0;
    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_peInvalid);
        ok = 0;
    } else {
        type = s->grc->cfg.f5c;
        if (GCFStruct_GetIdentifier(msg, id_peBook, &book) != 0)
            CDispatcher_SendInfo2Router(s->owner, msg_peBook);
        else
            type = RcssEnum_ToValue(Rcss_pbTypeEnum, book);
        e = GRemoteCtrl_Elem(s->grc, type);
        if (e == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_peContext);
            ok = 0;
        } else if (GCFStruct_GetInteger(msg, id_peIdent, &ident) != 0) {
            if (msg->type == 4)
                *out = e;
            if (s != 0) {
                CDispatcher_SendInfo2Router(s->owner, msg_peIdent);
                CDispatcher_SendInfo2Router(s->owner, msg_peNoEntry);
            }
            return 3;
        } else {
            e->pb.prevIdent = e->ident;
            e->ident = *ident;
            *out = e;
            pd = &e->pb;
            e->mode = mode;
            if (mode != 3) {
                if (GCFStruct_GetInteger(msg, id_peIndex, &index) != 0) {
                    if (s != 0)
                        CDispatcher_SendError2Router(s->owner, msg_peIndex);
                    ok = 0;
                }
                if (GCFStruct_GetInteger(msg, id_peNumType, &numType) != 0) {
                    if (s != 0)
                        CDispatcher_SendError2Router(s->owner, msg_peNumType);
                    ok = 0;
                }
                if (GCFStruct_GetString(msg, id_peNumber, &number) != 0) {
                    if (s != 0)
                        CDispatcher_SendError2Router(s->owner, msg_peNumber);
                    ok = 0;
                }
                if (GCFStruct_GetString(msg, id_peName, &name) != 0) {
                    if (s != 0)
                        CDispatcher_SendError2Router(s->owner, msg_peNumber);
                    ok = 0;
                }
                if (GCFStruct_GetIdentifier(msg, id_peCategory, &category) != 0) {
                    if (s != 0)
                        CDispatcher_SendError2Router(s->owner, msg_peCategory);
                    ok = 0;
                }
                if (GCFStruct_GetInteger(msg, id_peEntryId, &entryId) != 0) {
                    if (s != 0)
                        CDispatcher_SendInfo2Router(s->owner, msg_peEntryId);
                }
                if (GCFStruct_GetInteger(msg, id_peMotherId, &motherId) != 0) {
                    if (s != 0)
                        CDispatcher_SendInfo2Router(s->owner, msg_peMotherId);
                }
                if (e->mode != 0) {
                    if (index != 0)
                        pd->entry[0].index = *index;
                    if (numType != 0)
                        pd->entry[0].numType = *numType;
                    if (number != 0)
                        StarRec_PAL_strcpy(pd->entry[0].number, number);
                    if (name != 0)
                        StarRec_PAL_strcpy(pd->entry[0].name, name);
                    if (category != 0)
                        pd->entry[0].category = (unsigned char)*category;
                    if (entryId != 0)
                        pd->entry[0].entryId = *entryId;
                    if (motherId != 0)
                        pd->entry[0].motherId = *motherId;
                } else {
                    struct GRemoteCtrl_Pb *q = &e->pb;

                    if (index != 0)
                        q->entry[1].index = *index;
                    if (numType != 0)
                        q->entry[1].numType = *numType;
                    if (number != 0)
                        StarRec_PAL_strcpy(q->entry[1].number, number);
                    if (name != 0)
                        StarRec_PAL_strcpy(q->entry[1].name, name);
                    if (category != 0)
                        q->entry[1].category = (unsigned char)*category;
                    if (entryId != 0)
                        q->entry[1].motherId = *entryId;
                    if (motherId != 0)
                        q->entry[1].entryId = *motherId;
                }
            }
        }
    }
    if (ok != 0)
        return 3;
    return 0;
}
