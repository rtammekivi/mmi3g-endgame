/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "btch.h"

int bt_reqSubmit(struct bt_chReq *r) __asm__("FUN_081f0ae8");
void bt_chConnEvent(void *e) __asm__("FUN_081f3bf0") __attribute__((nothrow));
void bt_chEvent(struct bt_ch *c, void *a, unsigned char r, int b) __asm__("FUN_081f78d0");
void bt_dlcClose(unsigned char m, unsigned char j) __asm__("FUN_081f7af0");
void bt_muxDmReply(unsigned char m, unsigned char *p) __asm__("FUN_081f5888") __attribute__((nothrow));

void bt_chCtlEvent(struct bt_ch *c, unsigned char ctl) __asm__("FUN_081f5a34");

void bt_chCtlEvent(struct bt_ch *c, unsigned char ctl)
{
    int r;

    switch (ctl) {
    case 63:
        c->st = 7;
        c->req.cb = bt_chConnEvent;
        c->req.addr = bt_glob.mux[c->f51].f110;
        c->req.ctx = (void *)(c->f53 >> 1);
        c->req.f14 = 1;
        r = bt_reqSubmit(&c->req);
        if (r == 0) {
            c->st = 3;
            bt_chEvent(c, 0, 1, 0);
        } else if (r != 2) {
            c->st = 0;
            bt_muxDmReply(c->f51, bt_glob.mux[c->f51].f11c);
            bt_dlcClose(c->f51, c->f52);
        }
        break;
    case 83:
    case 239:
    case 255:
        bt_muxDmReply(c->f51, bt_glob.mux[c->f51].f11c);
        break;
    }
}
