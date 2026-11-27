/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_histKey {
    unsigned char addr[8];
    int type;
    unsigned char key[16];
    unsigned char keyType;
    char pad1d[3];
};

struct bt_lnk *bt_lnkByAddr(unsigned char *addr) __asm__("FUN_081edfe8");
void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
int bt_histStore(struct bt_histKey *e) __asm__("FUN_081f0d90");

void bt_hciKeyNotify(unsigned char len, unsigned char *p) __asm__("FUN_081f2d70");

void bt_hciKeyNotify(unsigned char len, unsigned char *p)
{
    struct bt_histKey h;
    struct bt_lnk *l = bt_lnkByAddr(p);
    int err;

    if (l == 0)
        return;
    l->f79 = 8;
    err = 0;
    if (l->f7c) {
        memcpy(h.addr, l->addr, 6);
        bt_memcpy(h.key, p + 6, 16);
        if (len > 22)
            h.keyType = p[22];
        if (l->f7c == 2) {
            h.type = 1;
            l->f7a = 2;
        } else {
            h.type = err;
            l->f7a = err;
        }
        err = bt_histStore(&h);
    }
    if (bt_glob.f170 == 0)
        return;
    bt_glob.req = l;
    bt_glob.f30 = 44;
    bt_glob.f34 = bt_glob.f170;
    if (err == 0)
        bt_glob.f31 = err;
    else
        bt_glob.f31 = 0xf0;
    ((struct bt_reg *)bt_glob.f170)->cb(&bt_glob.f30);
}
