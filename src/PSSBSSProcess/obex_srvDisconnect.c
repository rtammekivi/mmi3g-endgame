/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obsrv.h"
#include "obapp.h"

void obex_lock(void) __asm__("FUN_081e63c8");
void obex_unlock(void) __asm__("FUN_081e63e4");
int obex_putU32(void *o, unsigned char id, unsigned val) __asm__("FUN_081e3e84");
int obapp_srvNext(struct obapp_ent2 *e, int *len) __asm__("FUN_08224580");
void obex_resetF124(void *o) __asm__("FUN_081e3d90");
int obsrv_secRegister(struct obsrv *p) __asm__("FUN_08224a20");
int obex_srvRequest(void *o, unsigned char op, int body, int more) __asm__("FUN_081e32a8");
int obex_srvDisconnect(struct obsrv *p) __asm__("FUN_08224fc0");

int obex_srvDisconnect(struct obsrv *p)
{
    int ret;
    struct obapp_ent2 *e;
    struct obapp_srvst *st;
    struct obsrv_hs *hs;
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
    st = &e->st;
    if (st->owner != 0) {
        ret = 11;
        goto out;
    }
    hs = &p->hs;
    if (hs->cid != -1)
        obex_putU32(e, 0xcb, hs->cid);
    e->st.mode = 2;
    if (obapp_srvNext(e, &len) == 0) {
        obex_resetF124(e);
        ret = 1;
    } else {
        ret = obsrv_secRegister(p);
        if (ret == 0)
            ret = obex_srvRequest(e, 1, 0, 0);
        if (ret == 2) {
            st->owner = p;
            e->f520 &= 0xf9;
            hs->cid = -1;
        } else
            e->st.mode = 0;
    }
out:
    obex_unlock();
    return ret;
}
