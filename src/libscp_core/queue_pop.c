#include "scp.h"

typedef struct QItem {
    struct QItem *next;
    void *buf;
    int a8;
    void *payload;
} QItem;

typedef struct QHead {
    QItem *first;
} QHead;

typedef struct Queue {
    int a0;
    unsigned int count;
    int a8;
    QHead *head;
    QItem *freelist;
} Queue;

int sQueue_Pop(Queue *q, void **out) __asm__("FUN_00017534");

int sQueue_Pop(Queue *q, void **out)
{
    int ret = 0;
    QItem *e;

    if (q == NULL || out == NULL || *out != NULL) {
        ret = 1;
    } else if (q->head != NULL) {
        e = q->head->first;
        *out = e->payload;
        internStarRec_PAL_free(e->buf);
        e->buf = NULL;
        if (q->count > 1) {
            q->head->first = e->next;
        } else {
            q->head = NULL;
        }
        e->next = q->freelist;
        q->freelist = e;
        q->count--;
    }
    return ret;
}
