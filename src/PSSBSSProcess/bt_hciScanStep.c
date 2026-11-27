/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_hciTmr {
    char pad0[0x20];
    void (*cb)(unsigned char ev, int len, unsigned char *p);
};

extern struct bt_hciTmr bt_hciTmrA __asm__("d_083d6ea8");
extern unsigned char bt_hciTmrEv __asm__("d_083d6ecc");
extern unsigned char bt_hciScanSt __asm__("d_083d6ee6");
extern unsigned char bt_hciErr __asm__("d_083d6d9d");

void bt_hciCmdComplete(unsigned char ev, int len, unsigned char *p) __asm__("FUN_081ebfb0");
int bt_hciSend(unsigned short op, unsigned char len) __asm__("FUN_081ecc70");
void bt_hciClear(void) __asm__("FUN_081ebf88");
void bt_hciNotifyRegs(unsigned short mask) __asm__("FUN_081ec180");
int bt_hciScanAct(unsigned short op, unsigned short *p) __asm__("FUN_081ed658");

void bt_hciScanStep(unsigned char ev) __asm__("FUN_081ed708");

static inline int bt_hciScanIac(void)
{
    unsigned char v;
    unsigned char act;

    v = ((struct bt_scanReq *)bt_glob.cur)->valid;
    act = 0;
    if (v != 0 && v != 2) {
        if (bt_glob.f201c == 1 && !(v & 16))
            act = 1;
        if (bt_glob.f201c == 0 && (v & 16))
            act = 2;
    }
    if (act) {
        bt_glob.f63 = act;
        bt_glob.f64 = 0x33;
        bt_glob.f65 = 0x8b;
        bt_glob.f66 = 0x9e;
        if (act == 2) {
            bt_glob.f67 = 0;
            bt_glob.f68 = 0x8b;
            bt_glob.f69 = 0x9e;
        }
        bt_hciSend(0xc3a, act * 3 + 1);
        return 1;
    }
    return 0;
}

void bt_hciScanStep(unsigned char ev)
{
    unsigned char *m;
    unsigned short *iv;
    unsigned char s;
    unsigned char v;
    unsigned char t;

    if (((struct bt_scanReq *)bt_glob.cur)->mode == 1) {
        m = &bt_glob.key[1].valid;
        iv = bt_glob.key[1].iv;
    } else {
        m = &bt_glob.key[2].valid;
        iv = bt_glob.key[2].iv;
    }
    switch (ev) {
    case 1:
        bt_hciTmrA.cb = bt_hciCmdComplete;
        bt_hciTmrEv = 14;
        bt_hciScanSt = 0;
        bt_hciErr = 0;
    case 2:
        if (bt_hciScanAct(0xc1c, ((struct bt_scanReq *)bt_glob.cur)->iv) == 1) {
            bt_glob.f17a = 1;
            return;
        }
        if (bt_hciScanAct(0xc1e, ((struct bt_scanReq *)bt_glob.cur)->iv) == 1) {
            bt_glob.f17a = 2;
            return;
        }
        if (bt_hciScanIac() == 1) {
            bt_hciScanSt = 3;
            return;
        }
        s = bt_glob.key[0].valid;
        v = ((struct bt_scanReq *)bt_glob.cur)->valid;
        t = v & 3;
        if ((s & 3) != t) {
            bt_glob.f63 = t;
            bt_hciSend(0xc1a, 1);
            bt_glob.f17a = 4;
            return;
        }
        if (s != v) {
            bt_glob.key[0].valid = ((struct bt_scanReq *)bt_glob.cur)->valid;
            if (m)
                *m = ((struct bt_scanReq *)bt_glob.cur)->valid;
        }
        break;
    case 3:
        switch (bt_hciScanSt) {
        case 1:
            bt_glob.key[0].iv[2] = ((struct bt_scanReq *)bt_glob.cur)->iv[2];
            bt_glob.key[0].iv[3] = ((struct bt_scanReq *)bt_glob.cur)->iv[3];
            if (iv) {
                iv[2] = ((struct bt_scanReq *)bt_glob.cur)->iv[2];
                iv[3] = ((struct bt_scanReq *)bt_glob.cur)->iv[3];
            }
            bt_hciScanStep(2);
            return;
        case 2:
            bt_glob.key[0].iv[0] = ((struct bt_scanReq *)bt_glob.cur)->iv[0];
            bt_glob.key[0].iv[1] = ((struct bt_scanReq *)bt_glob.cur)->iv[1];
            if (iv) {
                iv[0] = ((struct bt_scanReq *)bt_glob.cur)->iv[0];
                iv[1] = ((struct bt_scanReq *)bt_glob.cur)->iv[1];
            }
            bt_hciScanStep(2);
            return;
        case 3:
            if (((struct bt_scanReq *)bt_glob.cur)->valid & 16)
                bt_glob.f201c = 1;
            else
                bt_glob.f201c = 0;
            bt_hciScanStep(2);
            return;
        case 4:
            bt_glob.key[0].valid = ((struct bt_scanReq *)bt_glob.cur)->valid;
            if (m)
                *m = ((struct bt_scanReq *)bt_glob.cur)->valid;
            break;
        }
        break;
    }
    if (bt_glob.cur == &bt_glob.scanNew)
        bt_glob.f50 &= ~4;
    else
        bt_glob.f50 &= ~8;
    bt_glob.f30 = 10;
    bt_glob.evSt = ((struct bt_scanReq *)bt_glob.cur)->valid;
    bt_hciNotifyRegs(0x200);
    bt_hciClear();
}
