/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");

int bt_getLocalAddr(unsigned char *addr) __asm__("FUN_081f04d4");

int bt_getLocalAddr(unsigned char *addr)
{
    struct bt_glob *g = &bt_glob;

    if (g->hciState != 1) {
        if (g->hciState > 1)
            return 22;
        return 1;
    }
    memcpy(addr, g->f20f4, 6);
    return 0;
}
