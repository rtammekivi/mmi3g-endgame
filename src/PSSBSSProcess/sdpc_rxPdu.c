/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "sdp.h"

unsigned short bt_getBE16(const unsigned char *p) __asm__("FUN_081ea024");
void sdpc_finish(struct bt_sdpSrv *s, unsigned char type) __asm__("FUN_081f88e4");

void sdpc_rxPdu(struct bt_sdpSrv *s, unsigned short len, unsigned char *p) __asm__("FUN_081f8938");

void sdpc_rxPdu(struct bt_sdpSrv *s, unsigned short len, unsigned char *p)
{
    unsigned short n;

    if (len > 4 && s->tid == bt_getBE16(p + 1) && (n = bt_getBE16(p + 3)) == len - 5) {
        if (p[0] == 1) {
            s->cur->f22 = bt_getBE16(p + 5);
            sdpc_finish(s, 51);
            return;
        }
        s->cur->f22 = 0;
        if (p[0] - 1 == s->cur->type) {
            s->cur->f24 = p + 5;
            s->cur->f28 = n;
            bt_glob.sdpEv.status = 0;
            sdpc_finish(s, 50);
            return;
        }
    }
    bt_glob.sdpEv.status = 1;
    sdpc_finish(s, 52);
}
