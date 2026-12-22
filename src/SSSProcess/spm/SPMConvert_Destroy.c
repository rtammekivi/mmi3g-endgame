/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "callback.h"

struct SPMConvert {
    void *cdispatcher;
    void *spellm;
    int state;
    int error;
    void *doneSema;
    void *abortSema;
    void *abortMutex;
    int abortFlag;
    void *thread;
    void *queue;
    void *lists;
    int tracing;
    void *traceMutex;
    void *tracer;
    void *confMatrix;
    int f60;
    void *f64;
    void *f68;
    void *f72;
    void *f76;
    void *f80;
    void *f84;
    void *f88;
    void *f92;
    int f96;
    int f100;
    int f104;
    int f108;
    char **text;
};

int StarRec_PAL_MutexInit(void **mutex);
int StarRec_PAL_MutexDeInit(void **mutex);
int StarRec_PAL_SemaInit(void **sema, int count);
int StarRec_PAL_SemaDeInit(void **sema);
int StarRec_PAL_ThreadInit(void **thread, const char *name, int priority);
int StarRec_PAL_ThreadCreate(void *thread, int (*run)(struct SPMConvert *conv), struct SPMConvert *conv);
int StarRec_PAL_ThreadWait(void *thread, int *result);
int StarRec_PAL_ThreadDeInit(void **thread);
int MsgQueue_Init(void **queue, int size);
int MsgQueue_DeInit(void **queue);
int dynstring_init(char ***str);
int dynstring_deInit(char ***str);
int Spellm_Init(void **spellm) __asm__("FUN_080d4994");
int Spellm_SetParam(void *spellm, int param, int index, int value) __asm__("FUN_080d45d0");
int Spellm_Deinit(void *spellm) __asm__("FUN_080d4924");
int SPMConvertThread(struct SPMConvert *conv) __asm__("FUN_08078398");
int SPMConvert_Destroy(struct SPMConvert **conv) __asm__("FUN_08077c28");

int SPMConvert_Destroy(struct SPMConvert **conv)
{
    struct SPMMsg *msg = 0;
    struct SPMMsg *exitMsg;
    int failed = 0;
    int result;
    struct SPMConvert *p;

    if (conv == 0 || (p = *conv) == 0)
        return 0;
    if (SPMConvert_GetState(p) == 2) {
        SPMConvert_SetAbortFlag(p, 1);
        SPMConvert_SetAbort(*conv);
    }
    if ((*conv)->thread != 0) {
        exitMsg = SPMMsg_Create(1);
        msg = exitMsg;
        if (MsgQueue_SendMsg(SPMConvert_GetQueue(*conv), exitMsg, 0) != 0) {
            SPMMsg_Free(&msg);
            return 0;
        }
        StarRec_PAL_ThreadWait((*conv)->thread, &result);
        StarRec_PAL_ThreadDeInit(&(*conv)->thread);
    }
    if ((*conv)->doneSema != 0)
        StarRec_PAL_SemaDeInit(&(*conv)->doneSema);
    if ((*conv)->abortSema != 0)
        StarRec_PAL_SemaDeInit(&(*conv)->abortSema);
    if ((*conv)->abortMutex != 0)
        StarRec_PAL_MutexDeInit(&(*conv)->abortMutex);
    if ((*conv)->queue != 0 && MsgQueue_DeInit(&(*conv)->queue) != 0)
        failed = 1;
    if ((*conv)->spellm != 0 && Spellm_Deinit((*conv)->spellm) != 0)
        failed = 1;
    if ((*conv)->text != 0 && dynstring_deInit(&(*conv)->text) != 0)
        failed = 1;
    internStarRec_PAL_free(*conv);
    *conv = 0;
    if (failed == 1)
        return 0;
    return 1;
}
