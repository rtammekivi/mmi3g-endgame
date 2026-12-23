#include "scp.h"

struct EvData;

typedef struct EvItem {
    int a0;
    struct EvData *arg;
    void (*cb)(struct EvData *arg, int flag);
    long kind;
} EvItem;

typedef struct EvQueue {
    unsigned int size;
    unsigned int items;
    int a8;
    StarRec_PAL_Sema sema;
    int a16;
    unsigned int head;
    int count;
    StarRec_PAL_Mutex mutex;
    int state;
} EvQueue;

void *sEventMgr_Thread(EvQueue *q) __asm__("FUN_00035e14");

void *sEventMgr_Thread(EvQueue *q)
{
    int stop = 0;
    EvItem *item;
    struct EvData *arg;
    void (*cb)(struct EvData *arg, int flag);
    long kind;
    unsigned int head;

    if (q != NULL) {
        do {
            if (StarRec_PAL_SemaWait(q->sema) != 0) {
                stop = 1;
            } else if (q->state == 1) {
                stop = 1;
            } else if (StarRec_PAL_MutexWait(q->mutex) != 0) {
                stop = 1;
            } else {
                head = q->head;
                item = (EvItem *)(head * 16 + q->items);
                item->a0 = 0;
                arg = item->arg;
                cb = item->cb;
                kind = item->kind;
                item->cb = NULL;
                item->arg = NULL;
                item->kind = 0;
                q->head = (head + 1) % q->size;
                q->count--;
                if (StarRec_PAL_MutexSignal(q->mutex) != 0) {
                    stop = 1;
                }
                if (kind == 1) {
                    if (cb != NULL) {
                        cb(arg, 1);
                    }
                }
            }
        } while (stop == 0);
    }
    return NULL;
}
