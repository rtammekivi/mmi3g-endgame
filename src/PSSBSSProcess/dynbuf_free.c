/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dynbuf.h"

void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

void dynbuf_free(struct dynbuf *b) __asm__("FUN_081e12c4");

void dynbuf_free(struct dynbuf *b)
{
    if (b->data) {
        internStarRec_PAL_free(b->data);
        b->data = 0;
    }
    b->cap = 0;
    b->len = 0;
    internStarRec_PAL_free(b);
}
