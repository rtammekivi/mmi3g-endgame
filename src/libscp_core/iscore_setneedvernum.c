#include "scp.h"

typedef struct ISCoreDv {
    void *disp;
    int a4[2];
    StarRec_PAL_Mutex mutex;
    int a16[5];
    int state;
} ISCoreDv;

int CDispatcher_SendError2Router(void *d, const char *text);
int sISCore_SetNeedVerNum(ISCoreDv *c, const char *name, unsigned char a, unsigned char b, unsigned char e) __asm__("FUN_0002ccb0");
int ISCore_SetNeedVerNum(ISCoreDv *c, const char *name, unsigned char a, unsigned char b, unsigned char e) __asm__("FUN_00030198");

int ISCore_SetNeedVerNum(ISCoreDv *c, const char *name, unsigned char a, unsigned char b, unsigned char e)
{
    const char *n = name;
    ISCoreDv *cc = c;

    if (cc != NULL) {
        if (name == NULL) {
            CDispatcher_SendError2Router(cc->disp, "ISCore_SetNeedVerNum(): invalid parameter.");
            return 0;
        }
        if (*name == 0) {
            CDispatcher_SendError2Router(cc->disp, "ISCore_SetNeedVerNum(): invalid parameter.");
            return 0;
        }
        if (StarRec_PAL_MutexWait(cc->mutex) != 0) {
            CDispatcher_SendError2Router(cc->disp, "ISCore_SetNeedVerNum(): StarRec_PAL_MutexWait() failed.");
            return 0;
        }
        if (cc->state != 1 && cc->state != 2) {
            CDispatcher_SendError2Router(cc->disp, "ISCore_SetNeedVerNum(): invalid state.");
        } else if (sISCore_SetNeedVerNum(cc, n, a, b, e) != 0) {
            CDispatcher_SendError2Router(cc->disp, "ISCore_SetNeedVerNum(): sISCore_SetDefVerNum() failed.");
        }
        if (StarRec_PAL_MutexSignal(cc->mutex) != 0) {
            CDispatcher_SendError2Router(cc->disp, "ISCore_SetNeedVerNum(): StarRec_PAL_MutexSignal() failed.");
        }
    }
    return 0;
}
