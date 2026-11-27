/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

int GCFStruct_CreateEvnt(const char *dest, const char *name, void **evt) __asm__("FUN_08048ab8");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RcssMsgSend_BthsAvailable(struct RcssSrv *s, const unsigned char *version, int available) __asm__("FUN_0810e6f4");

extern const char msg_baNoServer[] __asm__("s_082fe548");
extern const char ev_bthsAvailable[] __asm__("s_082fe580");
extern const char msg_baNoGcf[] __asm__("s_082fe594");
extern const char id_baAvailable[] __asm__("s_082fe5c4");
extern const char id_version[] __asm__("s_082f5c84");
extern const char msg_baAdd[] __asm__("s_082fe5d0");
extern const char msg_baSend[] __asm__("s_082fe604");

int RcssMsgSend_BthsAvailable(struct RcssSrv *s, const unsigned char *version, int available)
{
    void *evt = 0;
    int ok = 1;

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_baNoServer);
        return 0;
    }
    if (GCFStruct_CreateEvnt(s->server, ev_bthsAvailable, &evt) != 0 || evt == 0) {
        CDispatcher_SendError2Router(s->owner, msg_baNoGcf);
        ok = 0;
    } else {
        if (GCFStruct_AppendIntFV(evt, id_baAvailable, available) != 0
            || (version != 0 && GCFStruct_AppendIntFV(evt, id_version, *version) != 0)) {
            CDispatcher_SendError2Router(s->owner, msg_baAdd);
            ok = 0;
        }
        if (ok != 0) {
            if (RemoteCtrl_SendGcfMsg(s, evt) == 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_baSend);
                ok = 0;
            }
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(evt);
    }
    if (ok != 0)
        return 3;
    return 0;
}
