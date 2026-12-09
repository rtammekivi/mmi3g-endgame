#include "src_types.h"

extern int q_flush(void *q) __asm__("FUN_00024cfc");
extern int q_discard(void *q) __asm__("FUN_00024c84");
extern void free16(void *p) __asm__("FUN_000250e8");
extern void free20(void *p) __asm__("FUN_0002598c");
extern void free24(void *p) __asm__("FUN_00025de4");

int src_queue_clear(SRC *h)
{
    int rc = 0x18002;

    if (h != 0) {
        SRCQ *q = &h->q;

        if (q->p16 != 0)
            free16(q->p16);
        if (q->p20 != 0)
            free20(q->p20);
        if (q->p24 != 0)
            free24(q->p24);
        rc = q_flush(q->q12);
    }
    return rc;
}

int StarRec_SRC_flushQueue(SRC *h)
{
    int rc = 0x18002;

    if (h != 0)
        rc = q_flush(h->q.q12);
    return rc;
}

int StarRec_SRC_discardFromQueue(SRC *h)
{
    int rc = 0x18002;

    if (h != 0)
        rc = q_discard(h->q.q12);
    return rc;
}
