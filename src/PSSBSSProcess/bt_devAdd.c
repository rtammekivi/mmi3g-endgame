/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btdev.h"

char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
char *StarRec_PAL_strncpy(char *d, const char *s, int n) __asm__("FUN_08048c40");
unsigned bt_devFindNew(unsigned state) __asm__("FUN_081e1920");

int bt_devAdd(const char *addr, void *info, const char *name, unsigned state, struct bt_cod cls, int flag, int replace)
{
    int ret = 1;
    unsigned i;

    if (bt_devCount < 40)
        i = bt_devCount++;
    else {
        i = bt_devFindNew(0);
        if (i == 40 && replace)
            i = bt_devFindNew(1);
        if (i == 40)
            ret = 0;
    }
    if (i < 40 && ret) {
        StarRec_PAL_strcpy(bt_devs[i].addr, addr);
        bt_devs[i].f14 = info;
        StarRec_PAL_strncpy(bt_devs[i].name, name, 0xf9);
        bt_devs[i].name[0xf8] = 0;
        bt_devs[i].state = state;
        bt_devs[i].conns = 0;
        bt_devs[i].cod = cls;
        bt_devs[i].f120 = 0;
        bt_devs[i].f124 = 0;
        bt_devs[i].f12c = flag;
        bt_devs[i].n1 = 0;
        bt_devs[i].list1 = 0;
        bt_devs[i].n2 = 0;
        bt_devs[i].list2 = 0;
        bt_devs[i].f128 = 0;
    }
    return ret;
}
