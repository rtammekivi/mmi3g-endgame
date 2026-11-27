/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btdev.h"

int bt_parseAddr(const char *s, unsigned char *addr) __asm__("FUN_082022e4");
int hist_find(const unsigned char *addr, unsigned *idx) __asm__("FUN_081e179c");

unsigned bt_devFindNew(unsigned state) __asm__("FUN_081e1920");

unsigned bt_devFindNew(unsigned state)
{
    unsigned i;
    unsigned found = 40;
    unsigned char addr[8];
    unsigned idx;

    for (i = 0; i < bt_devCount && found == 40; i++)
        if (state == bt_devs[i].state && bt_parseAddr(bt_devs[i].addr, addr) == 0) {
            idx = 20;
            if (hist_find(addr, &idx) == 0)
                found = i;
        }
    return found;
}
