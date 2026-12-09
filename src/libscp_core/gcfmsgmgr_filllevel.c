#include "scp.h"

typedef struct GCFMsgMgr {
    int a0[6];
    int fillLevel;
    StarRec_PAL_Mutex mutex;
} GCFMsgMgr;

int GCFMsgMgr_GetFillLevel(GCFMsgMgr *mgr, int *level)
{
    int ret = 0;

    if (mgr == NULL) {
        ret = 2;
    } else if (level == NULL) {
        ret = 2;
    } else if (StarRec_PAL_MutexWait(mgr->mutex) != 0) {
        ret = 1;
    } else {
        *level = mgr->fillLevel;
        if (StarRec_PAL_MutexSignal(mgr->mutex) != 0) {
            ret = 1;
        }
    }
    return ret;
}
