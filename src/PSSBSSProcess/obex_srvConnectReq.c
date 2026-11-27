/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obsrv.h"
#include "obapp.h"

struct obapp_conn {
    void *target;
    void *who;
    unsigned char tlen;
    unsigned short wlen;
    void *resp;
    void *chal;
};

void obex_lock(void) __asm__("FUN_081e63c8");
void obex_unlock(void) __asm__("FUN_081e63e4");
int obex_putRaw(void *o, unsigned char id, const void *data, unsigned short len) __asm__("FUN_081e3f14");
int obex_authChallenge(void *o, void *chal, unsigned char *nonce) __asm__("FUN_082312fc");
int obex_authResponse(void *o, void *resp, unsigned char *digest) __asm__("FUN_08231168");
int obapp_srvNext(struct obapp_ent2 *e, int *len) __asm__("FUN_08224580");
void obex_resetF124(void *o) __asm__("FUN_081e3d90");
int obsrv_secRegister(struct obsrv *p) __asm__("FUN_08224a20");
int obex_srvRequest(void *o, unsigned char op, int body, int more) __asm__("FUN_081e32a8");
int obex_srvConnectReq(struct obsrv *p, struct obapp_conn *r) __asm__("FUN_082250d8");

int obex_srvConnectReq(struct obsrv *p, struct obapp_conn *r)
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
    if (e->st.owner != 0) {
        ret = 11;
        goto out;
    }
    if (r != 0) {
        if (r->target != 0)
            obex_putRaw(e, 0x46, r->target, r->tlen);
        if (r->who != 0)
            obex_putRaw(e, 0x4a, r->who, r->wlen);
        if (r->chal != 0) {
            if (!(e->f520 & 2)) {
                ret = 18;
                goto out;
            }
            obex_authChallenge(e, r->chal, e->f4d9);
        }
        if (r->resp != 0)
            obex_authResponse(e, r->resp, e->f63d);
    }
    e->st.mode = 1;
    if (obapp_srvNext(e, &len) == 0) {
        obex_resetF124(e);
        ret = 1;
    } else {
        ret = obsrv_secRegister(p);
        if (ret == 0)
            ret = obex_srvRequest(e, 0, 0, 0);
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
