#include "scp.h"

typedef struct CommonComp {
    void *id;
    int handle;
} CommonComp;

typedef struct ISCommon {
    void *core;
    void *disp;
    void *svc;
    CommonComp *comp;
    int a16;
    StarRec_PAL_Mutex mutex;
    int a24;
    int a28;
    int a32;
} ISCommon;

int CDispatcher_SendError2Router(void *d, const char *text);
int CDispatcher_GetSvcCompHandle(void *d, int comp, void *out);
int CDispatcher_AddCallMsgListener(void *d, void *comp, const char *name, const char *params, const char *results,
                                   void *cb, void *arg);
int CDispatcher_AddRespMsgListenerSrc(void *d, void *comp, const char *name, void *cb, void *arg);
int sISCore_AddCheckComp(void *core, void *cb, void *arg) __asm__("FUN_0002f880");
int sISCore_AddAbortCheckCb(void *core, void *cb, void *arg) __asm__("FUN_0002f96c");
int sISCommon_CbDummy(void *c) __asm__("FUN_00031f18") __attribute__((visibility("hidden")));
int sISCommon_Load(void *c) __asm__("FUN_0003197c") __attribute__((visibility("hidden")));
int sMRes_Reset(void *c) __asm__("FUN_00031c38") __attribute__((visibility("hidden")));
int sISCommon_CbCommon(void *c) __asm__("FUN_00031c90") __attribute__((visibility("hidden")));
extern const char commonName[] __asm__("d_00052ca0") __attribute__((visibility("hidden")));

static __inline__ int sISCommon_RegisterToISCore(ISCommon *s)
{
    int ret;

    if (CDispatcher_GetSvcCompHandle(s->disp, s->comp->handle, s) != 0) {
        ret = 1;
    } else if ((ret = sISCore_AddCheckComp(s->core, sISCommon_Load, s)) == 0) {
        ret = sISCore_AddAbortCheckCb(s->core, sMRes_Reset, s);
    }
    return ret;
}

static __inline__ int sISCommon_RegisterToCDispatcher(ISCommon *s)
{
    int ret = 0;

    if (s == NULL) {
        ret = 1;
    } else if (CDispatcher_AddCallMsgListener(s->disp, s->comp->id, commonName, "", "", sISCommon_CbDummy, s) != 0
               || CDispatcher_AddRespMsgListenerSrc(s->disp, s->comp->id, commonName, sISCommon_CbCommon, s) != 0) {
        ret = 7;
    }
    return ret;
}

int ISCommon_Init(ISCommon **out, void *disp, void *svc, CommonComp *comp)
{
    ISCommon *s;
    int ret = 0;

    if (disp == NULL) {
        ret = 1;
    } else if (out == NULL) {
        CDispatcher_SendError2Router(disp, "ISCommon_Init(): invalid parameter.");
        ret = 1;
    } else if (svc == NULL) {
        CDispatcher_SendError2Router(disp, "ISCommon_Init(): invalid parameter.");
        ret = 1;
    } else if (comp == NULL) {
        CDispatcher_SendError2Router(disp, "ISCommon_Init(): invalid parameter.");
        ret = 1;
    } else if ((s = internStarRec_PAL_calloc(1, 36)) == NULL) {
        CDispatcher_SendError2Router(disp, "ISCommon_Init(): no memory available.");
        ret = 1;
    } else {
        s->disp = disp;
        s->svc = svc;
        s->comp = comp;
        s->a16 = 0;
        s->a32 = 0;
        if (StarRec_PAL_MutexInit(&s->mutex) != 0) {
            CDispatcher_SendError2Router(disp, "ISCommon_Init(): StarRec_PAL_MutexInit() failed.");
            ret = 1;
        } else {
            if (sISCommon_RegisterToISCore(s) != 0) {
                CDispatcher_SendError2Router(disp, "ISCommon_Init(): sISCommon_RegisterToISCore() failed.");
                ret = 1;
            } else if (sISCommon_RegisterToCDispatcher(s) != 0) {
                CDispatcher_SendError2Router(disp, "ISCommon_Init(): sISCommon_RegisterToCDispatcher() failed.");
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
