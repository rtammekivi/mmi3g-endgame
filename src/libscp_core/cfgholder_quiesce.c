#include "scp.h"

typedef struct CfgQuiesce {
    int a[14];
    void *x56;
    int a60;
    void *f0;
    void *f4;
    int a8;
    void *f12;
    void *f16;
} CfgQuiesce;

int sCfgX_Stop56(void **h) __asm__("FUN_000311f8");
int sCfgX_Stop68(void **h) __asm__("FUN_00031070");
int sCfgX_Stop64(void **h) __asm__("FUN_0003139c");
int sCfgX_Stop80(void **h) __asm__("FUN_000315d4");
int sCfgX_Stop76(void **h) __asm__("FUN_00031888");
int sCfgHolder_Quiesce(CfgQuiesce *h) __asm__("FUN_0002cd5c");

int sCfgHolder_Quiesce(CfgQuiesce *h)
{
    int ret = 0;

    if (h == NULL) {
        ret = 1;
    } else {
        if (h->x56 != NULL) {
            if (sCfgX_Stop56(&h->x56) != 0) {
                ret = 7;
            }
        }
        if (h->f4 != NULL && ret == 0) {
            if (sCfgX_Stop68(&h->f4) != 0) {
                ret = 7;
            }
        }
        if (h->f0 != NULL && ret == 0) {
            if (sCfgX_Stop64((void **)&h->f0) != 0) {
                ret = 7;
            }
        }
        if (h->f16 != NULL && ret == 0) {
            if (sCfgX_Stop80(&h->f16) != 0) {
                ret = 7;
            }
        }
        if (h->f12 != NULL && ret == 0) {
            if (sCfgX_Stop76(&h->f12) != 0) {
                ret = 7;
            }
        }
    }
    return ret;
}
