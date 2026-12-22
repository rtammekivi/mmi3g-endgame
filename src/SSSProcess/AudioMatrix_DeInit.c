/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

int sAmx_FlushQueue(struct AmxMatrix *m, void *q) __asm__("FUN_080f330c");
int StarRec_PAL_ThreadDeInit(void **thread);
int StarRec_PAL_SemaDeInit(void **sema);
int StarRec_PAL_MutexDeInit(void **mutex);
int MsgQueue_DeInit(struct MsgQueue **q);
void MemMgr_Shutdown(void *mm);
void internStarRec_PAL_free(void *p);

int AudioMatrix_DeInit(struct AmxMatrix **pm) __asm__("FUN_080f7938");

int AudioMatrix_DeInit(struct AmxMatrix **pm)
{
    int ret = 1;

    if (pm != 0 && *pm != 0) {
        ret = 2;
        if (StarRec_PAL_MutexWait((*pm)->mutex) == 0 && (*pm)->state == 0 && (*pm)->inputs == 0 &&
            (*pm)->outputs == 0 && (*pm)->exoutputs == 0 && StarRec_PAL_ThreadDeInit(&(*pm)->thread) == 0) {
            ret = sAmx_FlushQueue(*pm, (*pm)->queue);
            if (ret == 0) {
                if (MsgQueue_DeInit(&(*pm)->queue) != 0 || StarRec_PAL_SemaDeInit(&(*pm)->sema44) != 0 ||
                    StarRec_PAL_SemaDeInit(&(*pm)->sema48) != 0 || StarRec_PAL_SemaDeInit(&(*pm)->sema) != 0)
                    ret = 2;
                else {
                    MemMgr_Shutdown((*pm)->memmgr);
                    if (StarRec_PAL_MutexDeInit(&(*pm)->mutex) != 0)
                        ret = 2;
                    else {
                        internStarRec_PAL_free(*pm);
                        *pm = 0;
                    }
                }
            }
        }
    }
    return ret;
}
