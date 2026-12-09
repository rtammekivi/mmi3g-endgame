#include "scp.h"

typedef struct MonMsg {
    int type;
} MonMsg;

typedef struct SSSMonState {
    MsgQueue *queue;
    int a4;
    StarRec_PAL_Mutex mutex;
    int a12[8];
    int pending;
} SSSMonState;

extern SSSMonState *sssMonitor __asm__("d_00059c4c") __attribute__((visibility("hidden")));

int MsgQueue_ReceiveMsg(MsgQueue *q, void **msg);
int sSSSMonitor_Receive(MonMsg **out) __asm__("FUN_0001f12c");

int sSSSMonitor_Receive(MonMsg **out)
{
    int ret = 0;

    if (sssMonitor == NULL) {
        ret = 1;
    } else if (out == NULL) {
        ret = 2;
    } else if (MsgQueue_ReceiveMsg(sssMonitor->queue, (void **)out) != 0) {
        ret = 3;
    } else if (*out != NULL && (*out)->type == 0) {
        if (StarRec_PAL_MutexWait(sssMonitor->mutex) != 0) {
            ret = 3;
        } else {
            sssMonitor->pending--;
            if (StarRec_PAL_MutexSignal(sssMonitor->mutex) != 0) {
                ret = 3;
            }
        }
    }
    return ret;
}
