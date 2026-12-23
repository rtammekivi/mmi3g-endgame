#include "scp.h"

typedef struct ISCoreDe {
    void *disp;
    int a4;
    void *parser;
    StarRec_PAL_Mutex mutex;
    StarRec_PAL_Thread checkThread;
    StarRec_PAL_Sema checkSema;
    StarRec_PAL_Thread abortThread;
    StarRec_PAL_Sema abortSema;
    int a32;
    int state;
    int a40[2];
    void *checkList;
    void *abortList;
    int a56;
    StarRec_PAL_Mutex listMutex;
    int a64[11];
    void *timer;
} ISCoreDe;

int CDispatcher_SendError2Router(void *d, const char *text);
int GCFParse_DeInit(void *parser);
int StarRec_PAL_TimerDeInit(void *timer);
int StarRec_PAL_TimerUninitializeTiming(void);
int sISCore_Reset(ISCoreDe *s) __asm__("FUN_0002ce44");
int sISCore_FreeCheckList(void **head) __asm__("FUN_00030e20");
int sISCore_FreeAbortList(void **head) __asm__("FUN_00030ee0");
int sISCore_FreeVerLists(ISCoreDe *s) __asm__("FUN_0002cd5c");
int ISCore_DeInit(ISCoreDe **pp);

static __inline__ int sISCore_FreeAllLists(ISCoreDe *s)
{
    int ret = 0;

    if (s == NULL) {
        ret = 1;
    } else {
        if (s->checkList != NULL) {
            if (sISCore_FreeCheckList(&s->checkList) != 0) {
                ret = 7;
            }
        }
        if (s->abortList != NULL && ret == 0) {
            if (sISCore_FreeAbortList(&s->abortList) != 0) {
                ret = 7;
            }
        }
        if (ret == 0) {
            if (sISCore_FreeVerLists(s) != 0) {
                ret = 7;
            }
        }
    }
    return ret;
}

int ISCore_DeInit(ISCoreDe **pp)
{
    int ret = 0;
    int status = 0;
    ISCoreDe *s;

    if (pp == NULL || *pp == NULL) {
        ret = 1;
    } else if (s = *pp, StarRec_PAL_MutexWait(s->mutex) != 0) {
        CDispatcher_SendError2Router(s->disp, "ISCore_DeInit(): StarRec_PAL_MutexWait() failed.");
        ret = 1;
    } else if (s->state != 3) {
        CDispatcher_SendError2Router(s->disp, "ISCore_DeInit(): invalid state.");
        StarRec_PAL_MutexSignal(s->mutex);
        ret = 1;
    } else {
        if (s->checkThread != NULL && ret == 0) {
            if (StarRec_PAL_ThreadWait(s->checkThread, (int)&status) != 0) {
                CDispatcher_SendError2Router(s->disp, "ISCore_DeInit(): StarRec_PAL_ThreadWait() failed.");
                ret = 1;
            } else if (StarRec_PAL_ThreadDeInit(&s->checkThread) != 0) {
                CDispatcher_SendError2Router(s->disp, "ISCore_DeInit(): StarRec_PAL_ThreadDeInit() failed.");
                ret = 1;
            }
        }
        if (s->abortThread != NULL && ret == 0) {
            if (StarRec_PAL_ThreadWait(s->abortThread, (int)&status) != 0) {
                CDispatcher_SendError2Router(s->disp, "ISCore_DeInit(): StarRec_PAL_ThreadWait() failed.");
                ret = 1;
            } else if (StarRec_PAL_ThreadDeInit(&s->abortThread) != 0) {
                CDispatcher_SendError2Router(s->disp, "ISCore_DeInit(): StarRec_PAL_ThreadDeInit() failed.");
                ret = 1;
            }
        }
        if (ret == 0) {
            if (sISCore_Reset(s) != 0) {
                CDispatcher_SendError2Router(s->disp, "ISCore_DeInit(): sISCore_Reset() failed.");
                ret = 1;
            }
            if (StarRec_PAL_SemaDeInit(&s->checkSema) != 0) {
                CDispatcher_SendError2Router(s->disp, "ISCore_DeInit(): StarRec_PAL_SemaDeInit() failed.");
                ret = 1;
            } else if (StarRec_PAL_SemaDeInit(&s->abortSema) != 0) {
                CDispatcher_SendError2Router(s->disp, "ISCore_DeInit(): StarRec_PAL_SemaDeInit() failed.");
                ret = 1;
            } else if (sISCore_FreeAllLists(s) != 0) {
                CDispatcher_SendError2Router(s->disp, "ISCore_DeInit(): sISCore_FreeAllLists() failed.");
                ret = 1;
            } else if (GCFParse_DeInit(&s->parser) != 0) {
                CDispatcher_SendError2Router(s->disp, "ISCore_DeInit(): GCFParse_DeInit() failed.");
                ret = 1;
            } else if (StarRec_PAL_MutexDeInit(&s->mutex) != 0) {
                CDispatcher_SendError2Router(s->disp, "ISCore_DeInit(): StarRec_PAL_MutexDeInit() failed.");
                ret = 1;
            } else if (StarRec_PAL_MutexDeInit(&s->listMutex) != 0) {
                CDispatcher_SendError2Router(s->disp, "ISCore_DeInit(): StarRec_PAL_MutexDeInit() failed.");
                ret = 1;
            } else if (StarRec_PAL_TimerDeInit(&s->timer) != 0) {
                CDispatcher_SendError2Router(s->disp, "ISCore_DeInit(): StarRec_PAL_TimerDeInit() failed.");
                ret = 1;
            } else if (StarRec_PAL_TimerUninitializeTiming() != 0) {
                CDispatcher_SendError2Router(s->disp, "ISCore_DeInit(): StarRec_PAL_TimerUninitializeTiming() failed.");
                ret = 1;
            } else {
                internStarRec_PAL_free(s);
                *pp = NULL;
            }
        }
    }
    return ret;
}
