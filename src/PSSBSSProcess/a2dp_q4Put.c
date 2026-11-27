/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpconn.h"

int a2dp_semWait(void *sema, int *running) __asm__("FUN_08206d94");
int a2dp_lock(void *mutex) __asm__("FUN_082038e0");
int a2dp_unlock(void *mutex) __asm__("FUN_0820390c");
int StarRec_PAL_SemaSignal(void *sema) __asm__("FUN_08047e24");

int a2dp_q4Put(struct a2dp_conn *c, struct dl *buf) __asm__("FUN_08207030");

int a2dp_q4Put(struct a2dp_conn *c, struct dl *buf)
{
    if (c == 0)
        return;
    if (c->isSink == 1) {
        if (a2dp_semWait(c->encoder->q4.semA, &c->encoder->running) != 0)
            return;
        if (a2dp_lock(c->encoder->q4.lock) != 1)
            return;
        dl_insertTail(&c->encoder->q4.list, buf);
        c->encoder->n4++;
        StarRec_PAL_SemaSignal(c->encoder->q4.semB);
        a2dp_unlock(c->encoder->q4.lock);
    } else if (c->isSink == 0) {
        if (a2dp_semWait(c->decoder->q4.semA, &c->decoder->running) != 0)
            return;
        if (a2dp_lock(c->decoder->q4.lock) != 1)
            return;
        dl_insertTail(&c->decoder->q4.list, buf);
        c->decoder->n4++;
        StarRec_PAL_SemaSignal(c->decoder->q4.semB);
        a2dp_unlock(c->decoder->q4.lock);
    }
}
