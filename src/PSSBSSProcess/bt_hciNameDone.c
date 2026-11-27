/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_nameEv {
    struct dl dl;
    unsigned char busy;
    char pad9[0x20 - 9];
    unsigned char addr[6];
    char pad26[2];
    unsigned char len;
    char pad29[3];
    unsigned char *name;
    char pad30[8];
    unsigned char type;
    unsigned char flags;
    char pad3a[2];
};

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
void bt_hciReqDoneAll(void *r) __asm__("FUN_081ec764");

void bt_hciNameDone(int len, unsigned char *p) __asm__("FUN_081ee858");

void bt_hciNameDone(int len, unsigned char *p)
{
    struct bt_nameEv ev;
    unsigned int n;

    bt_glob.f31 = p[0];
    if (p[0] == 0) {
        for (n = 0; n < 248; n++)
            if (p[7 + n] == 0)
                break;
        if (n == 248)
            p[7 + n] = 0;
        ev.len = n;
        ev.name = p + 7;
    }
    ev.busy = 17;
    ev.flags = 1;
    ev.type = 17;
    bt_memcpy(ev.addr, p + 1, 6);
    bt_hciReqDoneAll(&ev);
}
