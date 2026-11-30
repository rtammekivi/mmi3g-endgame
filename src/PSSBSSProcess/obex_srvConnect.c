/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obsrv.h"
#include "obapp.h"

struct obapp_lsnq {
    struct dl dl;
    void (*cb)(unsigned char *ev);
    unsigned char type;
    char pad0d[0x18 - 0xd];
    unsigned short f18;
    char pad1a[2];
    unsigned char *peer;
};

extern struct {
    char pad0[0x1c];
    struct obapp_lsnq q;
} obapp_lsn __asm__("d_083d65ec");
extern struct obapp_lsnq obapp_lsnQ __asm__("d_083d6608");
extern unsigned char obapp_lsnType __asm__("d_083d6614");
extern unsigned short obapp_lsnF18 __asm__("d_083d6620");
extern struct {
    struct obsrv_conn conn;
    struct obsrv *srv;
} obapp_lsnConn __asm__("d_083d662c");
extern unsigned short obapp_lsnTlen __asm__("d_083d6644");
extern unsigned char obapp_lsnF1a __asm__("d_083d6646");

void obex_lock(void) __asm__("FUN_081e63c8");
void obex_unlock(void) __asm__("FUN_081e63e4");
void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
int obex_aclListen(struct obapp_lsnq *q) __asm__("FUN_081efb00");
void obapp_lsnEvent(unsigned char *ev) __asm__("FUN_0822417c");
int obex_srvBind(void *sreg, struct obapp_ent2 *e, struct obsrv_conn *c) __asm__("FUN_081e62d8");

int obex_srvConnect(struct obsrv *p, struct obsrv_conn *c) __asm__("FUN_08223a84");

int obex_srvConnect(struct obsrv *p, struct obsrv_conn *c)
{
    int ret = 18;
    unsigned char nz = 0;
    int lsn;
    struct obapp_ent2 *e;
    unsigned char i;

    obex_lock();
    if (p == 0)
        goto out;
    e = &obapp_pool2.e[p->f0d];
    if (p->type >= 7 || p->f0d != 0 || c == 0 || e->h[p->type] != p) {
        ret = 18;
        goto out;
    }
    ret = 11;
    if (e->st.owner != 0)
        goto out;
    if (e->f520 & 1) {
        ret = 0;
        p->hs.f24 = 2;
        goto out;
    }
    for (i = 0; i < 6; i++)
        if (c->addr[i] != 0) {
            nz = 1;
            break;
        }
    lsn = c->op == 4;
    if ((nz ^ 1) & lsn && p->hs.f24 != 1) {
        obapp_lsn.q.cb = obapp_lsnEvent;
        obapp_lsnType = 8;
        obapp_lsnF18 = 1;
        obapp_lsnConn.conn.op = c->op;
        obapp_lsnConn.conn.target = c->target;
        obapp_lsnTlen = c->tlen;
        obapp_lsnF1a = c->f1a;
        obapp_lsnConn.srv = p;
        ret = obex_aclListen(&obapp_lsnQ);
        if (ret == 2) {
            p->hs.f24 = 1;
            goto out;
        }
        if (ret != 0)
            goto out;
        bt_memcpy(c->addr, obapp_lsn.q.peer + 10, 6);
    }
    ret = obex_srvBind((unsigned char *)e + 0x158, e, c);
    if (ret == 0) {
        e->st.mode = 0;
        p->hs.f24 = 2;
        e->f520 |= 9;
    } else if (ret == 2) {
        p->hs.f24 = 1;
        e->st.owner = p;
        e->f520 |= 8;
    }
out:
    obex_unlock();
    return ret;
}
