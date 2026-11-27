/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "btch.h"

struct bt_chEvData {
    unsigned char code;
    int a;
    unsigned short len;
    unsigned char *data;
};

int bt_dlcDisc(unsigned char m, unsigned char j) __asm__("FUN_081f7468");
void bt_chCreditSend(struct bt_ch *c) __asm__("FUN_081f74bc");
void bt_muxTxRun(unsigned char m) __asm__("FUN_081f7830");
void bt_muxClose(unsigned char m) __asm__("FUN_081f7d74");

void bt_chEvent(struct bt_ch *c, int a, unsigned char r, unsigned char *b) __asm__("FUN_081f78d0");

void bt_chEvent(struct bt_ch *c, int a, unsigned char r, unsigned char *b)
{
    struct bt_chEvData ev;
    unsigned char *p;

    switch (r) {
    case 6:
        if (bt_glob.mux[c->f51].f13c)
            bt_glob.mux[c->f51].f13c--;
        ev.data = (unsigned char *)bt_glob.mux[c->f51].peer;
        bt_muxTxRun(c->f51);
        break;
    case 5:
        p = bt_glob.mux[c->f51].f11c;
        if (p[2] & 1) {
            ev.data = p + 3;
            ev.len = p[2] >> 1;
        } else {
            ev.data = p + 4;
            ev.len = (p[2] >> 1) | (p[3] << 8 >> 1);
        }
        if (bt_glob.mux[c->f51].flags & 0x80) {
            if (bt_glob.mux[c->f51].f11c[1] == 0xff) {
                if ((unsigned short)c->f7c + *ev.data < (unsigned short)c->f7c) {
                    if (bt_dlcDisc(c->f51, c->f52) != 2)
                        bt_muxClose(c->f51);
                    return;
                }
                c->f7c += *ev.data;
                ev.data++;
                bt_muxTxRun(c->f51);
            }
            if (ev.len) {
                if (c->f7e == 0) {
                    if (bt_dlcDisc(c->f51, c->f52) != 2)
                        bt_muxClose(c->f51);
                    return;
                }
                c->f7e--;
            }
        } else {
            if (ev.len)
                c->f7a--;
        }
        if (ev.len == 0)
            return;
        break;
    case 12:
        ev.data = b;
        ev.len = 2;
        break;
    case 14:
        ev.data = b;
        ev.len = 1;
        break;
    case 8:
    case 9:
    case 11:
        if (b) {
            ev.data = b;
            ev.len = 8;
        } else
            ev.len = 0;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        ev.data = (unsigned char *)bt_glob.mux[c->f51].f110;
        ev.len = 0xf0;
        break;
    default:
        ev.data = 0;
        ev.len = 0;
        break;
    }
    ev.a = a;
    ev.code = r;
    ((void (*)(struct bt_ch *, struct bt_chEvData *))c->f8)(c, &ev);
    if (r == 5)
        bt_chCreditSend(c);
}
