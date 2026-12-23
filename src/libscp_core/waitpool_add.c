#include "scp.h"

typedef struct Waiter {
    int kind;
    char *arg;
    struct Waiter *next;
} Waiter;

typedef struct WaitPool {
    int a0[10];
    int active;
    StarRec_PAL_Sema sema;
    StarRec_PAL_Mutex mutex;
    Waiter *waiters;
} WaitPool;

typedef struct WaitOwner {
    int a0[4];
    WaitPool *pool;
} WaitOwner;

int sWaitPool_Add(char *arg, WaitOwner *o) __asm__("FUN_000376f4");

static __inline__ void sWaitPool_Push(WaitPool *p, Waiter *w)
{
    Waiter *old;

    if (p == NULL) {
    } else if (p->mutex == NULL || w == NULL) {
    } else if (StarRec_PAL_MutexWait(p->mutex) == 0) {
        old = p->waiters;
        p->waiters = w;
        __asm__("" : "+r" (w));
        w->next = old;
        StarRec_PAL_MutexSignal(p->mutex);
    }
}

int sWaitPool_Add(char *arg, WaitOwner *o)
{
    int ret;
    WaitPool *p;
    Waiter *w;

    ret = arg == NULL || o == NULL;
    if (ret == 0) {
        p = o->pool;
        if (p != NULL && p->active != 0) {
            w = internStarRec_PAL_calloc(1, 12);
            if (w != NULL) {
                w->kind = ret;
                w->arg = arg;
                sWaitPool_Push(p, w);
            }
            if (p->sema != NULL) {
                StarRec_PAL_SemaSignal(p->sema);
            }
        }
    }
}
