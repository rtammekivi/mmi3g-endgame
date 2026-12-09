#include "scp.h"

typedef struct CallEntry {
    int id;
    int a4[3];
    int active;
} CallEntry;

typedef struct SysCallMgr {
    unsigned int count;
    int a4;
    StarRec_PAL_Mutex mutex;
    CallEntry *entries;
    void *disp;
} SysCallMgr;

int StarRec_PAL_sprintf(char *buf, const char *format, ...);
int CDispatcher_SendInfo2Router(void *d, const char *text);

int SysCallMgr_AbortAll(SysCallMgr *mgr);

int SysCallMgr_AbortAll(SysCallMgr *mgr)
{
    int ret = 0;
    unsigned int i;
    char text[128];

    if (mgr == NULL) {
        ret = 2;
    } else if (StarRec_PAL_MutexWait(mgr->mutex) != 0) {
        ret = 1;
    } else {
        for (i = 0; i < mgr->count; i++) {
            CallEntry *e = &mgr->entries[i];

            if (e->active != 0) {
                StarRec_PAL_sprintf(text, "SysCallMgr_AbortAll(), reset counter of call id %d.", e->id);
                CDispatcher_SendInfo2Router(mgr->disp, text);
                mgr->entries[i].active = 1;
            }
        }
        if (StarRec_PAL_MutexSignal(mgr->mutex) != 0) {
            ret = 1;
        }
    }
    return ret;
}
