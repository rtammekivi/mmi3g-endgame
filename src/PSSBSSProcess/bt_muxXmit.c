/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_muxFrame {
    struct dl dl;
    char pad8[4];
    unsigned short f0c;
    unsigned char f0e;
    char padf[5];
    unsigned char *data;
    unsigned short f18;
    char pad1a[5];
    unsigned char f1f;
    unsigned char fcs;
    char pad21[0x36 - 0x21];
    unsigned char addr;
    unsigned char ctl;
    unsigned char len;
};

unsigned char bt_fcs(unsigned char *p, int n) __asm__("FUN_08229c94");
void dl_append(struct dl *h, struct dl *n) __asm__("FUN_081ea116");
void bt_muxL2Event(unsigned char m, struct bt_muxFrame *f) __asm__("FUN_081f5654");
int bt_l2Send(unsigned short cid, struct bt_muxFrame *f) __asm__("FUN_08227e14");

int bt_muxXmit(unsigned char ctl, unsigned char m, struct bt_muxFrame *f) __asm__("FUN_081f5704");

int bt_muxXmit(unsigned char ctl, unsigned char m, struct bt_muxFrame *f)
{
    int ret = 2;

    f->ctl = ctl;
    f->len = 1;
    f->f1f = 3;
    f->f0e = 4;
    f->fcs = bt_fcs(&f->addr, 3);
    f->f18 = 1;
    f->data = &f->fcs;
    f->f0c = 0;
    if (ctl == 63 || ctl == 83) {
        if (bt_glob.mux[m].flags & 0x40)
            dl_append(&bt_glob.mux[m].rxPend, &f->dl);
        else
            bt_muxL2Event(m, f);
    } else
        ret = bt_l2Send(bt_glob.mux[m].cid, f);
    return ret;
}
