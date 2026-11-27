/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btser.h"

void btser_release(struct btser *s) __asm__("FUN_0820c370");

void btser_release(struct btser *s)
{
    struct btport_ev ev;
    int r;

    r = btser_lnkRelease(s, s->dev, 19, 0);
    if (r == 0) {
        ev.code = 6;
        ev.reason = 22;
        ev.port = (struct btport *)s;
        ev.link = (int)s->dev;
        ev.status = r;
        s->dev = 0;
        btser_event(&ev);
    }
}
