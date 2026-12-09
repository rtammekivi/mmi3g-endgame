#include "scp.h"

typedef struct ConfigMgr {
    StarRec_PAL_Mutex mutex;
    int a4[2];
    int a12;
} ConfigMgr;

int ConfigMgr_DeInit(ConfigMgr **c);

int ConfigMgr_Init(ConfigMgr **c)
{
    int ret = 0;

    if (c == NULL) {
        ret = 1;
    } else if ((*c = internStarRec_PAL_calloc(1, 16)) == NULL) {
        ret = 4;
    } else {
        (*c)->a12 = ret;
        if (StarRec_PAL_MutexInit(&(*c)->mutex) != 0) {
            ret = 3;
        }
        if (ret != 0) {
            ConfigMgr_DeInit(c);
        }
    }
    return ret;
}
