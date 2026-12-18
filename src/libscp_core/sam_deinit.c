#include "scp.h"

typedef struct SamCfg {
    int a0[3];
    void *a12;
} SamCfg;

typedef struct Sam {
    StarRec_PAL_Mutex mutex;
    SamCfg *cfg;
    int a8;
    void *config;
    int a16;
    int a20;
    StarRec_PAL_Thread thread;
    int a28;
    StarRec_PAL_Sema sema;
    int state;
    int a40;
    void *a44;
} Sam;

int SSSConfigMgr_Free(void **config);

int SAM_DeInit(Sam **pp)
{
    int ret = 0;
    int status = 0;

    if (pp == NULL) {
        ret = 1;
    } else if (*pp == NULL) {
        ret = 2;
    } else if (StarRec_PAL_MutexWait((*pp)->mutex) != 0) {
        ret = 3;
    } else {
        if ((*pp)->state != 1) {
            ret = 3;
        } else if ((*pp)->thread != NULL) {
            if (StarRec_PAL_ThreadWait((*pp)->thread, (int)&status) != 0) {
                ret = 3;
            } else if (StarRec_PAL_ThreadDeInit(&(*pp)->thread) != 0) {
                ret = 3;
            }
        }
        if (ret == 0 && (*pp)->sema != NULL) {
            if (StarRec_PAL_SemaDeInit(&(*pp)->sema) != 0) {
                ret = 3;
            }
        }
        if (ret == 0 && (*pp)->config != NULL) {
            if (SSSConfigMgr_Free(&(*pp)->config) != 0) {
                ret = 3;
            }
        }
        if (ret == 0 && (*pp)->a44 != NULL && (*pp)->a44 != (*pp)->cfg->a12) {
            internStarRec_PAL_free((*pp)->a44);
            (*pp)->a44 = NULL;
        }
        if (StarRec_PAL_MutexSignal((*pp)->mutex) != 0) {
            ret = 3;
        }
        if (ret == 0) {
            if (StarRec_PAL_MutexDeInit(&(*pp)->mutex) != 0) {
                return 3;
            }
            internStarRec_PAL_free(*pp);
            *pp = NULL;
        }
    }
    return ret;
}
