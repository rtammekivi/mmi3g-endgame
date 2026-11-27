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
int RcssMsgSend_PhonebookReadEntry(struct RcssSrv *s, struct GRemoteCtrl_Elem *e) __asm__("FUN_08111400");

extern const struct RcssEnum Rcss_pbTypeEnum[] __asm__("d_08304050");
extern const char msg_noBthsServer[] __asm__("s_082fe390");
extern const char cmd_readPhonebookEntry[] __asm__("s_082f4720");
extern const char id_phonebook[] __asm__("s_082fa83c");
extern const char id_firstIndex[] __asm__("s_08300410");
extern const char id_lastIndex[] __asm__("s_0830046c");
extern const char msg_pbReadEntryNoGcf[] __asm__("s_0830035c");
extern const char msg_pbReadEntryType[] __asm__("s_08300390");
extern const char msg_pbReadEntryAppendType[] __asm__("s_083003c4");
extern const char msg_pbReadEntryAppendFirst[] __asm__("s_0830041c");
extern const char msg_pbReadEntryAppendLast[] __asm__("s_08300478");
extern const char msg_pbReadEntrySend[] __asm__("s_083004c4");

int RcssMsgSend_PhonebookReadEntry(struct RcssSrv *s, struct GRemoteCtrl_Elem *e)
{
    char dst[52];
    void *gcf;
    const char *name;
    int ok = 1;

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_noBthsServer);
        return 0;
    }
    StarRec_PAL_strcpy(dst, s->server);
    StarRec_PAL_strcat(dst, cmd_readPhonebookEntry);
    gcf = GcfClient_GetGcfStruct(s, dst);
    if (gcf == 0) {
        CDispatcher_SendError2Router(s->owner, msg_pbReadEntryNoGcf);
        ok = 0;
    } else {
        if (e == 0)
            e = GRemoteCtrl_Elem(s->grc, s->grc->cfg.f5c);
        name = RcssEnum_ToName(Rcss_pbTypeEnum, e->id);
        if (name == 0) {
            CDispatcher_SendError2Router(s->owner, msg_pbReadEntryType);
            ok = 0;
        } else if (GCFStruct_AppendIdentFV(gcf, id_phonebook, name) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_pbReadEntryAppendType);
            ok = 0;
        } else if (GCFStruct_AppendIntFV(gcf, id_firstIndex, e->pb.entry[0].entryId) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_pbReadEntryAppendFirst);
            ok = 0;
        } else if (GCFStruct_AppendIntFV(gcf, id_lastIndex, e->pb.entry[0].motherId) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_pbReadEntryAppendLast);
            ok = 0;
        } else if (RemoteCtrl_SendGcfStruct(s, gcf) == 0) {
            CDispatcher_SendError2Router(s->owner, msg_pbReadEntrySend);
            ok = 0;
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
