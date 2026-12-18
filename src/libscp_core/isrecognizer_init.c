#include "scp.h"

typedef struct RecognizerComp {
    void *id;
    int handle;
} RecognizerComp;

typedef struct ISRecognizer {
    void *core;
    void *disp;
    void *svc;
    RecognizerComp *comp;
    int a16;
    StarRec_PAL_Mutex mutex;
    int a24;
    int a28;
    int a32;
    int a36;
    int a40;
    int a44;
    int a48;
} ISRecognizer;

int CDispatcher_SendError2Router(void *d, const char *text);
int CDispatcher_GetSvcCompHandle(void *d, int comp, void *out);
int CDispatcher_AddCallMsgListener(void *d, void *comp, const char *name, const char *params, const char *results,
                                   void *cb, void *arg);
int CDispatcher_AddRespMsgListener(void *d, void *comp, const char *name, void *cb, void *arg);
int sISCore_AddCheckComp(void *core, void *cb, void *arg) __asm__("FUN_0002f880");
int sISCore_AddAbortCheckCb(void *core, void *cb, void *arg) __asm__("FUN_0002f96c");
int sISRecognizer_CbDummy(void *c) __asm__("FUN_00034628") __attribute__((visibility("hidden")));
int sISRecognizer_CheckComp(void *c) __asm__("FUN_00033ed4") __attribute__((visibility("hidden")));
int sISRecognizer_AbortCheck(void *c) __asm__("FUN_000342c4") __attribute__((visibility("hidden")));
int sISRecognizer_CbCheckDsr(void *c) __asm__("FUN_000343a8") __attribute__((visibility("hidden")));
extern const char recognizerName[] __asm__("d_00053dcc") __attribute__((visibility("hidden")));
extern const char recognizerCheckDsr[] __asm__("d_00053dbc") __attribute__((visibility("hidden")));

static __inline__ int sISRecognizer_RegisterToISCore(ISRecognizer *s)
{
    int ret;

    if (CDispatcher_GetSvcCompHandle(s->disp, s->comp->handle, s) != 0) {
        ret = 1;
    } else if ((ret = sISCore_AddCheckComp(s->core, sISRecognizer_CheckComp, s)) == 0) {
        ret = sISCore_AddAbortCheckCb(s->core, sISRecognizer_AbortCheck, s);
    }
    return ret;
}

static __inline__ int sISRecognizer_RegisterToCDispatcher(ISRecognizer *s)
{
    int ret = 0;

    if (s == NULL) {
        ret = 1;
    } else if (CDispatcher_AddCallMsgListener(s->disp, s->comp->id, recognizerName, "", "", sISRecognizer_CbDummy, s)
                   != 0
               || CDispatcher_AddRespMsgListener(s->disp, s->comp->id, recognizerCheckDsr, sISRecognizer_CbCheckDsr, s)
                      != 0) {
        ret = 7;
    }
    return ret;
}

int ISRecognizer_Init(ISRecognizer **out, void *disp, void *svc, RecognizerComp *comp)
{
    ISRecognizer *s;
    int ret = 0;

    if (disp == NULL) {
        ret = 1;
    } else if (out == NULL) {
        CDispatcher_SendError2Router(disp, "ISRecognizer_Init(): invalid parameter.");
        ret = 1;
    } else if (svc == NULL) {
        CDispatcher_SendError2Router(disp, "ISRecognizer_Init(): invalid parameter.");
        ret = 1;
    } else if (comp == NULL) {
        CDispatcher_SendError2Router(disp, "ISRecognizer_Init(): invalid parameter.");
        ret = 1;
    } else if ((s = internStarRec_PAL_calloc(1, 52)) == NULL) {
        CDispatcher_SendError2Router(disp, "ISRecognizer_Init(): no memory available.");
        ret = 1;
    } else {
        s->disp = disp;
        s->svc = svc;
        s->comp = comp;
        s->a16 = 0;
        s->a44 = 0;
        s->a48 = 0;
        if (StarRec_PAL_MutexInit(&s->mutex) != 0) {
            CDispatcher_SendError2Router(disp, "ISRecognizer_Init(): StarRec_PAL_MutexInit() failed.");
            ret = 1;
        } else {
            if (sISRecognizer_RegisterToISCore(s) != 0) {
                CDispatcher_SendError2Router(disp, "ISRecognizer_Init(): sISRecognizer_RegisterToISCore() failed.");
                ret = 1;
            } else if (sISRecognizer_RegisterToCDispatcher(s) != 0) {
                CDispatcher_SendError2Router(disp, "ISRecognizer_Init(): sISRecognizer_RegisterToCDispatcher() failed.");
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
