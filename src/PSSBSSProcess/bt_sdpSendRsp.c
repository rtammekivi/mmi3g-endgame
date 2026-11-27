/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sdp.h"

void bt_putBE16(unsigned char *p, unsigned short v) __asm__("FUN_081ea0d2");
int bt_l2Send(unsigned short cid, void *f) __asm__("FUN_08227e14");

void bt_sdpSendRsp(struct bt_sdpSrv *s, struct bt_sdpFrame *f, int n, int hdr) __asm__("FUN_081f8d2c");

void bt_sdpSendRsp(struct bt_sdpSrv *s, struct bt_sdpFrame *f, int n, int hdr)
{

    if (s->conn->cont != 0) {
        f->data[n] = 1;
        n++;
        f->data[n] = s->conn->cont;
    } else
        f->data[n] = 0;
    bt_putBE16((unsigned char *)f + hdr + 35, n + 1);
    f->f1f = 5;
    f->len = n + 1;
    if (bt_l2Send(s->conn->cid, f) != 2)
        s->conn->busy = 0;
}


