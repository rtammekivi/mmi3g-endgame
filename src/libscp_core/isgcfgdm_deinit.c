#include "scp.h"

typedef struct ISGcfGdm {
    void *core;
    void *disp;
    void *svc;
    void *comp;
    int a16;
    StarRec_PAL_Mutex mutex;
} ISGcfGdm;

int CDispatcher_SendError2Router(void *d, const char *text);
int sISGcfGdm_Reset(ISGcfGdm *s) __asm__("FUN_00032214");

int ISGcfGdm_DeInit(ISGcfGdm **pp)
{
    int ret = 0;
    ISGcfGdm *s;
    register ISGcfGdm *t __asm__ ("r4");

    if (pp == NULL) {
        ret = 1;
    } else if ((t = *pp) == NULL) {
        ret = 1;
    } else if (s = t, StarRec_PAL_MutexWait(t->mutex) != 0) {
        CDispatcher_SendError2Router(s->disp, "ISGcfGdm_DeInit(): StarRec_PAL_MutexWait() failed.");
        ret = 1;
    } else if (sISGcfGdm_Reset(s) != 0) {
        CDispatcher_SendError2Router(s->disp, "ISGcfGdm_DeInit(): sISGcfGdm_Reset() failed.");
        ret = 1;
    } else if (StarRec_PAL_MutexDeInit(&s->mutex) != 0) {
        CDispatcher_SendError2Router(s->disp, "ISGcfGdm_DeInit(): StarRec_PAL_MutexDeInit() failed.");
        ret = 1;
    } else {
        internStarRec_PAL_free(s);
        *pp = NULL;
    }
    return ret;
}
