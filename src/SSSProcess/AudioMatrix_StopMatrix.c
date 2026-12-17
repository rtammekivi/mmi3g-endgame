/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

int StarRec_PAL_ThreadWait(void *thread, void **status);

int AudioMatrix_StopMatrix(struct AmxMatrix *m) __asm__("FUN_080f6cd8");

int AudioMatrix_StopMatrix(struct AmxMatrix *m)
{
    int ret = 0;
    void *status = 0;

    if (m == 0)
        ret = 1;
    else if (StarRec_PAL_MutexWait(m->mutex) != 0)
        ret = 2;
    else {
        if (m->state != 1 || MsgQueue_SendMsg(m->queue, 0, 0) != 0 || StarRec_PAL_ThreadWait(m->thread, &status) != 0)
            ret = 2;
        if (StarRec_PAL_MutexSignal(m->mutex) != 0)
            ret = 2;
    }
    return ret;
}
