/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

int RcssMsgReceive_SignalQuality(struct RcssSrv *s, void *msg) __asm__("FUN_0810850c");

extern const char msg_sqInvalid[] __asm__("s_082f6298");
extern const char id_rssi[] __asm__("s_082f62cc");
extern const char msg_sqGetRssi[] __asm__("s_082f62d4");
extern const char id_ber[] __asm__("s_082f6318");
extern const char msg_sqGetBer[] __asm__("s_082f631c");
extern const char msg_sqResp[] __asm__("s_082f6360");

int RcssMsgReceive_SignalQuality(struct RcssSrv *s, void *msg)
{
    int *rssi = 0;
    int *ber = 0;
    int ok = 1;
    struct GRemoteCtrl *grc;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_sqInvalid);
        ok = 0;
    } else {
        if (GCFStruct_GetInteger(msg, id_rssi, &rssi) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_sqGetRssi);
            ok = 0;
        } else if (GCFStruct_GetInteger(msg, id_ber, &ber) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_sqGetBer);
            ok = 0;
        }
        if (ok == 0)
            return 0;
        { register int k __asm__ ("r1"); __asm__ ("" : "=r" (k)); __asm__ ("" : : "r" (k)); }
        grc = s->grc;
        grc->data.ber = *ber;
        grc->data.rssi = *rssi;
        if (GRemote_onSendResp(grc, 99, 0, 0) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_sqResp);
            ok = 0;
        }
    }
    if (ok != 0)
        return 3;
    return 0;
}
