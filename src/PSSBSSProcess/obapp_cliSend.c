/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obapp.h"

struct obapp_cli {
    unsigned char f0[0xd];
    unsigned char slot;
};

struct obapp_cliReq {
    unsigned char *a;
    unsigned char *b;
    void *p;
    unsigned char c;
};

void obex_lock(void) __asm__("FUN_081e63c8");
void obex_unlock(void) __asm__("FUN_081e63e4");
int obapp_request(struct obapp_cliReq *r) __asm__("FUN_08231670");

int obapp_cliSend(struct obapp_cli *h, void *p, unsigned char c) __asm__("FUN_082239f0");

int obapp_cliSend(struct obapp_cli *h, void *p, unsigned char c)
{
    register int ret __asm__("r9") = 0;
    struct obapp_ent2 *e;
    struct obapp_cliReq r;

    obex_lock();
    if (h == 0 || p == 0)
        goto out;
    e = &obapp_pool2.e[h->slot];
    if (e->f520 & 4) {
        r.a = e->f0 + 0x63d;
        r.b = e->f0 + 0x50e;
        r.p = p;
        r.c = c;
        ret = obapp_request(&r);
    }
out:
    obex_unlock();
    return ret;
}
