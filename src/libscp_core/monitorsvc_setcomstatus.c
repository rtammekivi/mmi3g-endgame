#include "scp.h"

typedef struct MonitorSvc {
    void *disp;
    int a[7];
    int comStatus;
    int a36[2];
    StarRec_PAL_Mutex mutex;
} MonitorSvc;

int CDispatcher_SendError2Router(void *d, const char *text);
int sMonitorSvc_SetComStatus(MonitorSvc *m, int status) __asm__("FUN_00018b84");

int sMonitorSvc_SetComStatus(MonitorSvc *m, int status)
{
    int ret = 0;

    if (m == NULL) {
        ret = 1;
    } else if (StarRec_PAL_MutexWait(m->mutex) != 0) {
        CDispatcher_SendError2Router(m->disp, "monitorSvcSetComStatus(): StarRec_PAL_MutexWait() failed.");
        ret = 1;
    } else {
        m->comStatus = status;
        if (StarRec_PAL_MutexSignal(m->mutex) != 0) {
            CDispatcher_SendError2Router(m->disp, "monitorSvcSetComStatus(): StarRec_PAL_MutexSignal() failed.");
            ret = 1;
        }
    }
    return ret;
}
