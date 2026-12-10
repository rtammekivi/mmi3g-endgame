#include "scp.h"

typedef struct ISCoreAdd {
    void *disp;
    int a4[2];
    StarRec_PAL_Mutex mutex;
    int a16[5];
    int state;
    int a40[3];
    int list;
} ISCoreAdd;

int CDispatcher_SendError2Router(void *d, const char *text);
int sAbortCheckList_AddElem(int *list, void *cb, void *arg) __asm__("FUN_00030e6c");
int sISCore_AddAbortCheckCb(ISCoreAdd *c, void *cb, void *arg) __asm__("FUN_0002f96c");

int sISCore_AddAbortCheckCb(ISCoreAdd *c, void *cb, void *arg)
{
    int ret = 1;

    if (c != NULL) {
        if (StarRec_PAL_MutexWait(c->mutex) != 0) {
            CDispatcher_SendError2Router(c->disp, "ISCore_AddAbortCheckCb(): StarRec_PAL_MutexWait() failed.");
            ret = 7;
        } else {
            if (c->state != 0) {
                CDispatcher_SendError2Router(c->disp, "ISCore_AddAbortCheckCb(): invalid state.");
                ret = 7;
            } else {
                ret = sAbortCheckList_AddElem(&c->list, cb, arg);
                if (ret != 0) {
                    CDispatcher_SendError2Router(c->disp, "ISCore_AddAbortCheckCb(): ISCore_AbortCheckList_AddElem() failed.");
                }
            }
            if (StarRec_PAL_MutexSignal(c->mutex) != 0) {
                CDispatcher_SendError2Router(c->disp, "ISCore_AddAbortCheckCb(): StarRec_PAL_MutexSignal() failed.");
                ret = 7;
            }
        }
    }
    return ret;
}
