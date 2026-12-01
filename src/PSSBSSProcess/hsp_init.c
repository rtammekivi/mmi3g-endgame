/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "hsp.h"

void hsp_connEvent(void *ev) __asm__("FUN_081de1a8");
int hsp_connCreate(int *handle, void (*cb)(void *ev), unsigned idx) __asm__("FUN_0820d648");
int hsp_register(int handle) __asm__("FUN_0820d8c4");

int hsp_init(void *cfg) __asm__("FUN_081ddb80");

int hsp_init(void *cfg)
{
    int ret = 0;
    unsigned i;

    if (cfg == 0)
        return 3;
    hsp_config = cfg;
    hsp_slotReset(&hsp_slot[0]);
    for (i = 0; i < 2; i++) {
        hsp_conns[i].state = 0;
        hsp_conns[i].handle = 0;
        hsp_conns[i].f28 = 1;
        if (hsp_connCreate(&hsp_conns[i].handle, hsp_connEvent, i) != 0)
            ret = 5;
    }
    if (ret != 0)
        return ret;
    if (hsp_register(hsp_conns[0].handle) != 0)
        ret = 5;
    if (ret == 0)
        {
            register int one __asm__("r2") = 1;
            hsp_active = one;
        }
    return ret;
}
