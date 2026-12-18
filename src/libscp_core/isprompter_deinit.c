#include "scp.h"

typedef struct ISPrompter {
    void *core;
    void *disp;
    void *svc;
    void *comp;
    int a16;
    StarRec_PAL_Mutex mutex;
} ISPrompter;

int CDispatcher_SendError2Router(void *d, const char *text);
int sISPrompter_Reset(ISPrompter *s) __asm__("FUN_00033330");

int ISPrompter_DeInit(ISPrompter **pp)
{
    int ret = 0;
    ISPrompter *s;
    register ISPrompter *t __asm__ ("r4");

    if (pp == NULL) {
        ret = 1;
    } else if ((t = *pp) == NULL) {
        ret = 1;
    } else if (s = t, StarRec_PAL_MutexWait(t->mutex) != 0) {
        CDispatcher_SendError2Router(s->disp, "ISPrompter_DeInit(): StarRec_PAL_MutexWait() failed.");
        ret = 1;
    } else if (sISPrompter_Reset(s) != 0) {
        CDispatcher_SendError2Router(s->disp, "ISPrompter_DeInit(): sISPrompter_Reset() failed.");
        ret = 1;
    } else if (StarRec_PAL_MutexDeInit(&s->mutex) != 0) {
        CDispatcher_SendError2Router(s->disp, "ISPrompter_DeInit(): StarRec_PAL_MutexDeInit() failed.");
        ret = 1;
    } else {
        internStarRec_PAL_free(s);
        *pp = NULL;
    }
    return ret;
}
