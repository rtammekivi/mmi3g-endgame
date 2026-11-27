/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_hciTmr {
    char pad0[0x20];
    void (*cb)(unsigned char ev, int len, unsigned char *p);
};

extern struct bt_hciTmr bt_hciTmrA __asm__("d_083d6ea8");
extern unsigned char bt_hciTmrEv __asm__("d_083d6ecc");
extern unsigned char bt_hciCodPending __asm__("d_083d8e28");

void bt_hciCmdComplete(unsigned char ev, int len, unsigned char *p) __asm__("FUN_081ebfb0");
void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
int btlink_addrcmp(const void *a, int alen, const void *b, int blen) __asm__("FUN_081d5c4c");
void bt_hciSend(unsigned short op, unsigned char len) __asm__("FUN_081ecc70");
void bt_hciClear(void) __asm__("FUN_081ebf88");
void bt_hciNameChanged(void) __asm__("FUN_081ebee8");

void bt_hciNameStep(unsigned char step) __asm__("FUN_081ecf34");

void bt_hciNameStep(unsigned char step)
{
    unsigned char n;

    switch (step) {
    case 1:
        bt_hciTmrA.cb = bt_hciCmdComplete;
        bt_hciTmrEv = 14;
        n = bt_glob.nameLen;
        if (n)
            bt_memcpy(&bt_glob.f63, bt_glob.name, n > 248 ? 248 : n);
        else
            bt_glob.f63 = n;
        bt_hciSend(0xc13, 248);
        return;
    case 3:
    case 4:
        bt_hciCodPending = 0;
        if ((bt_glob.nameLen && btlink_addrcmp(&bt_glob.f63, bt_glob.nameLen, bt_glob.name, bt_glob.nameLen) == 0)
            || (bt_glob.nameLen == 0 && bt_glob.f63))
            bt_hciNameChanged();
        break;
    }
    bt_hciClear();
}
