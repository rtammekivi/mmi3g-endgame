#include "scp.h"

typedef struct MsgEntry {
    int a0;
    void *arg;
    void (*cb)(void *arg, int what);
    int state;
} MsgEntry;

typedef struct GCFMsgMgr {
    unsigned int count;
    MsgEntry *entries;
    int a8[5];
    StarRec_PAL_Mutex mutex;
} GCFMsgMgr;

int GCFMsgMgr_DiscardAll(GCFMsgMgr *mgr);

int GCFMsgMgr_DiscardAll(GCFMsgMgr *mgr)
{
    int ret = 0;
    unsigned int i;

    if (mgr == NULL) {
        ret = 2;
    } else if (StarRec_PAL_MutexWait(mgr->mutex) != 0) {
        ret = 1;
    } else {
        for (i = 0; i < mgr->count; i++) {
            MsgEntry *e = &mgr->entries[i];

            if (e->cb != NULL && e->state == 1) {
                e->state = 0;
                e->cb(e->arg, 0);
            }
        }
        if (StarRec_PAL_MutexSignal(mgr->mutex) != 0) {
            ret = 1;
        }
    }
    return ret;
}
