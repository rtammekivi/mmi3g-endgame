/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sppcrd.h"

void sppcrd_connEvent(void *ev) __asm__("FUN_081e05bc");
int sppcrd_connCreate(int *handle, void (*cb)(void *ev), unsigned idx) __asm__("FUN_08211e00");

int sppcrd_init(void *cfg) __asm__("FUN_081dfea4");

int sppcrd_init(void *cfg)
{
    int ret = 0;
    unsigned i;

    if (cfg == 0)
        return 3;
    sppcrd_config = cfg;
    sppcrd_slotReset(&sppcrd_slot[0]);
    for (i = 0; i < 2; i++) {
        sppcrd_conns[i].state = 0;
        sppcrd_conns[i].handle = 0;
        sppcrd_conns[i].f28 = 1;
        if (i != 0 && sppcrd_connCreate(&sppcrd_conns[i].handle, sppcrd_connEvent, i) != 0)
            ret = 5;
    }
    if (ret == 0)
        sppcrd_active = 1;
    sppcrd_f7c = 0;
    return ret;
}
