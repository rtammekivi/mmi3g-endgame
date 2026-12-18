#include "scp.h"

typedef struct PrompterComp {
    void *id;
    int handle;
} PrompterComp;

typedef struct ISPrompter {
    void *core;
    void *disp;
    void *svc;
    PrompterComp *comp;
    int a16;
    StarRec_PAL_Mutex mutex;
    int a24;
    int a28;
    int a32;
    int a36;
} ISPrompter;

int CDispatcher_SendError2Router(void *d, const char *text);
int CDispatcher_GetSvcCompHandle(void *d, int comp, void *out);
int CDispatcher_AddCallMsgListener(void *d, void *comp, const char *name, const char *params, const char *results,
                                   void *cb, void *arg);
int CDispatcher_AddRespMsgListener(void *d, void *comp, const char *name, void *cb, void *arg);
int sISCore_AddCheckComp(void *core, void *cb, void *arg) __asm__("FUN_0002f880");
int sISCore_AddAbortCheckCb(void *core, void *cb, void *arg) __asm__("FUN_0002f96c");
int sISPrompter_CbDummy(void *c) __asm__("FUN_00033918") __attribute__((visibility("hidden")));
int sISPrompter_CheckComp(void *c) __asm__("FUN_00033384") __attribute__((visibility("hidden")));
int sISPrompter_AbortCheck(void *c) __asm__("FUN_000335b4") __attribute__((visibility("hidden")));
int sISPrompter_CbCheckOtd(void *c) __asm__("FUN_00033698") __attribute__((visibility("hidden")));
extern const char prompterName[] __asm__("d_00053924") __attribute__((visibility("hidden")));
extern const char prompterCheckOtd[] __asm__("d_00053914") __attribute__((visibility("hidden")));

static __inline__ int sISPrompter_RegisterToISCore(ISPrompter *s)
{
    int ret;

    if (CDispatcher_GetSvcCompHandle(s->disp, s->comp->handle, s) != 0) {
        ret = 1;
    } else if ((ret = sISCore_AddCheckComp(s->core, sISPrompter_CheckComp, s)) == 0) {
        ret = sISCore_AddAbortCheckCb(s->core, sISPrompter_AbortCheck, s);
    }
    return ret;
}

static __inline__ int sISPrompter_RegisterToCDispatcher(ISPrompter *s)
{
    int ret = 0;

    if (s == NULL) {
        ret = 1;
    } else if (CDispatcher_AddCallMsgListener(s->disp, s->comp->id, prompterName, "", "", sISPrompter_CbDummy, s) != 0
               || CDispatcher_AddRespMsgListener(s->disp, s->comp->id, prompterCheckOtd, sISPrompter_CbCheckOtd, s)
                      != 0) {
        ret = 7;
    }
    return ret;
}

int ISPrompter_Init(ISPrompter **out, void *disp, void *svc, PrompterComp *comp)
{
    ISPrompter *s;
    int ret = 0;

    if (disp == NULL) {
        ret = 1;
    } else if (out == NULL) {
        CDispatcher_SendError2Router(disp, "ISPrompter_Init(): invalid parameter.");
        ret = 1;
    } else if (svc == NULL) {
        CDispatcher_SendError2Router(disp, "ISPrompter_Init(): invalid parameter.");
        ret = 1;
    } else if (comp == NULL) {
        CDispatcher_SendError2Router(disp, "ISPrompter_Init(): invalid parameter.");
        ret = 1;
    } else if ((s = internStarRec_PAL_calloc(1, 40)) == NULL) {
        CDispatcher_SendError2Router(disp, "ISPrompter_Init(): no memory available.");
        ret = 1;
    } else {
        s->disp = disp;
        s->svc = svc;
        s->comp = comp;
        s->a16 = 0;
        s->a32 = 0;
        s->a36 = 0;
        if (StarRec_PAL_MutexInit(&s->mutex) != 0) {
            CDispatcher_SendError2Router(disp, "ISPrompter_Init(): StarRec_PAL_MutexInit() failed.");
            ret = 1;
        } else {
            if (sISPrompter_RegisterToISCore(s) != 0) {
                CDispatcher_SendError2Router(disp, "ISPrompter_Init(): sISPrompter_RegisterToISCore() failed.");
                ret = 1;
            } else if (sISPrompter_RegisterToCDispatcher(s) != 0) {
                CDispatcher_SendError2Router(disp, "ISPrompter_Init(): sISPrompter_RegisterToCDispatcher() failed.");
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
