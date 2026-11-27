/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "simap.h"

int simap_lnkRelease(struct simap *p, int link, int reason, int b) __asm__("FUN_081f0674");
int simap_queueInit(void) __asm__("FUN_08225a14");
void simap_event(void *p) __asm__("FUN_0821127c");
int simap_disconnect(struct simap *p) __asm__("FUN_0821129c");
int simap_init(void *cb) __asm__("FUN_082112e8");
int simap_shutdown(void) __asm__("FUN_08211318");

void simap_event(void *p)
{
    if (simap_evCb != 0)
        simap_evCb(p, 0);
}

int simap_disconnect(struct simap *p)
{
    int ret = 0;

    if (simap_lnkRelease(p, p->link, 19, 0) != 0)
        ret = 5;
    else {
        p->state = 1;
        simap_notify(p);
    }
    return ret;
}

int simap_init(void *cb)
{
    if (cb == 0)
        return 3;
    simap_appCb = cb;
    simap_queueInit();
    simap_enabled = 1;
    return 0;
}

int simap_shutdown(void)
{
    simap_enabled = 0;
    return 0;
}
