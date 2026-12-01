/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssEnum;

struct RcssCallBarringReq {
    unsigned char type;
    unsigned char mode;
    unsigned char cls;
    char passwd[16];
};

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
const char *RcssEnum_ToName(const struct RcssEnum *t, int value) __asm__("FUN_08107bb0");
int RcssMsgSend_CallBarring(struct RcssSrv *s, struct RcssCallBarringReq *req) __asm__("FUN_08110318");

extern const struct RcssEnum Rcss_cbTypeEnum[] __asm__("d_08304148");
extern const struct RcssEnum Rcss_cbModeEnum[] __asm__("d_08304128");
extern const char msg_noBthsServer[] __asm__("s_082fe390");
extern const char sfx_callBarring[] __asm__("s_082f45e4");
extern const char msg_cbGcf[] __asm__("s_082ff7f4");
extern const char id_type[] __asm__("s_082fc294");
extern const char id_mode[] __asm__("s_082f74f8");
extern const char id_passwd[] __asm__("s_082f4ba4");
extern const char msg_cbAppend[] __asm__("s_082ff820");
extern const char id_class[] __asm__("s_082ff850");
extern const char msg_cbSend[] __asm__("s_082ff858");

int RcssMsgSend_CallBarring(struct RcssSrv *s, struct RcssCallBarringReq *req)
{
    void *gcf;
    int ok = 1;
    char name[52];

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_noBthsServer);
        return 0;
    }
    StarRec_PAL_strcpy(name, s->server);
    __asm__ volatile ("" : : "r" (ok));
    StarRec_PAL_strcat(name, sfx_callBarring);
    gcf = GcfClient_GetGcfStruct(s, name);
    if (gcf == 0) {
        ok = 0;
        CDispatcher_SendError2Router(s->owner, msg_cbGcf);
    } else {
        if (GCFStruct_AppendIdentFV(gcf, id_type, RcssEnum_ToName(Rcss_cbTypeEnum, req->type)) != 0
            || GCFStruct_AppendIdentFV(gcf, id_mode, RcssEnum_ToName(Rcss_cbModeEnum, req->mode)) != 0
            || (req->passwd[0] != 0 && GCFStruct_AppendStringFV(gcf, id_passwd, req->passwd) != 0)) {
            ok = 0;
            CDispatcher_SendError2Router(s->owner, msg_cbAppend);
        }
        if (ok != 0) {
            if (req->cls != 0) {
                if (GCFStruct_AppendIntFV(gcf, id_class, req->cls) != 0) {
                    if (s != 0)
                        CDispatcher_SendError2Router(s->owner, msg_cbAppend);
                    ok = 0;
                }
            }
            if (ok != 0) {
                if (RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
                    __asm__ volatile ("" : : "r" (req));
                    if (s != 0)
                        CDispatcher_SendError2Router(s->owner, msg_cbSend);
                    ok = 0;
                }
            }
            if (ok == 0)
                GCFStruct_FreeGCFStruct(gcf);
        } else
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
