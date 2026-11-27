/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btdev.h"

extern unsigned char hist_table[20][32] __asm__("d_083bc9f4");
extern unsigned hist_count __asm__("d_083b6e88");

void *StarRec_PAL_memmove(void *d, const void *s, int n) __asm__("FUN_08049340");
int hist_find(const unsigned char *addr, unsigned *idx) __asm__("FUN_081e179c");
const char *bt_addrToString(const unsigned char *addr, char *buf) __asm__("FUN_081e98cc");

int hist_remove(const unsigned char *addr) __asm__("FUN_081e180c");

int hist_remove(const unsigned char *addr)
{
    int ret = 1;
    char buf[20];
    unsigned idx;

    if (hist_find(addr, &idx)) {
        hist_count--;
        ret = 0;
        if (idx < hist_count)
            StarRec_PAL_memmove(hist_table[idx], hist_table[idx + 1], (hist_count - idx) * 32);
        idx = bt_devFind(bt_addrToString(addr, buf));
        if (idx == 40)
            ret = 1;
        else {
            bt_devs[idx].state = 0;
            bt_devs[idx].f120 = 0;
            bt_devs[idx].f124 = 0;
            bt_devs[idx].f128 = 0;
            bt_devNotify((void *)idx);
        }
        if (db_save() == 0)
            ret = 1;
    }
    return ret;
}
