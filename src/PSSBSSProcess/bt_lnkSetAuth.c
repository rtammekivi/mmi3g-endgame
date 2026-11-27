/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_histInfo {
    unsigned char addr[8];
    int f8;
    char padc[0x14];
};

int bt_histLookup(const unsigned char *addr, struct bt_histInfo *out) __asm__("FUN_081f0de8");
int bt_histStore(struct bt_histInfo *e) __asm__("FUN_081f0d90");
void FUN_081f321c(struct bt_lnk *l);

int bt_lnkSetAuth(struct bt_lnk *l, int a, int b, int c) __asm__("FUN_081f0e10");

int bt_lnkSetAuth(struct bt_lnk *l, int a, int b, int c)
{
    struct bt_histInfo info;
    int ret = 18;

    if (l) {
        if (bt_glob.hciState > 1)
            ret = 22;
        else if (l->used == 3 && l->f7a == 1) {
            ret = 0;
            if (b == 1) {
                ret = 14;
                if (bt_histLookup(l->addr, &info) == 0) {
                    info.f8 = b;
                    ret = bt_histStore(&info) ? 14 : 0;
                }
            }
            if (a == 1) {
                if (c == 1)
                    l->f7a = 3;
                else
                    l->f7a = 2;
            } else
                l->f7a = 0;
            l->f78 |= 2;
            FUN_081f321c(l);
        } else
            ret = 1;
    }
    return ret;
}
