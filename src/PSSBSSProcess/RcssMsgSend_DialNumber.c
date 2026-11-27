/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssDialNumber {
    char number[41];
    char name[1];
};

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RcssMsgSend_DialNumber(struct RcssSrv *s, struct RcssDialNumber *d) __asm__("FUN_0810eb30");

extern const char msg_noServer[] __asm__("s_082fe390");
extern const char id_dialSuffix[] __asm__("s_082fe8a0");
extern const char id_number[] __asm__("s_082fae50");
extern const char id_name[] __asm__("s_082f7434");
extern const char msg_dialNoGcf[] __asm__("s_082fe8a8");
extern const char msg_dialAppend[] __asm__("s_082fe8d4");
extern const char msg_dialSend[] __asm__("s_082fe904");

int RcssMsgSend_DialNumber(struct RcssSrv *s, struct RcssDialNumber *d)
{
    char dst[52];
    void *gcf;
    int ok = 1;

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_noServer);
        return 0;
    }
    StarRec_PAL_strcpy(dst, s->server);
    StarRec_PAL_strcat(dst, id_dialSuffix);
    gcf = GcfClient_GetGcfStruct(s, dst);
    if (gcf == 0) {
        ok = 0;
        CDispatcher_SendError2Router(s->owner, msg_dialNoGcf);
    } else {
        if (GCFStruct_AppendStringFV(gcf, id_number, d->number) != 0) {
            ok = 0;
            CDispatcher_SendError2Router(s->owner, msg_dialAppend);
        }
        if (d->name[0] != 0 && GCFStruct_AppendStringFV(gcf, id_name, d->name) != 0) {
            ok = 0;
            CDispatcher_SendError2Router(s->owner, msg_dialAppend);
        }
        if (ok != 0 && RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_dialSend);
            ok = 0;
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
