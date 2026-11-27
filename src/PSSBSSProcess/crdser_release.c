/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "crdser.h"

void crdser_release(struct crdser *s) __asm__("FUN_082125f4");

void crdser_release(struct crdser *s)
{
    struct btport_ev ev;
    int r;

    r = crdser_lnkRelease(s, s->dev, 19, 0);
    if (r == 0) {
        ev.code = 6;
        ev.reason = 22;
        ev.port = (struct btport *)s;
        ev.link = (int)s->dev;
        ev.status = r;
        s->dev = 0;
        crdser_event(&ev);
    }
}
