/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "btch.h"

struct bt_muxFrame {
    union {
        struct dl dl;
        unsigned char hdr[12];
    } u;
    unsigned short len;
    unsigned char f0e;
    char padf[5];
    unsigned char *data;
    unsigned short f18;
    char pad1a[5];
    unsigned char hlen;
    unsigned char fcs;
    char pad21[0x39 - 0x21];
};

int bt_dlcFind(unsigned char m, unsigned char dlci, unsigned char *j) __asm__("FUN_081f740c");
unsigned char bt_fcs(unsigned char *p, int n) __asm__("FUN_08229c94");
int bt_l2Send(unsigned short cid, struct bt_muxFrame *f) __asm__("FUN_08227e14");

int bt_muxSend(unsigned char m, unsigned char dlci, struct bt_muxFrame *f) __asm__("FUN_081f6a28");

int bt_muxSend(unsigned char m, unsigned char dlci, struct bt_muxFrame *f)
{
    struct bt_ch *c;
    unsigned char j;
    unsigned char n;
    unsigned char hl;
    unsigned short len;

    c = 0;
    n = f->len > 127 ? 4 : 3;
    if (bt_dlcFind(m, dlci, &j) == 0) {
        c = (struct bt_ch *)bt_glob.dlc[m][j].ch;
        if ((bt_glob.mux[m].flags & 0x80) && c->f7a != 0)
            n++;
    }
    hl = n;
    if (bt_glob.mux[m].flags & 1)
        f->u.hdr[57 - n--] = dlci << 2 | 3;
    else
        f->u.hdr[57 - n--] = dlci << 2 | 1;
    if (j != 255 && (bt_glob.mux[m].flags & 0x80) && c->f7a != 0)
        f->u.hdr[57 - n--] = 0xff;
    else
        f->u.hdr[57 - n--] = 0xef;
    len = f->len;
    if (len > 127) {
        f->u.hdr[57 - n--] = f->len << 1;
        f->u.hdr[57 - n--] = (len & 0x7f80) >> 7;
    } else
        f->u.hdr[57 - n--] = f->len << 1 | 1;
    f->hlen = hl;
    if (j != 255 && (bt_glob.mux[m].flags & 0x80) && c->f7a != 0) {
        f->u.hdr[57 - n] = c->f7a;
        c->f7e += c->f7a;
        c->f7a = 0;
    }
    f->f0e = (f->f0e & 1) | 4;
    f->fcs = bt_fcs(&f->u.hdr[57 - hl], 2);
    f->f18 = 1;
    f->data = &f->fcs;
    return bt_l2Send(bt_glob.mux[m].cid, f);
}
