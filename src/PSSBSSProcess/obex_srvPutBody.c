/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obsrv.h"
#include "obapp.h"

struct obapp_put {
    unsigned short *name;
    char *type;
    int body;
    int len;
};

void obex_lock(void) __asm__("FUN_081e63c8");
void obex_unlock(void) __asm__("FUN_081e63e4");
int obex_putU32(void *o, unsigned char id, unsigned val) __asm__("FUN_081e3e84");
int obex_put(void *o, unsigned char id, void *data, unsigned short len) __asm__("FUN_081e3fe8");
int obex_putStr(void *o, unsigned char id, const char *s) __asm__("FUN_081e3f14");
unsigned short obapp_ustrsize(const unsigned short *s) __asm__("FUN_082239b0");
unsigned short obapp_strsize(const char *s) __asm__("FUN_082239d0");
int obapp_srvNext(struct obapp_ent2 *e, int *len) __asm__("FUN_08224580");
void obex_resetF124(void *o) __asm__("FUN_081e3d90");
int obsrv_secRegister(struct obsrv *p) __asm__("FUN_08224a20");
int obex_srvSend(void *o, int body, int final) __asm__("FUN_081e33e4");
int obex_srvPutBody(struct obsrv *p, struct obapp_put *r, int final) __asm__("FUN_08224e18");

int obex_srvPutBody(struct obsrv *p, struct obapp_put *r, int final)
{
    int ret;
    struct obapp_ent2 *e;
    unsigned short n;
    int len;
    unsigned char *mode;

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
    if (r->body == 0) {
        ret = 30;
        goto out;
    }
    if (p->hs.cid != -1)
        obex_putU32(e, 0xcb, p->hs.cid);
    if (r->name != 0) {
        n = obapp_ustrsize(r->name) + 2;
        if (n > 2)
            obex_put(e, 1, r->name, n);
        else
            obex_put(e, 1, 0, 0);
    }
    if (r->type != 0) {
        n = obapp_strsize(r->type) + 1;
        if (n > 1)
            obex_putStr(e, 0x42, r->type);
    }
    if (r->body != 0 && r->len != 0)
        obex_putU32(e, 0xc3, r->len);
    e->f524 = r->body;
    mode = &e->st.mode;
    *mode = 3;
    if (obapp_srvNext(e, &len) == 0) {
        obex_resetF124(e);
        ret = 1;
    } else {
        ret = obsrv_secRegister(p);
        if (ret == 0)
            ret = obex_srvSend(e, e->f524, final);
        if (ret == 2) {
            e->st.owner = p;
            e->f520 &= 0xf9;
        } else
            *mode = 0;
    }
out:
    obex_unlock();
    return ret;
}
