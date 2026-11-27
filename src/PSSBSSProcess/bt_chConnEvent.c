/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btch.h"

struct bt_chEv {
    unsigned char code;
    char pad1[7];
    struct bt_chReq *p;
};

int bt_chConnect(void *a, unsigned char dlci, struct bt_ch *c) __asm__("FUN_081f3950");
void bt_chEvent(struct bt_ch *c, int a, unsigned char r, int b) __asm__("FUN_081f78d0");
int bt_chSendFrame(unsigned char type, unsigned char a, unsigned char b) __asm__("FUN_081f57e0");
void bt_dlcClose(unsigned char m, unsigned char j) __asm__("FUN_081f7af0");

void bt_chConnEvent(struct bt_chEv *e) __asm__("FUN_081f3bf0");

void bt_chConnEvent(struct bt_chEv *e)
{
    struct bt_ch *c = (struct bt_ch *)((char *)e->p - 20);
    int r;

    if (c->st != 7)
        return;
    if (e->p->f14 == 0) {
        if (e->code == 40) {
            r = bt_chConnect(c->req.addr, c->f53, c);
            if (r == 2)
                return;
            bt_chEvent(c, r, 4, 0);
        } else
            bt_chEvent(c, 20, 4, 0);
    } else if (e->code == 40) {
        c->st = 3;
        bt_chEvent(c, 0, 1, 0);
    } else {
        bt_chSendFrame(31, c->f51, c->f53);
        c->st = 8;
        bt_dlcClose(c->f51, c->f52);
    }
}
