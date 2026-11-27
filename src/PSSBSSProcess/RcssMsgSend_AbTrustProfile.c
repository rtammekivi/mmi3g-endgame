/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssEnum;

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
const char *RcssEnum_ToName(const struct RcssEnum *t, int value) __asm__("FUN_08107bb0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RcssMsgSend_AbTrustProfile(struct RcssSrv *s, int *mode) __asm__("FUN_08114240");

extern const struct RcssEnum Rcss_abTrustEnum[] __asm__("d_08303f58");
extern const char msg_atNoServer[] __asm__("s_08303590");
extern const char msg_atParam[] __asm__("s_083035c8");
extern const char id_atSuffix[] __asm__("s_083035f8");
extern const char msg_atNoGcf[] __asm__("s_0830360c");
extern const char msg_atMode[] __asm__("s_0830363c");
extern const char id_atTrustMode[] __asm__("s_08303674");
extern const char msg_atModeAppend[] __asm__("s_08303680");
extern const char msg_atSend[] __asm__("s_083036c0");

int RcssMsgSend_AbTrustProfile(struct RcssSrv *s, int *mode)
{
    char dst[52];
    int ok = 1;
    void *gcf;
    const char *type;

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_atNoServer);
        ok = 0;
    } else if (mode == 0) {
        CDispatcher_SendError2Router(s->owner, msg_atParam);
        ok = 0;
    }
    if (ok == 0)
        return 0;
    StarRec_PAL_strcpy(dst, s->server);
    StarRec_PAL_strcat(dst, id_atSuffix);
    gcf = GcfClient_GetGcfStruct(s, dst);
    if (gcf == 0) {
        if (s != 0)
            CDispatcher_SendError2Router(s->owner, msg_atNoGcf);
        ok = 0;
    } else {
        type = RcssEnum_ToName(Rcss_abTrustEnum, *mode);
        if (type == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_atMode);
            ok = 0;
        } else if (GCFStruct_AppendIdentFV(gcf, id_atTrustMode, type) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_atModeAppend);
            ok = 0;
        } else if (RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_atSend);
            ok = 0;
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
