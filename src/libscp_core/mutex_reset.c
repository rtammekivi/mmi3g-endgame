#include "scp.h"

typedef struct MRes {
    int a[4];
    int state;
    StarRec_PAL_Mutex mutex;
} MRes;

int sMRes_Reset(MRes *r) __asm__("FUN_00031c38");

int sMRes_Reset(MRes *r)
{
    int ret = 0;

    if (r == NULL) {
        ret = 1;
    } else if (StarRec_PAL_MutexWait(r->mutex) != 0) {
        ret = 7;
    } else {
        if (r->state == 1) {
            r->state = 0;
        }
        if (StarRec_PAL_MutexSignal(r->mutex) != 0) {
            ret = 7;
        }
    }
    return ret;
}
