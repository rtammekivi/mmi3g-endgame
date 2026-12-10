#include "scp.h"

typedef struct CloseOwner {
    int a[15];
    StarRec_PAL_Mutex mutex;
} CloseOwner;

const char closeConnection[] __attribute__((visibility("hidden"))) = "CLOSE_CONNECTION";

int starRec_PAL_PosixQueuesGetMaxMessageSize(void *q, unsigned int *size);
int starRec_PAL_PosixQueuesSend(void *q, int prio, const char *data, unsigned int len);
int sQueue_SendClose(CloseOwner *o, void *q) __asm__("FUN_000398f0");

int sQueue_SendClose(CloseOwner *o, void *q)
{
    int ret = 0;
    unsigned int max = 0;

    if (o == NULL || o->mutex == 0 || q == NULL) {
        return 7;
    }
    ret = starRec_PAL_PosixQueuesGetMaxMessageSize(q, &max);
    if (ret == 0) {
        if (StarRec_PAL_MutexWait(o->mutex) != 0) {
            ret = 7;
        }
        if (max >= StarRec_PAL_strlen(closeConnection) + 1) {
            ret = starRec_PAL_PosixQueuesSend(q, 4, closeConnection, StarRec_PAL_strlen(closeConnection) + 1);
        }
        if (StarRec_PAL_MutexSignal(o->mutex) != 0) {
            ret = 7;
        }
    }
    return ret;
}
