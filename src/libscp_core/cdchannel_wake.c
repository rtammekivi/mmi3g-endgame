#include "scp.h"

typedef struct WakeInner {
    int a[2];
    unsigned int ms;
} WakeInner;

typedef struct WakeMid {
    int a;
    WakeInner *inner;
} WakeMid;

typedef struct Wake {
    int a[11];
    int state;
    int a48;
    StarRec_PAL_Sema sema;
    WakeMid *mid;
    int pending;
} Wake;

int sWake_Signal(Wake *w) __asm__("FUN_00016c4c");

int sWake_Signal(Wake *w)
{
    if (w != NULL) {
        StarRec_PAL_msleep(w->mid->inner->ms);
        if (w->state != 1) {
            w->pending = 1;
            StarRec_PAL_SemaSignal(w->sema);
        }
    }
    return 0;
}
