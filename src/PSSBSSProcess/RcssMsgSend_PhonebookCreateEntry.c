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
int RcssMsgSend_PhonebookCreateEntry(struct RcssSrv *s, struct GRemoteCtrl_Elem *e) __asm__("FUN_08111890");

extern const struct RcssEnum Rcss_pbTypeEnum[] __asm__("d_08304050");
extern const struct RcssEnum Rcss_pbCategoryEnum[] __asm__("d_08303fc8");
extern const char msg_noBthsServer[] __asm__("s_082fe390");
extern const char cmd_createPhonebookEntry[] __asm__("s_082f4788");
extern const char id_phonebook[] __asm__("s_082fa83c");
extern const char id_identifier[] __asm__("s_082fa8b4");
extern const char id_numberType[] __asm__("s_082fadfc");
extern const char id_number[] __asm__("s_082fae50");
extern const char id_name[] __asm__("s_082f7434");
extern const char id_category[] __asm__("s_082fae9c");
extern const char msg_pbCreateNoGcf[] __asm__("s_08300988");
extern const char msg_pbCreateType[] __asm__("s_083009bc");
extern const char msg_pbCreateAppendType[] __asm__("s_083009f4");
extern const char msg_pbCreateAppendIdent[] __asm__("s_08300a34");
extern const char msg_pbCreateAppendNumType[] __asm__("s_08300a7c");
extern const char msg_pbCreateAppendNumber[] __asm__("s_08300ac0");
extern const char msg_pbCreateAppendName[] __asm__("s_08300b04");
extern const char msg_pbCreateCategory[] __asm__("s_08300b44");
extern const char msg_pbCreateAppendCategory[] __asm__("s_08300b80");
extern const char msg_pbCreateSend[] __asm__("s_08300bc4");

int RcssMsgSend_PhonebookCreateEntry(struct RcssSrv *s, struct GRemoteCtrl_Elem *e)
{
    char dst[52];
    void *gcf;
    const char *name;
    struct GRemoteCtrl_Pb *pb;
    struct GRemoteCtrl_Elem *p;
    int ok = 1;

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_noBthsServer);
        return 0;
    }
    StarRec_PAL_strcpy(dst, s->server);
    StarRec_PAL_strcat(dst, cmd_createPhonebookEntry);
    gcf = GcfClient_GetGcfStruct(s, dst);
    if (gcf == 0) {
        CDispatcher_SendError2Router(s->owner, msg_pbCreateNoGcf);
        ok = 0;
    } else {
        p = e;
        if (p == 0)
            p = GRemoteCtrl_Elem(s->grc, s->grc->cfg.f5c);
        pb = &p->pb;
        name = RcssEnum_ToName(Rcss_pbTypeEnum, p->id);
        if (name == 0) {
            CDispatcher_SendError2Router(s->owner, msg_pbCreateType);
            ok = 0;
        } else if (GCFStruct_AppendIdentFV(gcf, id_phonebook, name) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_pbCreateAppendType);
            ok = 0;
        } else if (GCFStruct_AppendIntFV(gcf, id_identifier, p->ident) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_pbCreateAppendIdent);
            ok = 0;
        } else if (GCFStruct_AppendIntFV(gcf, id_numberType, pb->entry[0].numType) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_pbCreateAppendNumType);
            ok = 0;
        } else if (GCFStruct_AppendStringFV(gcf, id_number, pb->entry[0].number) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_pbCreateAppendNumber);
            ok = 0;
        } else if (GCFStruct_AppendStringFV(gcf, id_name, pb->entry[0].name) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_pbCreateAppendName);
            ok = 0;
        } else if ((name = RcssEnum_ToName(Rcss_pbCategoryEnum, pb->entry[0].category)) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_pbCreateCategory);
            ok = 0;
        } else if (GCFStruct_AppendIdentFV(gcf, id_category, name) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_pbCreateAppendCategory);
            ok = 0;
        }
        if (ok != 0) {
            if (RemoteCtrl_SendGcfStruct(s, gcf) == 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_pbCreateSend);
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
