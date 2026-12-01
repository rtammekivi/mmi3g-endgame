/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

extern unsigned char bt_hciState __asm__("d_083d6ee5");

int bt_secOpQueue5(void *cb, int arg) __asm__("FUN_081f37c8");
int bt_secOpQueue(void *cb, int op, int arg) __asm__("FUN_081f3744");

struct bt_authSt {
    unsigned char st;
    char pad1[3];
    int on;
};

int bt_regAuthOn(void *r, int mode) __asm__("FUN_081f0ca0");

int bt_regAuthOn(void *r, int mode)
{
    int ret;
    struct bt_authSt *a;
    struct bt_glob *g;

    if (bt_hciState > 1)
        ret = 22;
    else {
        g = &bt_glob;
        __asm__ volatile ("" : "+r" (g));
        a = (struct bt_authSt *)((char *)g + 0x20d8);
        __asm__ volatile ("" : : "r" (g));
        if (a->st == 2) {
            if (mode == a->on)
                ret = 0;
            else
                ret = bt_secOpQueue5(r, mode);
        } else if (a->st != 0)
            ret = 1;
        else
            ret = bt_secOpQueue(r, 4, mode);
    }
    return ret;
}
