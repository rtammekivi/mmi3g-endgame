/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btmgr.h"

struct btmgr_devEntry {
    char addr[18];
    unsigned char b18;
    unsigned char b19;
};

char *bt_addr2str(const void *addr, char *buf) __asm__("FUN_081e98cc");

int btmgr_devList(struct btmgr_devEntry *out) __asm__("FUN_08202afc");

static inline int collect(struct btmgr_dev **const list)
{
    int n = 0;
    int i;

    for (i = 0; i <= 6; i++) {
        if (btmgr.dev[i].owner != 0)
            list[n++] = &btmgr.dev[i];
    }
    return n;
}

int btmgr_devList(struct btmgr_devEntry *out)
{
    struct btmgr_dev *list[7];
    int n = 0;
    int i;

    list[0] = 0;
    n = collect(list);
    for (i = 0; i < n; i++) {
        out->b19 = list[i]->b43;
        out->b18 = list[i]->b42;
        bt_addr2str(list[i]->addr, out->addr);
        out++;
    }
    return n;
}
