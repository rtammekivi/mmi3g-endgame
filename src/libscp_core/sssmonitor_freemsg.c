#include "scp.h"

typedef struct SSSMsg {
    int type;
    void *text;
    int a8;
    void *data;
    int a16;
} SSSMsg;

typedef struct SSSMonAlloc {
    int a0;
    StarRec_PAL_Mutex mutex;
    int a8;
    void *memA;
    void *memB;
} SSSMonAlloc;

extern SSSMonAlloc *sssMonitor __asm__("d_00059c4c") __attribute__((visibility("hidden")));

int sSSSMonitor_FreeMsg(SSSMsg **pmsg) __asm__("FUN_0001f2d0");

int sSSSMonitor_FreeMsg(SSSMsg **pmsg)
{
    int ret = 0;
    SSSMsg *msg = NULL;
    int rc;
    void *mem;

    if (sssMonitor == NULL) {
        ret = 1;
    } else if (pmsg == NULL || *pmsg == NULL) {
        ret = 2;
    } else {
        msg = *pmsg;
        mem = msg->type == 0 ? sssMonitor->memB : sssMonitor->memA;
        rc = StarRec_PAL_MutexWait(sssMonitor->mutex);
        if (rc != 0) {
            ret = 3;
        } else {
            if (msg->data != NULL) {
                MemMgr_Free__(mem, &msg->data);
            }
            if (msg->text != NULL) {
                MemMgr_Free__(mem, &msg->text);
            }
            MemMgr_Free__(mem, &msg);
            *pmsg = NULL;
            if (StarRec_PAL_MutexSignal(sssMonitor->mutex) != 0) {
                ret = 3;
            }
        }
    }
    return ret;
}
