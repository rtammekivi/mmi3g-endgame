/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssEnum;

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
int RemoteCtrl_SendGcfStruct(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
const char *RcssEnum_ToName(const struct RcssEnum *t, int value) __asm__("FUN_08107bb0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
struct GRemoteCtrl_Elem *GRemoteCtrl_Elem(struct GRemoteCtrl *grc, unsigned int i) __asm__("FUN_081075b0");
int RcssMsgSend_PhonebookGetProperty(struct RcssSrv *s, struct GRemoteCtrl_Elem *e) __asm__("FUN_081112e8");

extern const struct RcssEnum Rcss_pbTypeEnum[] __asm__("d_08304050");
extern const char msg_noBthsServer[] __asm__("s_082fe390");
extern const char cmd_readPhonebookProperty[] __asm__("s_082f46bc");
extern const char id_phonebook[] __asm__("s_082fa83c");
extern const char msg_pbGetPropertyNoGcf[] __asm__("s_08300274");
extern const char msg_pbGetPropertyType[] __asm__("s_083002a8");
extern const char msg_pbGetPropertyAppendType[] __asm__("s_083002e0");
extern const char msg_pbGetPropertySend[] __asm__("s_08300320");

int RcssMsgSend_PhonebookGetProperty(struct RcssSrv *s, struct GRemoteCtrl_Elem *e)
{
    char dst[52];
    void *gcf;
    const char *name;
    struct GRemoteCtrl_Elem *p;
    int ok = 1;

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_noBthsServer);
        return 0;
    }
    StarRec_PAL_strcpy(dst, s->server);
    StarRec_PAL_strcat(dst, cmd_readPhonebookProperty);
    gcf = GcfClient_GetGcfStruct(s, dst);
    if (gcf == 0) {
        CDispatcher_SendError2Router(s->owner, msg_pbGetPropertyNoGcf);
        ok = 0;
    } else {
        p = e;
        if (p == 0)
            p = GRemoteCtrl_Elem(s->grc, s->grc->cfg.f5c);
        name = RcssEnum_ToName(Rcss_pbTypeEnum, p->id);
        if (name == 0) {
            CDispatcher_SendError2Router(s->owner, msg_pbGetPropertyType);
            ok = 0;
        } else if (GCFStruct_AppendIdentFV(gcf, id_phonebook, name) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_pbGetPropertyAppendType);
            ok = 0;
        } else if (RemoteCtrl_SendGcfStruct(s, gcf) == 0) {
            CDispatcher_SendError2Router(s->owner, msg_pbGetPropertySend);
            ok = 0;
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
