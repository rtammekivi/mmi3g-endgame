#include "scp.h"

typedef struct ISCommon {
    void *core;
    void *disp;
    void *svc;
    void *comp;
    int a16;
    StarRec_PAL_Mutex mutex;
} ISCommon;

int CDispatcher_SendError2Router(void *d, const char *text);
int sISCommon_Reset(ISCommon *s) __asm__("FUN_00031918");

int ISCommon_DeInit(ISCommon **pp)
{
    int ret = 0;
    ISCommon *s;
    register ISCommon *t __asm__ ("r4");

    if (pp == NULL) {
        ret = 1;
    } else if ((t = *pp) == NULL) {
        ret = 1;
    } else if (s = t, StarRec_PAL_MutexWait(t->mutex) != 0) {
        CDispatcher_SendError2Router(s->disp, "ISCommon_DeInit(): StarRec_PAL_MutexWait() failed.");
        ret = 1;
    } else if (sISCommon_Reset(s) != 0) {
        CDispatcher_SendError2Router(s->disp, "ISCommon_DeInit(): sISCommon_Reset() failed.");
        ret = 1;
    } else if (StarRec_PAL_MutexDeInit(&s->mutex) != 0) {
        CDispatcher_SendError2Router(s->disp, "ISCommon_DeInit(): StarRec_PAL_MutexDeInit() failed.");
        ret = 1;
    } else {
        internStarRec_PAL_free(s);
        *pp = NULL;
    }
    return ret;
}
