/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_hciTmr {
    char pad0[0x20];
    void (*cb)(unsigned char ev, int len, unsigned char *p);
};

extern struct bt_hciTmr bt_hciTmrA __asm__("d_083d6ea8");
extern unsigned char bt_hciTmrEv __asm__("d_083d6ecc");

void bt_hciCmdStatus(unsigned char ev, int len, unsigned char *p) __asm__("FUN_081ec048");
void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
void bt_hciSend(unsigned short op, unsigned char len) __asm__("FUN_081ecc70");

void bt_hciAcceptConn(unsigned char *addr, unsigned char role) __asm__("FUN_081ede14");

void bt_hciAcceptConn(unsigned char *addr, unsigned char role)
{
    struct bt_glob *g;

    bt_hciTmrA.cb = bt_hciCmdStatus;
    bt_hciTmrEv = 15;
    g = &bt_glob;
    bt_memcpy(&g->f63, addr, 6);
    g->f69 = role;
    bt_hciSend(0x40a, 7);
}
