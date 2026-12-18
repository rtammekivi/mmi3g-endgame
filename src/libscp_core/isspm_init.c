#include "scp.h"

typedef struct SpmComp {
    void *id;
    int handle;
} SpmComp;

typedef struct ISSpm {
    void *core;
    void *disp;
    void *svc;
    SpmComp *comp;
    int a16;
    StarRec_PAL_Mutex mutex;
    int a24;
    int a28;
    int a32;
    int a36;
} ISSpm;

int CDispatcher_SendError2Router(void *d, const char *text);
int CDispatcher_GetSvcCompHandle(void *d, int comp, void *out);
int CDispatcher_AddCallMsgListener(void *d, void *comp, const char *name, const char *params, const char *results,
                                   void *cb, void *arg);
int CDispatcher_AddRespMsgListener(void *d, void *comp, const char *name, void *cb, void *arg);
int sISCore_AddCheckComp(void *core, void *cb, void *arg) __asm__("FUN_0002f880");
int sISCore_AddAbortCheckCb(void *core, void *cb, void *arg) __asm__("FUN_0002f96c");
int sISSpm_CbDummy(void *c) __asm__("FUN_00033028") __attribute__((visibility("hidden")));
int sISSpm_CheckComp(void *c) __asm__("FUN_00032abc") __attribute__((visibility("hidden")));
int sISSpm_AbortCheck(void *c) __asm__("FUN_00032cc4") __attribute__((visibility("hidden")));
int sISSpm_CbGetVersionInfo(void *c) __asm__("FUN_00032da8") __attribute__((visibility("hidden")));
extern const char spmName[] __asm__("d_000534d4") __attribute__((visibility("hidden")));
extern const char spmGetVersionInfo[] __asm__("d_000534c0") __attribute__((visibility("hidden")));

static __inline__ int sISSpm_RegisterToISCore(ISSpm *s)
{
    int ret;

    if (CDispatcher_GetSvcCompHandle(s->disp, s->comp->handle, s) != 0) {
        ret = 1;
    } else if ((ret = sISCore_AddCheckComp(s->core, sISSpm_CheckComp, s)) == 0) {
        ret = sISCore_AddAbortCheckCb(s->core, sISSpm_AbortCheck, s);
    }
    return ret;
}

static __inline__ int sISSpm_RegisterToCDispatcher(ISSpm *s)
{
    int ret = 0;

    if (s == NULL) {
        ret = 1;
    } else if (CDispatcher_AddCallMsgListener(s->disp, s->comp->id, spmName, "", "", sISSpm_CbDummy, s) != 0
               || CDispatcher_AddRespMsgListener(s->disp, s->comp->id, spmGetVersionInfo, sISSpm_CbGetVersionInfo, s)
                      != 0) {
        ret = 7;
    }
    return ret;
}

int ISSpm_Init(ISSpm **out, void *disp, void *svc, SpmComp *comp)
{
    ISSpm *s;
    int ret = 0;

    if (disp == NULL) {
        ret = 1;
    } else if (out == NULL) {
        CDispatcher_SendError2Router(disp, "ISSpm_Init(): invalid parameter.");
        ret = 1;
    } else if (svc == NULL) {
        CDispatcher_SendError2Router(disp, "ISSpm_Init(): invalid parameter.");
        ret = 1;
    } else if (comp == NULL) {
        CDispatcher_SendError2Router(disp, "ISSpm_Init(): invalid parameter.");
        ret = 1;
    } else if ((s = internStarRec_PAL_calloc(1, 40)) == NULL) {
        CDispatcher_SendError2Router(disp, "ISSpm_Init(): no memory available.");
        ret = 1;
    } else {
        s->disp = disp;
        s->svc = svc;
        s->comp = comp;
        s->a16 = 0;
        s->a32 = 0;
        s->a36 = 0;
        if (StarRec_PAL_MutexInit(&s->mutex) != 0) {
            CDispatcher_SendError2Router(disp, "ISSpm_Init(): StarRec_PAL_MutexInit() failed.");
            ret = 1;
        } else {
            if (sISSpm_RegisterToISCore(s) != 0) {
                CDispatcher_SendError2Router(disp, "ISSpm_Init(): sISSpm_RegisterToISCore() failed.");
                ret = 1;
            } else if (sISSpm_RegisterToCDispatcher(s) != 0) {
                CDispatcher_SendError2Router(disp, "ISSpm_Init(): sISSpm_RegisterToCDispatcher() failed.");
                ret = 1;
            } else {
                *out = s;
            }
        }
        if (ret != 0) {
            if (s->mutex != NULL) {
                StarRec_PAL_MutexDeInit(&s->mutex);
            }
            internStarRec_PAL_free(s);
        }
    }
    return ret;
}
