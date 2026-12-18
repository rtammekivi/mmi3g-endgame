#include "scp.h"

typedef struct GdmComp {
    void *id;
    int handle;
} GdmComp;

typedef struct ISGcfGdm {
    void *core;
    void *disp;
    void *svc;
    GdmComp *comp;
    int a16;
    StarRec_PAL_Mutex mutex;
    int a24;
    int a28;
    int a32;
} ISGcfGdm;

int CDispatcher_SendError2Router(void *d, const char *text);
int CDispatcher_GetSvcCompHandle(void *d, int comp, void *out);
int CDispatcher_AddCallMsgListener(void *d, void *comp, const char *name, const char *params, const char *results,
                                   void *cb, void *arg);
int CDispatcher_AddRespMsgListener(void *d, void *comp, const char *name, void *cb, void *arg);
int sISCore_AddCheckComp(void *core, void *cb, void *arg) __asm__("FUN_0002f880");
int sISCore_AddAbortCheckCb(void *core, void *cb, void *arg) __asm__("FUN_0002f96c");
int sISGcfGdm_CbDummy(void *c) __asm__("FUN_00032764") __attribute__((visibility("hidden")));
int sISGcfGdm_CheckComp(void *c) __asm__("FUN_00032260") __attribute__((visibility("hidden")));
int sISGcfGdm_AbortCheck(void *c) __asm__("FUN_00032400") __attribute__((visibility("hidden")));
int sISGcfGdm_CbGetDlgVerInfo(void *c) __asm__("FUN_000324e4") __attribute__((visibility("hidden")));
extern const char gdmName[] __asm__("d_00053090") __attribute__((visibility("hidden")));
extern const char gdmGetDlgVerInfo[] __asm__("d_0005307c") __attribute__((visibility("hidden")));

static __inline__ int sISGcfGdm_RegisterToISCore(ISGcfGdm *s)
{
    int ret;

    if (CDispatcher_GetSvcCompHandle(s->disp, s->comp->handle, s) != 0) {
        ret = 1;
    } else if ((ret = sISCore_AddCheckComp(s->core, sISGcfGdm_CheckComp, s)) == 0) {
        ret = sISCore_AddAbortCheckCb(s->core, sISGcfGdm_AbortCheck, s);
    }
    return ret;
}

static __inline__ int sISGcfGdm_RegisterToCDispatcher(ISGcfGdm *s)
{
    int ret = 0;

    if (s == NULL) {
        ret = 1;
    } else if (CDispatcher_AddCallMsgListener(s->disp, s->comp->id, gdmName, "", "", sISGcfGdm_CbDummy, s) != 0
               || CDispatcher_AddRespMsgListener(s->disp, s->comp->id, gdmGetDlgVerInfo, sISGcfGdm_CbGetDlgVerInfo, s)
                      != 0) {
        ret = 7;
    }
    return ret;
}

int ISGcfGdm_Init(ISGcfGdm **out, void *disp, void *svc, GdmComp *comp)
{
    ISGcfGdm *s;
    int ret = 0;

    if (disp == NULL) {
        ret = 1;
    } else if (out == NULL) {
        CDispatcher_SendError2Router(disp, "ISGcfGdm_Init(): invalid parameter.");
        ret = 1;
    } else if (svc == NULL) {
        CDispatcher_SendError2Router(disp, "ISGcfGdm_Init(): invalid parameter.");
        ret = 1;
    } else if (comp == NULL) {
        CDispatcher_SendError2Router(disp, "ISGcfGdm_Init(): invalid parameter.");
        ret = 1;
    } else if ((s = internStarRec_PAL_calloc(1, 36)) == NULL) {
        CDispatcher_SendError2Router(disp, "ISGcfGdm_Init(): no memory available.");
        ret = 1;
    } else {
        s->disp = disp;
        s->svc = svc;
        s->comp = comp;
        s->a16 = 0;
        s->a28 = 0;
        s->a32 = 0;
        if (StarRec_PAL_MutexInit(&s->mutex) != 0) {
            CDispatcher_SendError2Router(disp, "ISGcfGdm_Init(): StarRec_PAL_MutexInit() failed.");
            ret = 1;
        } else {
            if (sISGcfGdm_RegisterToISCore(s) != 0) {
                CDispatcher_SendError2Router(disp, "ISGcfGdm_Init(): sISGcfGdm_RegisterToISCore() failed.");
                ret = 1;
            } else if (sISGcfGdm_RegisterToCDispatcher(s) != 0) {
                CDispatcher_SendError2Router(disp, "ISGcfGdm_Init(): sISGcfGdm_RegisterToCDispatcher() failed.");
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
