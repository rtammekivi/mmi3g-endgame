#include "scp.h"

typedef struct SysEntry {
    int id;
    void *arg;
    void (*cb)(void *arg, int what);
    int state;
} SysEntry;

typedef struct GCFMsgMgr {
    unsigned int count;
    SysEntry *entries;
    int a8[5];
    StarRec_PAL_Mutex mutex;
} GCFMsgMgr;

int GCFMsgMgr_AbortSysCall(GCFMsgMgr *mgr, int id);

int GCFMsgMgr_AbortSysCall(GCFMsgMgr *mgr, int id)
{
    int ret = 5;
    void (*cb)(void *arg, int what) = NULL;
    void *arg = NULL;
    unsigned int i;

    if (mgr == NULL) {
        ret = 2;
    } else if (id == 0) {
        ret = 2;
    } else if (StarRec_PAL_MutexWait(mgr->mutex) != 0) {
        ret = 1;
    } else {
        for (i = 0; i < mgr->count; i++) {
            SysEntry *e = &mgr->entries[i];

            if (id == e->id && e->state == 1) {
                arg = e->arg;
                i = mgr->count;
                cb = e->cb;
                ret = 0;
                e->state = 2;
            }
        }
        if (StarRec_PAL_MutexSignal(mgr->mutex) != 0) {
            ret = 1;
        }
        if (ret == 0) {
            if (cb == NULL) {
                ret = 1;
            } else {
                cb(arg, 2);
            }
        }
    }
    return ret;
}
