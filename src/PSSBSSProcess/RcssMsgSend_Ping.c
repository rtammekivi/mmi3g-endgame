/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RcssMsgSend_Ping(struct RcssSrv *s, const int *value) __asm__("FUN_0810e600");

extern const char msg_noBthsServer[] __asm__("s_082fe390");
extern const char dst_ping[] __asm__("s_082fe4c0");
extern const char msg_pingNoGcf[] __asm__("s_082fe4c8");
extern const char id_pingValue[] __asm__("s_082fe4ec");
extern const char msg_pingAdd[] __asm__("s_082fe4f4");
extern const char msg_pingSend[] __asm__("s_082fe51c");

int RcssMsgSend_Ping(struct RcssSrv *s, const int *value)
{
    char dst[52];
    void *gcf;
    int ok = 1;
    int v = 0;

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_noBthsServer);
        return 0;
    }
    StarRec_PAL_strcpy(dst, s->server);
    StarRec_PAL_strcat(dst, dst_ping);
    gcf = GcfClient_GetGcfStruct(s, dst);
    if (gcf == 0) {
        CDispatcher_SendError2Router(s->owner, msg_pingNoGcf);
        ok = 0;
    } else {
        if (value != 0)
            v = *value;
        if (GCFStruct_AppendIntFV(gcf, id_pingValue, v) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_pingAdd);
            ok = 0;
        }
        if (ok != 0) {
            if (RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
                CDispatcher_SendError2Router(s->owner, msg_pingSend);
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
