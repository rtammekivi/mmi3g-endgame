/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"
#include "dlist.h"

struct obex_lists {
    int f0;
    struct dl clients;
    struct dl servers;
    struct dl *clientCur;
    struct dl *serverCur;
};

struct obex_rg {
    int state;
    char pad4[0x5bc - 4];
    struct obex_lists l;
};

extern struct obex_rg obex_rg __asm__("d_083d4e54");

int obex_serverUnregister(void *c) __asm__("FUN_081e6610");

int obex_serverRemove(struct obex *o) __asm__("FUN_081e5e3c");

int obex_serverRemove(struct obex *o)
{
    int ok = 1, a = 1, b = 1, c = 1, d = 1, e = 1, f = 1;
    int again = 0;
    struct obex_rg *g = &obex_rg;

    if (g->state != 1)
        return 1;
    do {
        ok = 1;
        a = 1;
        b = 1;
        ok &= obex_serverUnregister(o->f158);
        if (ok && a) {
            if (a && b) {
                struct obex_lists *l;

                dl_unlink((struct dl *)o);
                l = &g->l;
                l->serverCur = &l->servers;
            }
        }
    } while (again);
    return ok && c && d && e && f;
}
