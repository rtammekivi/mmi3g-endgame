/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avct.h"

int bt_l2Respond(unsigned short cid, unsigned char r, int a) __asm__("FUN_08227d8c");
struct avct_chan *avct_find(void *p) __asm__("FUN_0821b5ec");
struct avct_chan *avct_findIdle(void) __asm__("FUN_0821b620");
void avct_l2Event(unsigned short cid, struct avct_ev *e) __asm__("FUN_0821b658");

void avct_l2Event(unsigned short cid, struct avct_ev *e)
{
    struct avct_chan *c = avct_find(e->p);
    struct avct_sm *s;

    if (c != 0) {
        if (e->type == 1) {
            bt_l2Respond(cid, 4, 0);
            return;
        }
        s = &c->sm;
    } else {
        if (e->type != 1)
            return;
        c = avct_findIdle();
        if (c != 0) {
            s = &c->sm;
            s->f0 = cid;
        } else {
            bt_l2Respond(cid, 4, 0);
            return;
        }
    }
    avct.h[s->state](s, e);
}
