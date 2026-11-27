/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "opp.h"

void opp_connEvent(void *ev) __asm__("FUN_081de858");
int opp_connCreate(int *handle, void (*cb)(void *ev), unsigned idx) __asm__("FUN_0820fea4");
int opp_register(int handle) __asm__("FUN_0820ff10");

int opp_init(void *cfg) __asm__("FUN_081de58c");

int opp_init(void *cfg)
{
    int ret = 0;
    unsigned i;

    if (cfg == 0)
        return 3;
    opp_config = cfg;
    opp_slotReset(&opp_slot[0]);
    for (i = 0; i < 1; i++) {
        opp_conns[i].state = 0;
        opp_conns[i].handle = 0;
        opp_conns[i].f28 = 1;
        if (opp_connCreate(&opp_conns[i].handle, opp_connEvent, i) != 0)
            ret = 5;
    }
    if (ret != 0)
        return ret;
    if (opp_register(opp_conns[0].handle) != 0)
        ret = 5;
    if (ret == 0)
        opp_active = 1;
    return ret;
}
