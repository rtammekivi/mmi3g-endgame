/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "sdp.h"

int sdpc_send(struct bt_sdpSrv *s) __asm__("FUN_081f8574");
int bt_l2Disconnect(unsigned short cid) __asm__("FUN_08227f88");
void sdpc_finish(struct bt_sdpSrv *s, unsigned char type) __asm__("FUN_081f88e4");

void sdpc_next(struct bt_sdpSrv *s) __asm__("FUN_081f8848");

void sdpc_next(struct bt_sdpSrv *s)
{
    unsigned r;
    unsigned char st;

    do {
        r = sdpc_send(s);
        if (r == 2)
            continue;
        st = 2;
        switch (r) {
        default:
            st = 4;
            goto fail;
        case 0:
            if (s->fe6 == 2) {
                bt_l2Disconnect(s->cid9c);
                s->fe6 = 3;
            }
            break;
        case 2:
            break;
        case 12:
            st = 3;
        case 17:
        fail:
            bt_glob.sdpEv.status = st;
            sdpc_finish(s, 52);
            break;
        }
    } while (r != 0 && r != 2);
}
