/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "byteorder.h"

struct bt_nameReq {
    struct dl dl;
    char pad8[0x18];
    unsigned char addr[6];
    char pad26[2];
    unsigned char psr;
    unsigned char psm;
    unsigned short clkoff;
};

void bt_hciCmdStatus(unsigned char ev, int len, unsigned char *p) __asm__("FUN_081ec048");
void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
void bt_hciSend(unsigned short op, unsigned char len) __asm__("FUN_081ecc70");
void bt_hciReqDoneAll(void *r) __asm__("FUN_081ec764");
void bt_hciClear(void) __asm__("FUN_081ebf88");

void bt_hciNameStep2(unsigned char step) __asm__("FUN_081edd50");

void bt_hciNameStep2(unsigned char step)
{
    unsigned char *p;
    unsigned char *q;

    switch (step) {
    case 1:
        dl_insertHead(&bt_glob.hq[3], bt_glob.cur);
        bt_glob.tmrCb = (void *)bt_hciCmdStatus;
        bt_glob.tmrEv = 15;
        bt_memcpy(&bt_glob.f63, ((struct bt_nameReq *)bt_glob.cur)->addr, 6);
        p = &((struct bt_nameReq *)bt_glob.cur)->psr;
        q = &bt_glob.f69;
        *q++ = *p++;
        *q++ = *p++;
        le16_put(q, *(unsigned short *)p);
        bt_hciSend(0x419, 10);
        return;
    case 3:
        if (bt_glob.f31)
            bt_hciReqDoneAll(bt_glob.cur);
        break;
    }
    bt_hciClear();
}
