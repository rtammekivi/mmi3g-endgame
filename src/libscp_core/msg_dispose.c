#include "scp.h"

typedef struct Disposer {
    int a;
    int (*dispose)(struct Disposer *d, void *data);
} Disposer;

typedef struct DisposeMsg {
    int type;
    void *data;
} DisposeMsg;

typedef struct DisposeOwner {
    int a[7];
    Disposer *disposer;
} DisposeOwner;

void sMsg_Dispose(DisposeOwner *o, DisposeMsg *m) __asm__("FUN_00038400");

void sMsg_Dispose(DisposeOwner *o, DisposeMsg *m)
{
    if (m != NULL && o != NULL) {
        Disposer *d = o->disposer;

        if (d != NULL) {
            switch (m->type) {
            case 0:
                d->dispose(d, m->data);
                break;
            case 1:
                internStarRec_PAL_free(m->data);
                break;
            default:
                return;
            }
            internStarRec_PAL_free(m);
        }
    }
}
