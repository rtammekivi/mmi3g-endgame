#include "scp.h"

typedef struct SysCallMgr {
    int a0;
    int a4;
    StarRec_PAL_Mutex mutex;
} SysCallMgr;

int sSysCallMgr_NextCallId(SysCallMgr *mgr) __asm__("FUN_00034e04");

int SysCallMgr_GetNextCallId(SysCallMgr *mgr, int *id)
{
    int ret = 0;

    if (mgr == NULL) {
        ret = 2;
    } else if (id == NULL) {
        ret = 2;
    } else if (StarRec_PAL_MutexWait(mgr->mutex) != 0) {
        ret = 1;
    } else {
        *id = sSysCallMgr_NextCallId(mgr);
        if (StarRec_PAL_MutexSignal(mgr->mutex) != 0) {
            ret = 1;
        }
    }
    return ret;
}
