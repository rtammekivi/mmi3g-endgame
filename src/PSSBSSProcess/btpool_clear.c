/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btpool.h"
#include "avdt.h"

void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
int btpool_clear(void) __asm__("FUN_08232154");
int avdt_reset(void) __asm__("FUN_08232178");

int btpool_clear(void)
{
    bt_memset(&btpool, 0, 0x1680);
    return 1;
}

int avdt_reset(void)
{
    bt_memset(&avdt, 0, 0x8e8);
    return 1;
}
