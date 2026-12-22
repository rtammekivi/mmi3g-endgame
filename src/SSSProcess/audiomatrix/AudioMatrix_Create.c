/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "../audiomatrix.h"

void internStarRec_PAL_free(void *p);
int StarRec_PAL_MutexInit(void **m);
int StarRec_PAL_MutexDeInit(void **m);
int StarRec_PAL_SemaInit(void **s, int count);
int StarRec_PAL_SemaDeInit(void **s);
int StarRec_PAL_ThreadInit(void **thread, const char *name, int prio);
int StarRec_PAL_ThreadDeInit(void **thread);
int MsgQueue_Init(struct MsgQueue **q, int size);
int MsgQueue_DeInit(struct MsgQueue **q);
void *MemMgr_Init(void *pools, int count);
void MemMgr_Shutdown(void *mm);

int AudioMatrix_Create(struct AmxMatrix **pm, struct AmxMode *modes, void *pools, int count,
                       int size) __asm__("FUN_080f627c");

extern char s_081754d8[];

int AudioMatrix_Create(struct AmxMatrix **pm, struct AmxMode *modes, void *pools, int count, int size)
{
    int ret = 0;

    if (pm == 0)
        ret = 1;
    else if (*pm != 0)
        ret = 1;
    else if (modes == 0)
        ret = 1;
    else if (pools == 0)
        ret = 1;
    else if (count == 0)
        ret = 1;
    else if (size == 0)
        ret = 1;
    else {
        *pm = internStarRec_PAL_calloc(1, sizeof(struct AmxMatrix));
        if (*pm == 0)
            ret = 6;
        else if (StarRec_PAL_MutexInit(&(*pm)->mutex) != 0)
            ret = 2;
        else if (StarRec_PAL_SemaInit(&(*pm)->sema44, 0) != 0)
            ret = 2;
        else if (StarRec_PAL_SemaInit(&(*pm)->sema48, 0) != 0)
            ret = 2;
        else if (StarRec_PAL_SemaInit(&(*pm)->sema, 0) != 0)
            ret = 2;
        else if (MsgQueue_Init(&(*pm)->queue, size) != 0)
            ret = 2;
        else if (StarRec_PAL_ThreadInit(&(*pm)->thread, s_081754d8, 3) != 0)
            ret = 2;
        else {
            (*pm)->state = 0;
            (*pm)->f12 = 0;
            (*pm)->modes = modes;
            (*pm)->memmgr = MemMgr_Init(pools, count);
            if ((*pm)->memmgr == 0)
                ret = 2;
        }
        if (ret != 0) {
            if (*pm != 0) {
                if ((*pm)->mutex != 0)
                    StarRec_PAL_MutexDeInit(&(*pm)->mutex);
                if ((*pm)->sema44 != 0)
                    StarRec_PAL_SemaDeInit(&(*pm)->sema44);
                if ((*pm)->sema48 != 0)
                    StarRec_PAL_SemaDeInit(&(*pm)->sema48);
                if ((*pm)->sema != 0)
                    StarRec_PAL_SemaDeInit(&(*pm)->sema);
                if ((*pm)->queue != 0)
                    MsgQueue_DeInit(&(*pm)->queue);
                if ((*pm)->thread != 0)
                    StarRec_PAL_ThreadDeInit(&(*pm)->thread);
                if ((*pm)->memmgr != 0)
                    MemMgr_Shutdown((*pm)->memmgr);
                internStarRec_PAL_free(*pm);
                *pm = 0;
            }
        }
    }
    return ret;
}
