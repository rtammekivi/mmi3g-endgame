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
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
struct GRemoteCtrl_Elem *GRemoteCtrl_Elem(struct GRemoteCtrl *grc, unsigned int i) __asm__("FUN_081075b0");
int RcssMsgSend_PhonebookDeleteEntry(struct RcssSrv *s, struct GRemoteCtrl_Elem *e) __asm__("FUN_08111a88");

extern const struct RcssEnum Rcss_pbTypeEnum[] __asm__("d_08304050");
extern const char msg_noBthsServer[] __asm__("s_082fe390");
extern const char cmd_deletePhonebookEntry[] __asm__("s_082f47c0");
extern const char id_phonebook[] __asm__("s_082fa83c");
extern const char id_index[] __asm__("s_082fadb0");
extern const char id_identifier[] __asm__("s_082fa8b4");
extern const char msg_pbDeleteEntryNoGcf[] __asm__("s_08300c00");
extern const char msg_pbDeleteEntryType[] __asm__("s_08300c34");
extern const char msg_pbDeleteEntryAppendType[] __asm__("s_08300c6c");
extern const char msg_pbDeleteEntryAppendIdx[] __asm__("s_08300cb0");
extern const char msg_pbDeleteEntryAppendIdent[] __asm__("s_08300cf0");
extern const char msg_pbDeleteEntrySend[] __asm__("s_08300d38");

int RcssMsgSend_PhonebookDeleteEntry(struct RcssSrv *s, struct GRemoteCtrl_Elem *e)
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
    StarRec_PAL_strcat(dst, cmd_deletePhonebookEntry);
    gcf = GcfClient_GetGcfStruct(s, dst);
    if (gcf == 0) {
        CDispatcher_SendError2Router(s->owner, msg_pbDeleteEntryNoGcf);
        ok = 0;
    } else {
        if (e == 0)
            e = GRemoteCtrl_Elem(s->grc, s->grc->cfg.f5c);
        pb = &e->pb;
        name = RcssEnum_ToName(Rcss_pbTypeEnum, e->id);
        if (name == 0) {
            CDispatcher_SendError2Router(s->owner, msg_pbDeleteEntryType);
            ok = 0;
        } else if (GCFStruct_AppendIdentFV(gcf, id_phonebook, name) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_pbDeleteEntryAppendType);
            ok = 0;
        } else if (GCFStruct_AppendIntFV(gcf, id_index, pb->entry[0].index) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_pbDeleteEntryAppendIdx);
            ok = 0;
        } else if (GCFStruct_AppendIntFV(gcf, id_identifier, e->ident) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_pbDeleteEntryAppendIdent);
            ok = 0;
        } else if (RemoteCtrl_SendGcfStruct(s, gcf) == 0) {
            CDispatcher_SendError2Router(s->owner, msg_pbDeleteEntrySend);
            ok = 0;
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
