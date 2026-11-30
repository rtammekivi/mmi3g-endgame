/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_chL2ev {
    unsigned char code;
    char pad1;
    unsigned short n;
    struct bt_muxL2 *lnk;
    char pad8[4];
    unsigned short len;
    char pade[2];
    void *p;
};

int bt_muxAlloc(struct bt_muxL2 *l2, unsigned short cid, unsigned char *pm) __asm__("FUN_081f70e0");
int bt_muxFind(struct bt_muxL2 *l2, unsigned char *pm) __asm__("FUN_081f7240");
int bt_l2ConnectRsp(unsigned short cid, int res, int st) __asm__("FUN_08227d8c");
int bt_l2Disconnect(unsigned short cid) __asm__("FUN_08227f88");
void dl_append(struct dl *h, struct dl *n) __asm__("FUN_081ea116");
unsigned int rf_fcsCheck(const char *p, unsigned char len, unsigned char fcs) __asm__("FUN_08229cd0");
void bt_muxClose(unsigned char m) __asm__("FUN_081f7d74");
void bt_muxRxFrame(unsigned char m, unsigned char ctl) __asm__("FUN_081f6124");

void bt_chL2Event(unsigned short cid, struct bt_chL2ev *ev) __asm__("FUN_081f6558");

void bt_chL2Event(unsigned short cid, struct bt_chL2ev *ev)
{
    unsigned char m;
    unsigned char hl;
    unsigned char *p;
    unsigned char *d;
    unsigned int r;
    struct bt_muxTx *t;

    switch (ev->code) {
    case 1:
        if (bt_muxAlloc(ev->lnk, cid, &m) != 0) {
            bt_l2ConnectRsp(cid, 4, 0);
            break;
        }
        bt_l2ConnectRsp(cid, 0, 0);
        bt_glob.mux[m].f123 = 3;
        break;
    case 2:
    case 4:
    case 6:
        if (bt_muxFind(ev->lnk, &m) == 0) {
            if (ev->code == 6) {
                bt_glob.mux[m].f118 = (void *)(unsigned int)ev->n;
                bt_glob.mux[m].peer = ev->p;
                t = ev->p;
                if ((unsigned int)t->f10 <= 1 && t != &bt_glob.mux[m].tx)
                    dl_append(&bt_glob.mux[m].txFree, &t->dl);
            }
            bt_muxRxFrame(m, ev->code);
            break;
        }
        if (ev->code == 2)
            goto disc;
        break;
    case 5:
        if (bt_muxFind(ev->lnk, &m) != 0)
            goto disc;
        bt_glob.mux[m].f11c = p = ev->p;
        if (p[2] & 1) {
            bt_glob.mux[m].f120 = p[2] >> 1;
            hl = 1;
        } else {
            bt_glob.mux[m].f120 = p[2] >> 1 | p[3] << 7;
            hl = 2;
        }
        d = bt_glob.mux[m].f11c;
        if (d[1] == 0xef || d[1] == 0xff) {
            if (d[1] == 0xff)
                hl++;
            r = rf_fcsCheck((char *)d, 2, d[ev->len - 1]);
        } else
            r = rf_fcsCheck((char *)d, hl + 2, d[ev->len - 1]);
        if (r && ev->len != bt_glob.mux[m].f120 + hl + 3)
            r = 0;
        if (!r)
            bt_muxClose(m);
        else
            bt_muxRxFrame(m, bt_glob.mux[m].f11c[1]);
        break;
    disc:
        bt_l2Disconnect(cid);
    }
}
