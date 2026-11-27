/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obsrv.h"
#include "obapp.h"

void obsrv_secEvent(void *ev) __asm__("FUN_0822563c");
int bt_secAdd(struct obsrv_sec *s) __asm__("FUN_081f0ae8");
int obsrv_secRegister(struct obsrv *p) __asm__("FUN_08224a20");

int obsrv_secRegister(struct obsrv *p)
{
    struct obapp_ent2 *e = &obapp_pool2.e[p->f0d];
    int r;

    p->sec.cb = obsrv_secEvent;
    if (e->f520 & 8)
        p->sec.fc = e->f20c;
    p->sec.ctx = p;
    p->sec.f14 = 0;
    r = bt_secAdd(&p->sec);
    if (r != 0 && r != 2)
        r = 20;
    return r;
}
