/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpconn.h"

int a2dp_semWait(void *sema, int *running) __asm__("FUN_08206d94");
int a2dp_lock(void *mutex) __asm__("FUN_082038e0");
int a2dp_unlock(void *mutex) __asm__("FUN_0820390c");
int StarRec_PAL_SemaSignal(void *sema) __asm__("FUN_08047e24");

struct a2dp_buf *a2dp_q0Get(struct a2dp_conn *c, int wait) __asm__("FUN_0820899c");

struct a2dp_buf *a2dp_q0Get(struct a2dp_conn *c, int wait)
{
    int fail = 0;
    struct a2dp_buf *buf = 0;

    if (c != 0) {
        if (c->isSink == 1) {
            if (wait == 1 && a2dp_semWait(c->encoder->q0.semB, &c->encoder->running) != 0)
                fail = 1;
            if (fail == 0 && a2dp_lock(c->encoder->q0.lock) == 1) {
                if (c->encoder->q0.list.next == &c->encoder->q0.list)
                    buf = 0;
                else {
                    buf = (struct a2dp_buf *)dl_removeHead(&c->encoder->q0.list);
                    buf->len = 0;
                    c->encoder->n0--;
                    StarRec_PAL_SemaSignal(c->encoder->q0.semA);
                }
                a2dp_unlock(c->encoder->q0.lock);
            }
        } else if (c->isSink == 0) {
            if (wait == 1 && a2dp_semWait(c->decoder->q0.semB, &c->decoder->running) != 0)
                fail = 1;
            if (fail == 0 && a2dp_lock(c->decoder->q0.lock) == 1) {
                if (c->decoder->q0.list.next == &c->decoder->q0.list)
                    buf = 0;
                else {
                    buf = (struct a2dp_buf *)dl_removeHead(&c->decoder->q0.list);
                    buf->len = 0;
                    c->decoder->n0--;
                    StarRec_PAL_SemaSignal(c->decoder->q0.semA);
                }
                a2dp_unlock(c->decoder->q0.lock);
            }
        }
    }
    return buf;
}
