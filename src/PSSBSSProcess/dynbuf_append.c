/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dynbuf.h"

void *internStarRec_PAL_realloc(void *p, unsigned n) __asm__("FUN_080488f8");

unsigned dynbuf_append(struct dynbuf *b, const void *src, unsigned n) __asm__("FUN_081e12f8");

unsigned dynbuf_append(struct dynbuf *b, const void *src, unsigned n)
{
    char *p;

    if (b->len + n > b->cap) {
        p = internStarRec_PAL_realloc(b->data, b->len + n);
        if (p == 0)
            return 0;
        b->data = p;
        b->cap += n;
    }
    StarRec_PAL_memcpy(b->data + b->len, src, n);
    b->len += n;
    return n;
}
