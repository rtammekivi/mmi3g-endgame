#include "scp.h"

typedef struct MQInner {
    int a[14];
    StarRec_PAL_Mutex m56;
    StarRec_PAL_Mutex m60;
} MQInner;

typedef struct MQHandle {
    int f0;
    int f4;
    int f8;
    int f12;
    int f16;
    int f20;
    int f24;
    MQInner *inner;
} MQHandle;

int starRec_PAL_PosixQueuesDeInitImplementation(void);

int IPC_Com_DeInit_MQUEUE_QNX(MQHandle **h)
{
    int ret = 0;
    int rc;

    if (h == NULL) {
        ret = 4;
    } else if (*h == NULL) {
        ret = 4;
    } else {
        if ((*h)->inner->m56 != NULL) {
            StarRec_PAL_MutexDeInit(&(*h)->inner->m56);
        }
        if ((*h)->inner->m60 != NULL) {
            StarRec_PAL_MutexDeInit(&(*h)->inner->m60);
        }
        (*h)->f4 = 0;
        (*h)->f0 = 0;
        (*h)->f16 = 0;
        (*h)->f20 = 0;
        (*h)->f12 = 0;
        (*h)->f8 = 0;
        (*h)->f24 = 0;
        (*h)->inner = NULL;
        internStarRec_PAL_free(*h);
        *h = NULL;
        rc = starRec_PAL_PosixQueuesDeInitImplementation();
        if (rc != 0) {
            ret = 7;
        }
    }
    return ret;
}
