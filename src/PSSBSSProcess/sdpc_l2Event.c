/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "sdp.h"

struct sdpc_l2ev {
    unsigned char code;
    char pad1[3];
    struct bt_sdpSrv *s;
    int f8;
    unsigned short len;
    char pade[2];
    unsigned char *data;
};

struct bt_sdpSrv *bt_lnkByCid(unsigned short cid, unsigned char alt) __asm__("FUN_081fa2e4");
void sdpc_finish(struct bt_sdpSrv *s, unsigned char type) __asm__("FUN_081f88e4");
void sdpc_next(struct bt_sdpSrv *s) __asm__("FUN_081f8848");
void sdpc_rxPdu(struct bt_sdpSrv *s, unsigned short len, unsigned char *p) __asm__("FUN_081f8938");

void sdpc_l2Event(unsigned short cid, struct sdpc_l2ev *ev) __asm__("FUN_081f89ec");

void sdpc_l2Event(unsigned short cid, struct sdpc_l2ev *ev)
{
    struct bt_sdpSrv *s = ev->s;

    switch (ev->code) {
    case 2:
        s->cid9c = cid;
        s->fe6 = 2;
        dl_insertHead(&s->reqs, &s->cur->link);
        s->cur = 0;
        sdpc_next(s);
        break;
    case 4:
        s = bt_lnkByCid(cid, 1);
        if (s == 0)
            break;
        s->cid9c = 0;
        s->fe6 = 0;
        if (s->cur != 0) {
            bt_glob.sdpEv.status = 2;
            sdpc_finish(s, 52);
        } else
            sdpc_next(s);
        break;
    case 5:
        sdpc_rxPdu(s, ev->len, ev->data);
        break;
    }
}
