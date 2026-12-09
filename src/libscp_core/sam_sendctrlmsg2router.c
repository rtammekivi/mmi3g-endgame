#include "scp.h"

typedef struct SAM {
    StarRec_PAL_Mutex mutex;
    int a4;
    GCFRouterIf *router;
    int a12[2];
    void **channel;
    int a24[3];
    int state;
} SAM;

int GCFRouter_RouteCtrlMsg(GCFRouterIf *router, void *channel, void *msg, int flags);

int SAM_SendCtrlMsg2Router(SAM *sam, void *msg)
{
    int ret = 0;

    if (sam == NULL) {
        ret = 1;
    } else if (msg == NULL) {
        ret = 1;
    } else {
        if (StarRec_PAL_MutexWait(sam->mutex) != 0) {
            ret = 3;
        } else {
            if (sam->state == 1 || GCFRouter_RouteCtrlMsg(sam->router, *sam->channel, msg, 256) != 0) {
                ret = 3;
            }
            if (StarRec_PAL_MutexSignal(sam->mutex) != 0) {
                ret = 3;
            }
        }
    }
    return ret;
}
