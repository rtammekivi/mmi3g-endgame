/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obapp.h"
#include "obsrv.h"

void obex_lock(void) __asm__("FUN_081e63c8");
void obex_unlock(void) __asm__("FUN_081e63e4");
int obex_stop(void *o) __asm__("FUN_081e323c");

int obapp_srvRemove(struct obsrv *p) __asm__("FUN_08223900");

int obapp_srvRemove(struct obsrv *p)
{
    int ret = 18;
    struct obapp_ent2 *e;
    unsigned int i;
    register struct obsrv *q __asm__("r1");

    obex_lock();
    if (p != 0) {
        ret = 0;
        if (obapp_pool2.init != 1)
            goto out;
        e = &obapp_pool2.e[p->f0d];
        i = p->type;
        if (i > 6 || p->f0d != 0 || (q = e->h[i]) != p)
            ret = 18;
        else {
            ret = 11;
            if (p->hs.f24 == 0) {
                e->h[i] = 0;
                ret = 0;
                if (--e->used == 0) {
                    obapp_pool2.n--;
                    ret = obex_stop(e);
                }
            }
        }
    }
out:
    obex_unlock();
    return ret;
}
