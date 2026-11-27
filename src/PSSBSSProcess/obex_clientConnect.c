/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"
#include "obexreg.h"

struct obex_peer {
    unsigned char addr[6];
    char pad6[10];
    int f10;
    unsigned short f14;
    unsigned char f16;
};

int btlink_addrcmp(const void *a, int alen, const void *b, int blen) __asm__("FUN_081d5c4c");
int obex_linkOpen(void *p, struct obex_peer *peer, int a, int *link) __asm__("FUN_081f0514");
int obex_clientSetMode(struct obex_creg *c, unsigned char mode) __asm__("FUN_081e6848");
int obex_clientRelease(struct obex_creg *c) __asm__("FUN_081e6870");
extern const unsigned char obex_anyAddr[] __asm__("d_08386dec");

int obex_clientConnect(struct obex_peer *peer, struct obex_creg *c, void **desc) __asm__("FUN_081e6cc0");

int obex_clientConnect(struct obex_peer *peer, struct obex_creg *c, void **desc)
{
    int ret = 11;
    unsigned char st;

    if (peer == 0 || btlink_addrcmp(peer, 6, obex_anyAddr, 6) != 0)
        return 1;
    st = c->r.state;
    switch (st) {
    case 6:
        if (btlink_addrcmp(peer, 6, (unsigned char *)c->fb4 + 60, 6) != 0)
            ret = 0;
        break;
    case 1:
        c->fd8 = peer->f10;
        c->fdc = peer->f14;
        c->fd4 = peer->f16;
        ret = obex_linkOpen(&c->fb8, peer, 0, &c->fb4);
        if (ret == 2)
            c->r.state = 3;
        else if (ret == 0) {
            ret = obex_clientSetMode(c, 0);
            if (ret != 2) {
                if (ret == 21)
                    ret = 18;
                c->r.state = st;
                obex_clientRelease(c);
            } else
                c->r.state = 4;
        }
        break;
    }
    *desc = &c->r.f88;
    return ret;
}
