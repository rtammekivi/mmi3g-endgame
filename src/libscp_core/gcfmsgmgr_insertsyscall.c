#include "scp.h"

typedef struct SysItem {
    int a0;
    int a4;
    int a8;
    int a12;
} SysItem;

typedef struct SysQueue {
    unsigned int size;
    SysItem *items;
    int a8;
    StarRec_PAL_Sema sema;
    unsigned int tail;
    int a20;
    unsigned int count;
    StarRec_PAL_Mutex mutex;
} SysQueue;

int GCFMsgMgr_InsertSysCall(SysQueue *q, int a, int b, int c)
{
    int ret = 0;
    unsigned int i;

    if (q == NULL) {
        ret = 2;
    } else if (a == 0) {
        ret = 2;
    } else if (c == 0) {
        ret = 2;
    } else if (StarRec_PAL_MutexWait(q->mutex) != 0) {
        ret = 1;
    } else {
        if (q->count < q->size) {
            i = q->tail;
            q->items[i].a4 = b;
            q->items[i].a8 = c;
            q->items[i].a0 = a;
            q->items[i].a12 = 1;
            if (StarRec_PAL_SemaSignal(q->sema) != 0) {
                q->items[i].a4 = 0;
                q->items[i].a0 = 0;
                q->items[i].a8 = 0;
                q->items[i].a12 = 0;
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
