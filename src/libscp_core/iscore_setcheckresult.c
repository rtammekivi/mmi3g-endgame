#include "scp.h"

typedef struct ScElem {
    int a0;
    int result;
} ScElem;

typedef struct ISCoreSc {
    void *disp;
    int a4[2];
    StarRec_PAL_Mutex mutex;
    int a16[5];
    int state;
    int a40[6];
    struct ScTail {
        int a64;
        void *list;
        int pending;
        int a76[8];
        void *timer;
        int a112[2];
        int timerOn;
    } t;
} ISCoreSc;

int CDispatcher_SendError2Router(void *d, const char *text);
int StarRec_PAL_TimerStop(void *timer);
int sCheckList_GetElem(void *list, const char *name, ScElem **out) __asm__("FUN_00030ff0");
int sISCore_SetMode(ISCoreSc *c, const char *name, unsigned int result) __asm__("FUN_0002d148");
int sISCore_Finish(ISCoreSc *c) __asm__("FUN_0002d078");
int ISCore_SetCheckResult(ISCoreSc *c, const char *name, unsigned int result) __asm__("FUN_0002fb78");

int ISCore_SetCheckResult(ISCoreSc *c, const char *name, unsigned int result)
{
    int ret = 0;
    ScElem *elem = NULL;
    register struct ScTail *p __asm__ ("r10");
    ISCoreSc *cc = c;
    register const char *n __asm__ ("r11") = name;

    ret = 1;
    if (cc == NULL) {
    } else if (n == NULL) {
        CDispatcher_SendError2Router(cc->disp, "ISCore_SetCheckResult(): invalid parameter.");
    } else if (*n == 0) {
        CDispatcher_SendError2Router(cc->disp, "ISCore_SetCheckResult(): invalid parameter.");
        __asm__ ("" : "+r" (ret));
        ret = 1;
    } else if (result > 3) {
        CDispatcher_SendError2Router(cc->disp, "ISCore_SetCheckResult(): invalid parameter.");
        __asm__ ("" : "+r" (ret));
        ret = 1;
    } else if (StarRec_PAL_MutexWait(cc->mutex) != 0) {
        CDispatcher_SendError2Router(cc->disp, "ISCore_SetCheckResult(): StarRec_PAL_MutexWait() failed.");
        ret = 7;
    } else {
        if (cc->state != 1) {
            ret = 7;
            CDispatcher_SendError2Router(cc->disp, "ISCore_SetCheckResult(): invalid state.");
        } else if (p = &cc->t, (ret = sCheckList_GetElem(p->list, n, &elem)) != 0) {
            CDispatcher_SendError2Router(cc->disp, "ISCore_SetCheckResult(): ISCore_CheckList_GetElem().");
        } else {
            elem->result = result;
            sISCore_SetMode(cc, n, result);
            if (--p->pending == 0) {
                register int on __asm__ ("r5") = p->timerOn;
                if (on > 0) {
                    if (StarRec_PAL_TimerStop(p->timer) != 0) {
                        ret = 7;
                        CDispatcher_SendError2Router(cc->disp, "ISCore_SetCheckResult(): StarRec_PAL_TimerStop().");
                    } else {
                        p->timerOn = 0;
                    }
                }
                if (ret == 0 && (ret = sISCore_Finish(cc)) != 0) {
                    CDispatcher_SendError2Router(cc->disp, "ISCore_SetCheckResult(): sISCore_FinishThreadStart().");
                }
            }
        }
        if (StarRec_PAL_MutexSignal(cc->mutex) != 0) {
            CDispatcher_SendError2Router(cc->disp, "ISCore_SetCheckResult(): StarRec_PAL_MutexSignal() failed.");
            ret = 7;
        }
    }
    return ret;
}
