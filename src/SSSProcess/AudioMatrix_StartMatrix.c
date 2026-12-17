/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

int StarRec_PAL_ThreadCreate(void *thread, void *(*fn)(void *), void *arg);
void StarRec_PAL_msleep(int ms);
void *FUN_080f35cc(void *arg);

int AudioMatrix_StartMatrix(struct AmxMatrix *m) __asm__("FUN_080f6c60");

int AudioMatrix_StartMatrix(struct AmxMatrix *m)
{
    int ret = 0;

    if (m == 0)
        ret = 1;
    else if (StarRec_PAL_MutexWait(m->mutex) != 0)
        ret = 2;
    else {
        if (m->state != 0 || StarRec_PAL_ThreadCreate(m->thread, FUN_080f35cc, m) != 0)
            ret = 2;
        else
            while (m->state != 1)
                StarRec_PAL_msleep(10);
        if (StarRec_PAL_MutexSignal(m->mutex) != 0)
            ret = 2;
    }
    return ret;
}
