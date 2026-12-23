#include "scp.h"

typedef struct AbortCheck {
    int (*fn)(void *arg);
    void *arg;
    struct AbortCheck *next;
} AbortCheck;

typedef struct ISCoreAt {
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
    int abort;
    int idle;
    void *checkList;
    AbortCheck *abortList;
    int a56;
    StarRec_PAL_Mutex listMutex;
    int a64[9];
    void *pendingHdr;
    int a104;
    void *timer;
    int a112[2];
    int timeout;
} ISCoreAt;

int CDispatcher_SendError2Router(void *d, const char *text);
int StarRec_PAL_TimerStop(void *timer, int ms);
int sISCore_CheckSendResp(ISCoreAt *s, void *hdr, int result, int error) __asm__("FUN_0002d1c4");
int sISCore_Reset(ISCoreAt *s) __asm__("FUN_0002ce44");
int sISCore_AbortThread(ISCoreAt *s) __asm__("FUN_0002d62c");

int sISCore_AbortThread(ISCoreAt *s)
{
    int ret = 0;
    int status = 0;
    int proceed = 0;
    int wait = 0;
    int callAbort = 0;
    AbortCheck *cb;

    if (s == NULL) {
    } else if (StarRec_PAL_SemaSignal(s->checkSema) != 0) {
        CDispatcher_SendError2Router(s->disp, "sISCore_AbortThread(): StarRec_PAL_SemaSignal() failed.");
    } else if (StarRec_PAL_MutexWait(s->mutex) != 0) {
        CDispatcher_SendError2Router(s->disp, "sISCore_AbortThread(): StarRec_PAL_MutexWait() failed.");
    } else {
        if (s->timeout > 0) {
            if (StarRec_PAL_TimerStop(s->timer, s->timeout) != 0) {
                CDispatcher_SendError2Router(s->disp, "sISCore_AbortThread(): StarRec_PAL_TimerStop() failed.");
                ret = 7;
            } else {
                s->timeout = 0;
            }
        }
        if (s->state == 1) {
            s->abort = 1;
            proceed = 1;
            callAbort = 1;
        }
        if (s->state == 2) {
            if (StarRec_PAL_MutexWait(s->listMutex) != 0) {
                CDispatcher_SendError2Router(s->disp, "sISCore_AbortThread(): StarRec_PAL_MutexWait() failed.");
                ret = 7;
            } else {
                s->abort = 1;
                proceed = 1;
                wait = 1;
                if (StarRec_PAL_MutexSignal(s->listMutex) != 0) {
                    CDispatcher_SendError2Router(s->disp, "sISCore_AbortThread(): StarRec_PAL_MutexSignal() failed.");
                    ret = 7;
                }
            }
        }
        if (StarRec_PAL_MutexSignal(s->mutex) != 0) {
            CDispatcher_SendError2Router(s->disp, "sISCore_AbortThread(): StarRec_PAL_MutexSignal() failed.");
            ret = 7;
        }
        if (proceed == 1 && ret == 0) {
            if (callAbort == 1) {
                cb = s->abortList;
                while (cb != NULL && ret == 0) {
                    ret = cb->fn(cb->arg);
                    if (ret != 0) {
                        CDispatcher_SendError2Router(s->disp, "sISCore_AbortThread(): fpAbortCheckCb() failed.");
                    } else {
                        cb = cb->next;
                    }
                }
            }
            if (wait == 1) {
                if (StarRec_PAL_ThreadWait(s->abortThread, (int)&status) != 0) {
                    CDispatcher_SendError2Router(s->disp, "sISCore_AbortThread(): StarRec_PAL_ThreadWait() failed.");
                    ret = 7;
                }
            }
            if (ret == 0) {
                if (StarRec_PAL_MutexWait(s->mutex) != 0) {
                    CDispatcher_SendError2Router(s->disp, "sISCore_AbortThread(): StarRec_PAL_MutexWait() failed.");
                } else {
                    if (s->idle == 1 && s->pendingHdr != NULL) {
                        if (sISCore_CheckSendResp(s, s->pendingHdr, 0, 4) != 0) {
                            CDispatcher_SendError2Router(s->disp,
                                                         "sISCore_AbortThread(): sISCore_CheckSendResp() failed.");
                            ret = 7;
                        } else {
                            s->pendingHdr = NULL;
                        }
                    }
                    if (ret == 0) {
                        if (sISCore_Reset(s) != 0) {
                            CDispatcher_SendError2Router(s->disp, "sISCore_AbortThread(): sISCore_Reset() failed.");
                        } else {
                            s->abort = ret;
                            s->idle = 1;
                        }
                    }
                    if (StarRec_PAL_MutexSignal(s->mutex) != 0) {
                        CDispatcher_SendError2Router(s->disp,
                                                     "sISCore_AbortThread(): StarRec_PAL_MutexSignal() failed.");
                    }
                }
            }
        }
    }
    return 0;
}
