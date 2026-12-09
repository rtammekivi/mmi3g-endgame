#include "scp.h"

typedef struct NoteIf {
    int fn[2];
    int (*deliver)(struct NoteIf *s, void *msg);
} NoteIf;

typedef struct NoteTarget {
    int a0;
    int busy;
    NoteIf *iface;
} NoteTarget;

typedef struct NoteRouter {
    int a[2];
    StarRec_PAL_Mutex mutex;
} NoteRouter;

typedef struct NoteOwner {
    int a[6];
    NoteRouter *router;
} NoteOwner;

typedef struct NoteHdr {
    int a0;
    int refs;
} NoteHdr;

int sGCFRouter_CheckIf(void *fn) __asm__("sGCFRouter_CheckIfPub");
int sMemMgr_Release(NoteOwner *o, char *data) __asm__("FUN_00009288");
int sNotify_One(NoteOwner *o, NoteTarget *t, char *msg) __asm__("FUN_00009310");

int sNotify_One(NoteOwner *o, NoteTarget *t, char *msg)
{
    int ret = 0;
    NoteRouter *r;
    NoteHdr *h;

    if (o == NULL) {
        ret = 2;
    } else if (t == NULL) {
        ret = 2;
    } else if (msg == NULL) {
        ret = 2;
    } else if (sGCFRouter_CheckIf(t->iface) != 0) {
        ret = 12;
    } else if (t->busy != 0) {
    } else if ((r = o->router) == NULL) {
        ret = 2;
    } else if (StarRec_PAL_MutexWait(r->mutex) != 0) {
        ret = 12;
    } else {
        h = (NoteHdr *)(msg - 8);
        h->refs++;
        if (StarRec_PAL_MutexSignal(r->mutex) != 0) {
            ret = 12;
        }
        if (ret == 0) {
            if (t->iface->deliver(t->iface, msg) != 0) {
                sMemMgr_Release(o, msg);
                ret = 12;
            }
        }
    }
    return ret;
}
