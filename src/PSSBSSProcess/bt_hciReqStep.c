/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_hciReq {
    struct dl dl;
    unsigned char op;
    char pad9[0x17];
    unsigned short cmd;
    unsigned char len;
    char pad23;
    unsigned char *param;
    unsigned char ev;
    char pad29[0x10];
    unsigned char flags;
};

void bt_hciOpDone(unsigned char ev, unsigned char st, unsigned char *p) __asm__("FUN_081ec09c");
void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
void bt_hciSend(unsigned short op, unsigned char len) __asm__("FUN_081ecc70");
void bt_hciClear(void) __asm__("FUN_081ebf88");
void bt_hciReqDone(struct bt_hciReq *r) __asm__("FUN_081ec474");

void bt_hciReqStep(unsigned char step) __asm__("FUN_081ecd48");

void bt_hciReqStep(unsigned char step)
{
    unsigned char op = ((struct bt_hciReq *)bt_glob.cur)->op;

    switch (step) {
    case 1:
        dl_insertHead(&bt_glob.hq[3], bt_glob.cur);
        bt_glob.tmrCb = bt_hciOpDone;
        bt_glob.tmrEv = ((struct bt_hciReq *)bt_glob.cur)->ev;
        bt_memcpy(&bt_glob.f63, ((struct bt_hciReq *)bt_glob.cur)->param, ((struct bt_hciReq *)bt_glob.cur)->len);
        bt_hciSend(((struct bt_hciReq *)bt_glob.cur)->cmd, ((struct bt_hciReq *)bt_glob.cur)->len);
        return;
    case 2:
        if (!(((struct bt_hciReq *)bt_glob.cur)->flags & 2))
            return;
        break;
    case 3:
        bt_hciReqDone(bt_glob.cur);
        break;
    }
    if (op == 26)
        bt_hciClear();
}
