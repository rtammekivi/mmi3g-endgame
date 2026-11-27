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
int RcssMsgSend_HandsFreeOnOff(struct RcssSrv *s, const unsigned char *mode) __asm__("FUN_0810f478");

extern const struct RcssEnum Rcss_hfModeEnum[] __asm__("d_08303d98");
extern const char msg_noBthsServer[] __asm__("s_082fe390");
extern const char dst_setHandsfree[] __asm__("s_082fed84");
extern const char id_mode[] __asm__("s_082f74f8");
extern const char msg_hfNoGcf[] __asm__("s_082fed94");
extern const char msg_hfAdd[] __asm__("s_082fedc4");
extern const char msg_hfSend[] __asm__("s_082fee04");

int RcssMsgSend_HandsFreeOnOff(struct RcssSrv *s, const unsigned char *mode)
{
    char dst[52];
    void *gcf;
    int ok = 1;

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_noBthsServer);
        return 0;
    }
    StarRec_PAL_strcpy(dst, s->server);
    StarRec_PAL_strcat(dst, dst_setHandsfree);
    gcf = GcfClient_GetGcfStruct(s, dst);
    if (gcf == 0) {
        CDispatcher_SendError2Router(s->owner, msg_hfNoGcf);
        ok = 0;
    } else {
        if (GCFStruct_AppendIdentFV(gcf, id_mode, RcssEnum_ToName(Rcss_hfModeEnum, *mode)) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_hfAdd);
            ok = 0;
        } else if (RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
            CDispatcher_SendError2Router(s->owner, msg_hfSend);
            ok = 0;
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
