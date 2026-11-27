/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bthsdev.h"

struct bths_conn {
    int state;
    int handle;
    char addr[20];
    int f28;
};

extern void *bths_config __asm__("d_083b8b90");
extern struct bths_conn bths_conns[4] __asm__("d_083b8bb4");

int bths_connEvent(void *ev, void *ctx) __asm__("FUN_081dd64c");
int btser_create(int *pp, int (*cb)(void *ev, void *ctx), unsigned idx) __asm__("FUN_0820be2c");
int btser_listen(int handle) __asm__("FUN_0820c1ec");

int bths_init(void *cfg) __asm__("FUN_081dd0ec");

int bths_init(void *cfg)
{
    int ret = 0;
    unsigned i;

    if (cfg == 0)
        return 3;
    bths_config = cfg;
    if (bths_active == 1)
        return 0;
    for (i = 0; i < 2; i++)
        bths_slotReset(&bths_slots[i]);
    for (i = 0; i < 4; i++) {
        bths_conns[i].state = 0;
        bths_conns[i].handle = 0;
        bths_conns[i].f28 = 2;
        if (btser_create(&bths_conns[i].handle, bths_connEvent, i) != 0)
            ret = 5;
    }
    if (ret != 0)
        return ret;
    for (i = 0; i < 2; i++)
        if (btser_listen(bths_conns[i].handle) != 0)
            ret = 5;
    if (ret == 0)
        bths_active = 1;
    return ret;
}
