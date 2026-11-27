/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obsrv.h"
#include "obapp.h"

void obex_lock(void) __asm__("FUN_081e63c8");
void obex_unlock(void) __asm__("FUN_081e63e4");
int obex_srvAccept(void *o) __asm__("FUN_081e3534");
int obsrv_secRegister(struct obsrv *p) __asm__("FUN_08224a20");
int obex_srvSecure(struct obsrv *p) __asm__("FUN_08224a84");

int obex_srvSecure(struct obsrv *p)
{
    int ret;
    struct obapp_ent2 *e;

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
    ret = obsrv_secRegister(p);
    if (ret == 0 && p == e->st.owner)
        ret = obex_srvAccept(e);
out:
    obex_unlock();
    return ret;
}
