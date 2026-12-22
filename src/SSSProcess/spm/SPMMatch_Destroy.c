/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "match.h"

struct SPMMsg;
struct SPMResult;
struct Tracer;

struct SPMMatch {
    void *cdispatcher;
    void *handle;
    int state;
    int error;
    void *doneSema;
    void *abortSema;
    void *abortMutex;
    int abort;
    void *thread;
    void *queue;
    int f40;
    int f44;
    void *confMatrix;
    int f52;
    void *uniConv;
    int f60;
    void *wide;
    unsigned wideSize;
    void *lists;
    struct SPMResult *result;
    struct SPMMultiListConfig *config;
    struct SPMMultiList *multiList;
    int tracing;
    void *traceMutex;
    struct Tracer *tracer;
    unsigned *info;
    void *compare;
    int f108;
    int f112;
    int f116;
    char **text;
};

struct SPMMsg *SPMMsg_Create(int type) __asm__("FUN_08081160");
int SPMMsg_Free(struct SPMMsg **msg) __asm__("FUN_080811d4");
int MsgQueue_Init(void **queue, int size);
int MsgQueue_DeInit(void **queue);
int MsgQueue_SendMsg(void *queue, struct SPMMsg *msg, int flags);
int StarRec_PAL_MutexInit(void **mutex);
int StarRec_PAL_MutexDeInit(void **mutex);
int StarRec_PAL_SemaInit(void **sema, int count);
int StarRec_PAL_SemaDeInit(void **sema);
int StarRec_PAL_ThreadInit(void **thread, const char *name, int priority);
int StarRec_PAL_ThreadCreate(void *thread, int (*run)(struct SPMMatch *match), struct SPMMatch *match);
int StarRec_PAL_ThreadWait(void *thread, int *result);
int StarRec_PAL_ThreadDeInit(void **thread);
int dynstring_init(char ***str);
int dynstring_deInit(char ***str);
void *internStarRec_PAL_malloc(unsigned size);
int Spellm_Init(void **spellm) __asm__("FUN_080d4994");
int Spellm_SetParam(void *spellm, int param, int index, int value) __asm__("FUN_080d45d0");
int Spellm_GetParam(void *spellm, int param, unsigned *value) __asm__("FUN_080d4cfc");
int Spellm_Deinit(void *spellm) __asm__("FUN_080d4924");
int StarRecUniConv_Deinit(void **conv);
int SPMMatch_GetState(struct SPMMatch *match) __asm__("FUN_08078e68");
int SPMMatch_SetAbortFlag(struct SPMMatch *match, int flag) __asm__("FUN_08078e50");
int SPMMatch_SetAbort(struct SPMMatch *match) __asm__("FUN_0807d168");
void *SPMMatch_GetQueue(struct SPMMatch *match) __asm__("FUN_0807d1c4");
int SPMMatch_CloseMultiList(struct SPMMatch *match) __asm__("FUN_08080acc");
int SPMResult_Destroy(struct SPMResult **result) __asm__("FUN_08081a90");
int SPMMatchThread(struct SPMMatch *match) __asm__("FUN_0807fa18");
int SPMMatch_Destroy(struct SPMMatch **match) __asm__("FUN_08080bdc");

static inline int VersionInfo_Free(unsigned **info)
{
    int ret = 1;

    if (info == 0 || *info == 0) {
        ret = 0;
    } else {
        internStarRec_PAL_free(*info);
        *info = 0;
    }
    return ret;
}

int SPMMatch_Destroy(struct SPMMatch **match)
{
    struct SPMMsg *msg = 0;
    struct SPMMsg *exitMsg;
    int failed = 0;
    int result;
    struct SPMMatch *p;

    if (match == 0 || (p = *match) == 0)
        return 0;
    if (SPMMatch_GetState(p) == 2) {
        if (SPMMatch_SetAbortFlag(p, 1) != 1)
            failed = 1;
        SPMMatch_SetAbort(*match);
    }
    if ((*match)->thread != 0) {
        exitMsg = SPMMsg_Create(1);
        msg = exitMsg;
        if (MsgQueue_SendMsg(SPMMatch_GetQueue(*match), exitMsg, 0) != 0) {
            SPMMsg_Free(&msg);
            return 0;
        }
        if (StarRec_PAL_ThreadWait((*match)->thread, &result) != 0)
            failed = 1;
        if (StarRec_PAL_ThreadDeInit(&(*match)->thread) != 0)
            failed = 1;
    }
    if ((*match)->doneSema != 0 && StarRec_PAL_SemaDeInit(&(*match)->doneSema) != 0)
        failed = 1;
    if ((*match)->abortSema != 0 && StarRec_PAL_SemaDeInit(&(*match)->abortSema) != 0)
        failed = 1;
    if ((*match)->abortMutex != 0 && StarRec_PAL_MutexDeInit(&(*match)->abortMutex) != 0)
        failed = 1;
    if ((*match)->queue != 0 && MsgQueue_DeInit(&(*match)->queue) != 0)
        failed = 1;
    if ((*match)->multiList != 0 && SPMMatch_CloseMultiList(*match) != 1)
        failed = 1;
    if ((*match)->handle != 0 && Spellm_Deinit((*match)->handle) != 0)
        failed = 1;
    if ((*match)->result != 0) {
        if (SPMResult_Destroy(&(*match)->result) != 1)
            failed = 1;
        (*match)->result = 0;
    }
    if ((*match)->uniConv != 0 && StarRecUniConv_Deinit(&(*match)->uniConv) != 0)
        failed = 1;
    if ((*match)->wide != 0) {
        internStarRec_PAL_free((*match)->wide);
        (*match)->wide = 0;
    }
    if ((*match)->info != 0 && VersionInfo_Free(&(*match)->info) != 1)
        failed = 1;
    if ((*match)->text != 0 && dynstring_deInit(&(*match)->text) != 0)
        failed = 1;
    internStarRec_PAL_free(*match);
    *match = 0;
    if (failed == 1)
        return 0;
    return 1;
}
