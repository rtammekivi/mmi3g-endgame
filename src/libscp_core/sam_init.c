#include "scp.h"

typedef struct SamCfg {
    int a0;
    int a4[4];
    int a20;
} SamCfg;

typedef struct SamNew {
    StarRec_PAL_Mutex mutex;
    SamCfg *cfg;
    int a8;
    int a12;
    int a16;
    int a20;
    int a24;
    int a28;
    StarRec_PAL_Sema sema;
    int state;
    int a40;
    int a44;
    int a48;
} SamNew;

int SSSConfigMgr_RequestEx(int a, int b, int *out);

int SAM_Init(SamNew **pp, SamCfg *cfg)
{
    int ret = 0;

    if (pp == NULL || cfg == NULL) {
        ret = 1;
    } else {
        *pp = NULL;
        *pp = internStarRec_PAL_calloc(1, 52);
        if (*pp == NULL) {
            ret = 4;
        } else {
            (*pp)->state = 1;
            (*pp)->cfg = cfg;
            (*pp)->a8 = 0;
            (*pp)->a16 = 0;
            (*pp)->a20 = 0;
            (*pp)->a24 = 0;
            (*pp)->a28 = 0;
            (*pp)->a40 = 0;
            (*pp)->a48 = 0;
            if (StarRec_PAL_MutexInit(&(*pp)->mutex) != 0) {
                ret = 3;
            } else if (StarRec_PAL_SemaInit(&(*pp)->sema, 0) != 0) {
                ret = 3;
            } else if (SSSConfigMgr_RequestEx((*pp)->cfg->a0, (*pp)->cfg->a20, &(*pp)->a12) != 0) {
                ret = 3;
            }
            if (ret != 0) {
                if ((*pp)->mutex != NULL) {
                    StarRec_PAL_MutexDeInit(&(*pp)->mutex);
                }
                if ((*pp)->sema != NULL) {
                    StarRec_PAL_SemaDeInit(&(*pp)->sema);
                }
                internStarRec_PAL_free(*pp);
                *pp = NULL;
            }
        }
    }
    return ret;
}
