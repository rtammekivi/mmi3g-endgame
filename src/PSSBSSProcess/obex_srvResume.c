/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obsrv.h"
#include "obapp.h"

void obex_lock(void) __asm__("FUN_081e63c8");
void obex_unlock(void) __asm__("FUN_081e63e4");
void obex_resetF124(void *o) __asm__("FUN_081e3d90");
void obex_srvSendDone(void *o) __asm__("FUN_081e35d4");
int obapp_srvNext(struct obapp_ent2 *e, int *len) __asm__("FUN_08224580");

int obex_srvResume(struct obsrv *p)
{
    int ret;
    struct obapp_ent2 *e;
    int len;

    obex_lock();
    if (p == 0) {
        ret = 18;
        goto out;
    }
    e = &obapp_pool2.e[p->f0d];
    if (p->type >= 7 || p->f0d != 0 || e->h[p->type] != p) {
        ret = 18;
        goto out;
    }
    if (e->st.owner == p && e->st.state == 2) {
        if (obapp_srvNext(e, &len) != 0)
            goto done;
        obex_resetF124(e);
    }
    ret = 1;
    goto out;
done:
    obex_srvSendDone(e);
    ret = 0;
out:
    obex_unlock();
    return ret;
}
