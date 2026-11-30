/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "wbxml.h"

unsigned char wbxml_PopByte(void)
{
    struct wbxml *t = wbxml_g.cur;
    unsigned char c;

    if (t->pos == 12)
        return 0;
    c = t->stack[t->pos];
    t->pos++;
    return c;
}
