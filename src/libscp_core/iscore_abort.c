#include "scp.h"

typedef struct ISCoreAbort {
    int a0[3];
    StarRec_PAL_Mutex mutex;
    StarRec_PAL_Thread thread;
    int a20[4];
    int state;
    int f40;
    int f44;
} ISCoreAbort;

int sISCore_Interrupt(ISCoreAbort *c) __asm__("FUN_0002cf0c");
int sISCore_Abort(ISCoreAbort *c) __asm__("FUN_0002cfd8");

int sISCore_Abort(ISCoreAbort *c)
{
    int ret = 0;
    int tmp = 0;

    if (c == NULL) {
        ret = 1;
    } else if (StarRec_PAL_MutexWait(c->mutex) != 0) {
        ret = 7;
    } else {
        if ((unsigned int)(c->state - 1) <= 1) {
            c->f44 = 0;
            if (c->f40 == 0) {
                if (sISCore_Interrupt(c) != 0) {
                    ret = 7;
                }
            }
        }
        if (StarRec_PAL_MutexSignal(c->mutex) != 0) {
            ret = 7;
        } else if (c->thread != NULL) {
            if (StarRec_PAL_ThreadWait(c->thread, (int)&tmp) != 0) {
                ret = 7;
            } else if (StarRec_PAL_ThreadDeInit(&c->thread) != 0) {
                ret = 7;
            } else {
                c->thread = NULL;
            }
        }
    }
    return ret;
}
