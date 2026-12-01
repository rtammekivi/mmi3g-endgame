/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "wbxml.h"

int wbxml_Feed(struct wbxml_arena *m)
{
    int last;
    void *g;

    wbxml_g.cur->flags |= 1;
    g = wbxml_types[wbxml_g.cur->type]->grammar();
    wbxml_g.cur->in = (struct wbxml_in *)m;
    if (wbxml_DecodeTable(g, m->kind) == 0) {
        wbxml_g.cur->flags &= ~1;
        return 0;
    }
    if (!(wbxml_g.sub->flags & 8)) {
        if (m->kind == wbxml_types[wbxml_g.cur->type]->kind && (m->flags & 2))
            last = 1;
        else
            last = 0;
        __asm__ volatile ("" : : "r" (m));
        wbxml_g.cur->ev.type = 1;
        wbxml_g.cur->ev.u.item = m;
        wbxml_g.cur->cb(&wbxml_g.cur->ev);
        if (last) {
            wbxml_g.cur->ev.u.item = wbxml_OutTakeItem();
            wbxml_g.cur->ev.type = 3;
            wbxml_g.cur->cb(&wbxml_g.cur->ev);
            wbxml_g.sub->done = 1;
        }
    }
    wbxml_g.cur->flags &= ~1;
    return 1;
}
