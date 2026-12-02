/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "simap.h"

struct simap *simap_create(void) __asm__("FUN_08211334");
int simap_dispatch(void *q) __asm__("FUN_08211884");
int simap_queueAdd(void *q, int (*fn)(void *q)) __asm__("FUN_08225a4c");

static inline struct simap *simap_alloc(void)
{
    unsigned int i;
    struct simap *p = simap_tbl;

    for (i = 0; i < 1; i++, p++) {
        if (p->used == 0) {
            p->used = 1;
            break;
        }
    }
    if (i == 1)
        p = 0;
    return p;
}

struct simap *simap_create(void)
{
    struct simap *p = 0;

    if (simap_enabled != 0) {
        if (simap_count > 0)
            return 0;
        p = simap_alloc();
        if (p != 0) {
            p->handler = (void (*)(void))simap_handler;
            p->prev = 0;
            p->next = 0;
            p->state = 1;
            p->link = 0;
            p->f474 = 0;
            if (simap_queueAdd(p->f10, simap_dispatch) != 0) {
                internStarRec_PAL_free(p);
                p = 0;
            } else
                simap_count++;
        }
    }
    return p;
}
