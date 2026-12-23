#include "scp.h"

typedef struct ISCoreTo {
    void *disp;
    int a4;
    int a8;
    StarRec_PAL_Mutex mutex;
    StarRec_PAL_Thread thread;
    int a20[4];
    unsigned int state;
    int abort;
    int a44[19];
    int timeout;
} ISCoreTo;

int CDispatcher_SendError2Router(void *d, const char *text);
int CDispatcher_SendInfo2Router(void *d, const char *text);
int sISCore_Interrupt(ISCoreTo *c) __asm__("FUN_0002cf0c");
int sISCore_CBCheckTimeout(void *timer, ISCoreTo *core) __asm__("FUN_0002ef80");

int sISCore_CBCheckTimeout(void *timer, ISCoreTo *core)
{
    ISCoreTo *c = NULL;
    int tret = 0;

    c = core;
    if (core != NULL) {
        if (timer == NULL) {
            CDispatcher_SendError2Router(core->disp, "sISCore_CBCheckTimeout(): invalid parameter.");
        } else if (StarRec_PAL_MutexWait(core->mutex) != 0) {
            CDispatcher_SendError2Router(c->disp, "sISCore_CBCheckTimeout(): StarRec_PAL_MutexWait() failed.");
        } else {
            c->timeout = 0;
            if ((c->state == 1 || c->state == 2) && c->abort == 0) {
                if (sISCore_Interrupt(c) != 0) {
                    CDispatcher_SendError2Router(c->disp,
                                                 "sISCore_CBCheckTimeout(): sISCore_AbortThreadStart() failed.");
                }
            }
            if (StarRec_PAL_MutexSignal(c->mutex) != 0) {
                CDispatcher_SendError2Router(c->disp, "sISCore_CBPreDeInit(): sISCore_CBCheckTimeout() failed.");
            } else if (c->thread != NULL) {
                if (StarRec_PAL_ThreadWait(c->thread, (int)&tret) != 0) {
                    CDispatcher_SendError2Router(c->disp,
                                                 "sISCore_CBCheckTimeout(): StarRec_PAL_ThreadWait() failed.");
                } else if (StarRec_PAL_ThreadDeInit(&c->thread) != 0) {
                    CDispatcher_SendError2Router(c->disp,
                                                 "sISCore_CBCheckTimeout(): StarRec_PAL_ThreadDeInit() failed.");
                } else {
                    c->thread = NULL;
                    CDispatcher_SendInfo2Router(c->disp, "Timeout of integrity check occurred.");
                }
            }
        }
    }
    return -1;
}
