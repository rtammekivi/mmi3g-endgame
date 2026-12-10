#include "scp.h"

typedef struct EvItem {
    int a0;
    int a4;
    int a8;
    int a12;
} EvItem;

typedef struct EvQueue {
    unsigned int size;
    EvItem *items;
    int a8;
    StarRec_PAL_Sema sema;
    unsigned int tail;
    int a20;
    unsigned int count;
    StarRec_PAL_Mutex mutex;
} EvQueue;

int GCFMsgMgr_InsertEvent(EvQueue *q, int a, int b)
{
    int ret = 0;
    unsigned int i;
    EvItem *it;

    if (q == NULL) {
        ret = 2;
    } else if (b == 0) {
        ret = 2;
    } else if (StarRec_PAL_MutexWait(q->mutex) != 0) {
        ret = 1;
    } else {
        if (q->count < q->size) {
            i = q->tail;
            q->items[i].a0 = 0;
            q->items[i].a4 = a;
            q->items[i].a8 = b;
            q->items[i].a12 = 1;
            if (StarRec_PAL_SemaSignal(q->sema) != 0) {
                it = &q->items[i];
                it->a4 = 0;
                it->a0 = 0;
                it->a8 = 0;
                it->a12 = 0;
                ret = 1;
            } else {
                q->tail = (i + 1) % q->size;
                q->count++;
            }
        } else {
            ret = 3;
        }
        if (StarRec_PAL_MutexSignal(q->mutex) != 0) {
            ret = 0;
        }
    }
    return ret;
}
