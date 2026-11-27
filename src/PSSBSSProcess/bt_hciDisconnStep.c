/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "byteorder.h"

struct bt_hciTmr {
    char pad0[0x20];
    void (*cb)(unsigned char ev, int len, unsigned char *p);
};

struct bt_lnkReq {
    char pad0[8];
    unsigned char busy;
    char pad9[0x67];
    unsigned short handle;
    unsigned char state;
    char pad73[2];
    char reason;
};

extern struct bt_hciTmr bt_hciTmrA __asm__("d_083d6ea8");
extern unsigned char bt_hciTmrEv __asm__("d_083d6ecc");

void bt_hciCmdStatus(unsigned char ev, int len, unsigned char *p) __asm__("FUN_081ec048");
void bt_hciSend(unsigned short op, unsigned char len) __asm__("FUN_081ecc70");
void bt_hciNotifyRegs(unsigned short mask) __asm__("FUN_081ec180");
void bt_hciClear(void) __asm__("FUN_081ebf88");

void bt_hciDisconnStep(unsigned char step) __asm__("FUN_081edbec");

void bt_hciDisconnStep(unsigned char step)
{
    struct bt_glob *g;
    char r;

    switch (step) {
    case 1:
        bt_hciTmrA.cb = bt_hciCmdStatus;
        bt_hciTmrEv = 15;
        g = &bt_glob;
        le16_put(&g->f63, ((struct bt_lnkReq *)g->cur)->handle);
        r = ((struct bt_lnkReq *)g->cur)->reason;
        if (r)
            g->f65 = r;
        else
            g->f65 = 19;
        bt_hciSend(0x406, 3);
        return;
    case 3:
        if (((struct bt_lnkReq *)bt_glob.cur)->state == 4)
            ((struct bt_lnkReq *)bt_glob.cur)->state = 5;
        if (((struct bt_lnkReq *)bt_glob.cur)->busy == 8)
            ((struct bt_lnkReq *)bt_glob.cur)->busy = 0;
        if (bt_glob.f31 != 0)
            if (bt_glob.f31 != 2) {
                ((struct bt_lnkReq *)bt_glob.cur)->state = 3;
                bt_glob.f30 = 6;
                bt_glob.reqSt = bt_glob.f31;
                bt_glob.req = bt_glob.cur;
                bt_glob.f31 = 31;
                bt_hciNotifyRegs(32);
            }
        break;
    }
    bt_hciClear();
}
