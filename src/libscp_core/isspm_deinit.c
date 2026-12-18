#include "scp.h"

typedef struct ISSpm {
    void *core;
    void *disp;
    void *svc;
    void *comp;
    int a16;
    StarRec_PAL_Mutex mutex;
} ISSpm;

int CDispatcher_SendError2Router(void *d, const char *text);
int sISSpm_Reset(ISSpm *s) __asm__("FUN_00032a6c");

int ISSpm_DeInit(ISSpm **pp)
{
    int ret = 0;
    ISSpm *s;
    register ISSpm *t __asm__ ("r4");

    if (pp == NULL) {
        ret = 1;
    } else if ((t = *pp) == NULL) {
        ret = 1;
    } else if (s = t, StarRec_PAL_MutexWait(t->mutex) != 0) {
        CDispatcher_SendError2Router(s->disp, "ISSpm_DeInit(): StarRec_PAL_MutexWait() failed.");
        ret = 1;
    } else if (sISSpm_Reset(s) != 0) {
        CDispatcher_SendError2Router(s->disp, "ISSpm_DeInit(): sISSpm_Reset() failed.");
        ret = 1;
    } else if (StarRec_PAL_MutexDeInit(&s->mutex) != 0) {
        CDispatcher_SendError2Router(s->disp, "ISSpm_DeInit(): StarRec_PAL_MutexDeInit() failed.");
        ret = 1;
    } else {
        internStarRec_PAL_free(s);
        *pp = NULL;
    }
    return ret;
}
