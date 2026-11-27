/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"
#include "obexreg.h"

int obex_linkRelease(void *p, int link, int a, int b) __asm__("FUN_081f0674");
void obex_disconnected(struct obex *o, unsigned char reason) __asm__("FUN_081e6208");

int obex_clientRelease(struct obex_creg *c) __asm__("FUN_081e6870");

int obex_clientRelease(struct obex_creg *c)
{
    int lost = c->r.state == 7;
    int ret;

    if (c->fb4 == 0)
        return 0;
    ret = obex_linkRelease(&c->fb8, c->fb4, 19, 0);
    if (ret == 0) {
        c->fb4 = 0;
        if (c->r.state != 1) {
            c->r.state = 1;
            obex_disconnected(c->r.f98, lost);
        }
    }
    return ret;
}
