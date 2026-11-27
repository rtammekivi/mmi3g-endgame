/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btraw.h"

int btraw_destroy(struct btraw **pp) __asm__("FUN_08210594");
struct btraw *btraw_frameOwner(struct btraw_frame *f) __asm__("FUN_082105f8");

int btraw_destroy(struct btraw **pp)
{
    if (pp == 0)
        return 3;
    if ((*pp)->state != 0)
        btraw_disconnect(*pp);
    internStarRec_PAL_free(*pp);
    *pp = 0;
    return 0;
}

void btraw_freeBuf(struct btraw *c)
{
    if (c->buf != 0) {
        internStarRec_PAL_free(c->buf);
        c->buf = 0;
    }
}

struct btraw *btraw_frameOwner(struct btraw_frame *f)
{
    struct btraw *c = f->owner;

    if (f != c->buf) {
        internStarRec_PAL_free(f);
        c = 0;
    }
    return c;
}
