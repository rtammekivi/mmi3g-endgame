#include "scp.h"

typedef struct SSSMonDe {
    MsgQueue *queue;
    StarRec_PAL_Mutex mutexA;
    StarRec_PAL_Mutex mutexB;
    void *memA;
    void *memB;
    int cfg;
    int a24[9];
    int sssCfg;
} SSSMonDe;

extern SSSMonDe *sssMonitor __asm__("d_00059c4c") __attribute__((visibility("hidden")));

int MsgQueue_GetStatus(MsgQueue *q, int *status);
int MsgQueue_ReceiveMsg(MsgQueue *q, void **msg);
int ConfigMgr_DeInit(int *cfg);
int SSSConfigMgr_Free(int *cfg);
int sSSSMonitor_FreeMsg(void **msg) __asm__("FUN_0001f2d0");

int SSSMonitor_DeInit(void)
{
    int ret = 0;
    int status[3];
    int i;
    void *msg = NULL;

    if (sssMonitor == NULL) {
        ret = 1;
    } else {
        if (sssMonitor->queue != NULL) {
            if (MsgQueue_GetStatus(sssMonitor->queue, status) != 0) {
                ret = 3;
            } else {
                for (i = 0; i < status[0]; i++) {
                    if (MsgQueue_ReceiveMsg(sssMonitor->queue, &msg) != 0) {
                        ret = 3;
                    } else if (msg != NULL && sSSSMonitor_FreeMsg(&msg) != 0) {
                        ret = 3;
                    }
                }
            }
            if (MsgQueue_DeInit(&sssMonitor->queue) != 0) {
                ret = 3;
            }
        }
        if (sssMonitor->mutexA != NULL && StarRec_PAL_MutexDeInit(&sssMonitor->mutexA) != 0) {
            ret = 3;
        }
        if (sssMonitor->mutexB != NULL && StarRec_PAL_MutexDeInit(&sssMonitor->mutexB) != 0) {
            ret = 3;
        }
        if (sssMonitor->cfg != 0 && ConfigMgr_DeInit(&sssMonitor->cfg) != 0) {
            ret = 3;
        }
        if (sssMonitor->sssCfg != 0 && SSSConfigMgr_Free(&sssMonitor->sssCfg) != 0) {
            ret = 3;
        }
        MemMgr_Shutdown(sssMonitor->memA);
        MemMgr_Shutdown(sssMonitor->memB);
        internStarRec_PAL_free(sssMonitor);
        sssMonitor = NULL;
    }
    return ret;
}
