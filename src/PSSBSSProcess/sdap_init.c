/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sdap.h"

void sdap_connEvent(void *ev) __asm__("FUN_081df560");
int sdap_connCreate(int *handle, void (*cb)(void *ev), unsigned idx) __asm__("FUN_08210498");

int sdap_init(void *cfg) __asm__("FUN_081deaac");

int sdap_init(void *cfg)
{
    int ret = 0;
    unsigned i;
    struct sdap_conn *c;

    if (cfg == 0)
        return 3;
    sdap_config = cfg;
    for (i = 0; i < 2; i++) {
        c = &sdap_conns[i];
        c->fn = 0;
        c->ctx = 0;
        c->handle = 0;
        c->f98 = 0;
        c->state = 0;
        c->fa0[0] = 0;
        c->info = 0;
        c->f4cc = 0;
    }
    for (i = 0; i < 2; i++)
        if (sdap_connCreate(&sdap_conns[i].handle, sdap_connEvent, i) != 0)
            ret = 5;
    if (ret == 0)
        sdap_active = 1;
    return ret;
}
