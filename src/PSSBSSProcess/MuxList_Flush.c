/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "muxchan.h"

void MuxList_Flush(struct MuxList *l) __asm__("FUN_0815d7d8");

void MuxList_Flush(struct MuxList *l)
{
    struct MuxBuf *b;
    struct MuxBuf *p;

    for (b = l->prev; b != (struct MuxBuf *)l; b = p) {
        p = b->prev;
        if (b != 0) {
            p->next = b->next;
            b->next->prev = p;
            b->next = b;
            b->prev = b;
            b->f10 = 3;
            b->len = 0;
            MuxChan_FreeBuf(b);
        } else {
            p->next = b->next;
            b->next->prev = p;
            b->next = b;
            b->prev = b;
        }
    }
}
