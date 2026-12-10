#include "scp.h"

typedef struct ISCoreChk {
    void *disp;
    int a4[2];
    StarRec_PAL_Mutex mutex;
    int a16[5];
    int state;
    int a40[7];
    void *list;
    int count;
} ISCoreChk;

int CDispatcher_SendError2Router(void *d, const char *text);
int sCheckList_GetElem(void *list, const char *name, void **out) __asm__("FUN_00030ff0");
int sCheckList_AddElem(void **list, const char *name, void *arg) __asm__("FUN_00030f2c");
int sISCore_AddCheck(ISCoreChk *c, const char *name) __asm__("FUN_0002fa3c");

int sISCore_AddCheck(ISCoreChk *c, const char *name)
{
    int ret = 0;
    void *elem = NULL;

    if (c == NULL) {
        ret = 1;
    } else if (name == NULL) {
        CDispatcher_SendError2Router(c->disp, "ISCore_AddCheck(): invalid parameter.");
        ret = 1;
    } else if (*name == 0) {
        CDispatcher_SendError2Router(c->disp, "ISCore_AddCheck(): invalid parameter.");
        ret = 1;
    } else if (StarRec_PAL_MutexWait(c->mutex) != 0) {
        CDispatcher_SendError2Router(c->disp, "ISCore_AddCheck(): StarRec_PAL_MutexWait() failed.");
        ret = 7;
    } else {
        if (c->state != 1) {
            CDispatcher_SendError2Router(c->disp, "ISCore_AddCheck(): invalid state.");
            ret = 7;
        } else if (sCheckList_GetElem(c->list, name, &elem) != 6) {
            CDispatcher_SendError2Router(c->disp, "ISCore_AddCheck(): ISCore_CheckList_GetElem().");
            ret = 7;
        } else if (sCheckList_AddElem(&c->list, name, NULL) != 0) {
            CDispatcher_SendError2Router(c->disp, "ISCore_AddCheck(): ISCore_CheckList_AddElem().");
            ret = 7;
        } else {
            c->count++;
        }
        if (StarRec_PAL_MutexSignal(c->mutex) != 0) {
            CDispatcher_SendError2Router(c->disp, "ISCore_AddCheck(): StarRec_PAL_MutexSignal() failed.");
            ret = 7;
        }
    }
    return ret;
}
