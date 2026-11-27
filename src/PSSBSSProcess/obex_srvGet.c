/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obsrv.h"
#include "obapp.h"

struct obapp_get {
    unsigned short *name;
    unsigned char op;
    int f8;
};

void obex_lock(void) __asm__("FUN_081e63c8");
void obex_unlock(void) __asm__("FUN_081e63e4");
int obex_putU32(void *o, unsigned char id, unsigned val) __asm__("FUN_081e3e84");
int obex_put(void *o, unsigned char id, void *data, unsigned short len) __asm__("FUN_081e3fe8");
unsigned short obapp_ustrsize(const unsigned short *s) __asm__("FUN_082239b0");
int obapp_srvNext(struct obapp_ent2 *e, void *buf) __asm__("FUN_08224580");
void obex_resetF124(void *o) __asm__("FUN_081e3d90");
int obsrv_secRegister(struct obsrv *p) __asm__("FUN_08224a20");
int obex_srvRequest(void *o, unsigned char op, unsigned char fin, int f) __asm__("FUN_081e32a8");
int obex_srvGet(struct obsrv *p, struct obapp_get *r) __asm__("FUN_08224b1c");

int obex_srvGet(struct obsrv *p, struct obapp_get *r)
{
    int ret;
    struct obapp_ent2 *e;
    unsigned short n;
    int len;

    obex_lock();
    if (p == 0) {
        ret = 18;
        goto out;
    }
    e = &obapp_pool2.e[p->f0d];
    if (p->type >= 7 || p->f0d != 0 || r == 0 || e->h[p->type] != p) {
        ret = 18;
        goto out;
    }
    if (e->st.owner != 0) {
        ret = 11;
        goto out;
    }
    if (p->hs.cid != -1)
        obex_putU32(e, 0xcb, p->hs.cid);
    if (r->name != 0) {
        n = obapp_ustrsize(r->name) + 2;
        if (n < 3)
            obex_put(e, 1, 0, 0);
        else
            obex_put(e, 1, r->name, n);
    } else if (r->f8 != 0)
        obex_put(e, 1, 0, 0);
    e->st.mode = 6;
    if (obapp_srvNext(e, &len) == 0) {
        obex_resetF124(e);
        ret = 1;
    } else {
        ret = obsrv_secRegister(p);
        if (ret == 0)
            ret = obex_srvRequest(e, 5, r->op, 0);
        if (ret == 2) {
            e->st.owner = p;
            e->f520 &= 0xf9;
        } else
            e->st.mode = 0;
    }
out:
    obex_unlock();
    return ret;
}
