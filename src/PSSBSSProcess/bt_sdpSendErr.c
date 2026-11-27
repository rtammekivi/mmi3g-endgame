/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sdp.h"

void bt_putBE16(unsigned char *p, unsigned short v) __asm__("FUN_081ea0d2");
int bt_l2Send(unsigned short cid, void *f) __asm__("FUN_08227e14");

void bt_sdpSendErr(struct bt_sdpSrv *s, struct bt_sdpFrame *f, unsigned short code) __asm__("FUN_081f8db8");

void bt_sdpSendErr(struct bt_sdpSrv *s, struct bt_sdpFrame *f, unsigned short code)
{
    f->f34 = 1;
    bt_putBE16((unsigned char *)f + 55, 2);
    bt_putBE16(f->data, code);
    f->f1f = 5;
    f->len = 2;
    if (bt_l2Send(s->conn->cid, f) != 2)
        s->conn->busy = 0;
}
