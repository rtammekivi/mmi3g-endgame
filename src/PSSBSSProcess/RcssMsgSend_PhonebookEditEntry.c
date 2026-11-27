/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssEnum;

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
int RemoteCtrl_SendGcfStruct(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
const char *RcssEnum_ToName(const struct RcssEnum *t, int value) __asm__("FUN_08107bb0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
struct GRemoteCtrl_Elem *GRemoteCtrl_Elem(struct GRemoteCtrl *grc, unsigned int i) __asm__("FUN_081075b0");
int RcssMsgSend_PhonebookEditEntry(struct RcssSrv *s, struct GRemoteCtrl_Elem *e) __asm__("FUN_08111558");

extern const struct RcssEnum Rcss_pbTypeEnum[] __asm__("d_08304050");
extern const struct RcssEnum Rcss_pbCategoryEnum[] __asm__("d_08303fc8");
extern const char msg_noBthsServer[] __asm__("s_082fe390");
extern const char cmd_editPhonebookEntry[] __asm__("s_082f4754");
extern const char id_phonebook[] __asm__("s_082fa83c");
extern const char id_identifier[] __asm__("s_082fa8b4");
extern const char id_index[] __asm__("s_082fadb0");
extern const char id_numberType[] __asm__("s_082fadfc");
extern const char id_number[] __asm__("s_082fae50");
extern const char id_name[] __asm__("s_082f7434");
extern const char id_category[] __asm__("s_082fae9c");
extern const char id_entryId[] __asm__("s_082faef4");
extern const char id_numberTypeNew[] __asm__("s_083007b4");
extern const char id_numberNew[] __asm__("s_083007c4");
extern const char id_nameNew[] __asm__("s_08300814");
extern const char id_categoryNew[] __asm__("s_083008a0");
extern const char id_entryIdNew[] __asm__("s_083008f8");
extern const char msg_pbEditNoGcf[] __asm__("s_083004fc");
extern const char msg_pbEditType[] __asm__("s_08300530");
extern const char msg_pbEditAppendType[] __asm__("s_08300568");
extern const char msg_pbEditAppendIdent[] __asm__("s_083005a8");
extern const char msg_pbEditAppendIdx[] __asm__("s_083005f0");
extern const char msg_pbEditAppendNumType[] __asm__("s_08300630");
extern const char msg_pbEditAppendNumber[] __asm__("s_08300674");
extern const char msg_pbEditAppendName[] __asm__("s_083006b4");
extern const char msg_pbEditCategory[] __asm__("s_083006f4");
extern const char msg_pbEditAppendCategory[] __asm__("s_0830072c");
extern const char msg_pbEditAppendEntryId[] __asm__("s_08300770");
extern const char msg_pbEditAppendNumberNew[] __asm__("s_083007d0");
extern const char msg_pbEditAppendNameNew[] __asm__("s_08300820");
extern const char msg_pbEditCategoryNew[] __asm__("s_08300864");
extern const char msg_pbEditAppendCategoryNew[] __asm__("s_083008b0");
extern const char msg_pbEditAppendEntryIdNew[] __asm__("s_08300908");
extern const char msg_pbEditSend[] __asm__("s_08300950");

int RcssMsgSend_PhonebookEditEntry(struct RcssSrv *s, struct GRemoteCtrl_Elem *e)
{
    char dst[52];
    void *gcf;
    const char *name;
    struct GRemoteCtrl_Pb *pb;
    int ok = 1;

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_noBthsServer);
        return 0;
    }
    StarRec_PAL_strcpy(dst, s->server);
    StarRec_PAL_strcat(dst, cmd_editPhonebookEntry);
    gcf = GcfClient_GetGcfStruct(s, dst);
    if (gcf == 0) {
        CDispatcher_SendError2Router(s->owner, msg_pbEditNoGcf);
        ok = 0;
    } else {
        if (e == 0)
            e = GRemoteCtrl_Elem(s->grc, s->grc->cfg.f5c);
        pb = &e->pb;
        name = RcssEnum_ToName(Rcss_pbTypeEnum, e->id);
        if (name == 0) {
            CDispatcher_SendError2Router(s->owner, msg_pbEditType);
            ok = 0;
        } else if (GCFStruct_AppendIdentFV(gcf, id_phonebook, name) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_pbEditAppendType);
            ok = 0;
        } else if (GCFStruct_AppendIntFV(gcf, id_identifier, e->ident) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_pbEditAppendIdent);
            ok = 0;
        } else if (GCFStruct_AppendIntFV(gcf, id_index, pb->entry[0].index) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_pbEditAppendIdx);
            ok = 0;
        } else if (GCFStruct_AppendIntFV(gcf, id_numberType, pb->entry[0].numType) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_pbEditAppendNumType);
            ok = 0;
        } else if (GCFStruct_AppendStringFV(gcf, id_number, pb->entry[0].number) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_pbEditAppendNumber);
            ok = 0;
        } else if (GCFStruct_AppendStringFV(gcf, id_name, pb->entry[0].name) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_pbEditAppendName);
            ok = 0;
        } else if ((name = RcssEnum_ToName(Rcss_pbCategoryEnum, pb->entry[0].category)) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_pbEditCategory);
            ok = 0;
        } else if (GCFStruct_AppendIdentFV(gcf, id_category, name) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_pbEditAppendCategory);
            ok = 0;
        }
        if (ok != 0) {
            if (GCFStruct_AppendIntFV(gcf, id_entryId, pb->entry[0].entryId) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_pbEditAppendEntryId);
                ok = 0;
            } else if (GCFStruct_AppendIntFV(gcf, id_numberTypeNew, pb->entry[1].numType) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_pbEditAppendNumType);
                ok = 0;
            } else if (GCFStruct_AppendStringFV(gcf, id_numberNew, pb->entry[1].number) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_pbEditAppendNumberNew);
                ok = 0;
            } else if (GCFStruct_AppendStringFV(gcf, id_nameNew, pb->entry[1].name) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_pbEditAppendNameNew);
                ok = 0;
            } else if ((name = RcssEnum_ToName(Rcss_pbCategoryEnum, pb->entry[1].category)) == 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_pbEditCategoryNew);
                ok = 0;
            } else if (GCFStruct_AppendIdentFV(gcf, id_categoryNew, name) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_pbEditAppendCategoryNew);
                ok = 0;
            }
        }
        if (ok != 0) {
            if (GCFStruct_AppendIntFV(gcf, id_entryIdNew, pb->entry[1].motherId) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_pbEditAppendEntryIdNew);
                ok = 0;
            }
        }
        if (ok != 0) {
            if (RemoteCtrl_SendGcfStruct(s, gcf) == 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_pbEditSend);
                ok = 0;
            }
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
