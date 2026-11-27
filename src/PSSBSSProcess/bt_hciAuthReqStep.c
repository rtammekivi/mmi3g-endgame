/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "byteorder.h"

struct bt_authOp {
    char pad0[0x8];
    unsigned char busy;
    char pad9[3];
    struct bt_lnk *lnk;
};

struct bt_hciTmr {
    char pad0[0x20];
    void (*cb)(unsigned char ev, int len, unsigned char *p);
};

struct bt_hciCur {
    char pad0[0x14];
    struct bt_authOp *op;
    char pad18[0xb];
    unsigned char parm[2];
};

extern struct bt_hciTmr bt_hciTmrA __asm__("d_083d6ea8");
extern unsigned char bt_hciTmrEv __asm__("d_083d6ecc");
extern struct bt_hciCur bt_hciCur __asm__("d_083d6dac");

void bt_hciCmdStatus(unsigned char ev, int len, unsigned char *p) __asm__("FUN_081ec048");
void bt_hciSend(unsigned short op, unsigned char len) __asm__("FUN_081ecc70");
void bt_hciClear(void) __asm__("FUN_081ebf88");
void bt_lnkAuthDone(struct bt_lnk *l) __asm__("FUN_081f34b0");

void bt_hciAuthReqStep(unsigned char step) __asm__("FUN_081f35e0");

void bt_hciAuthReqStep(unsigned char step)
{
    struct bt_authOp *op;

    switch (step) {
    case 1:
        bt_hciTmrA.cb = bt_hciCmdStatus;
        bt_hciTmrEv = 15;
        {
            struct bt_hciCur *c = &bt_hciCur;

            le16_put(c->parm, c->op->lnk->handle);
        }
        bt_hciSend(0x411, 2);
        return;
    case 3:
        ((struct bt_authOp *)bt_glob.cur)->busy = 0;
        if (bt_glob.f31 != 0)
            bt_lnkAuthDone(((struct bt_authOp *)bt_glob.cur)->lnk);
        else
            ((struct bt_authOp *)bt_glob.cur)->lnk->f79 = 2;
        break;
    }
    bt_hciClear();
}
