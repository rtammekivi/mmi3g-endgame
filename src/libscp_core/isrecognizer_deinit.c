#include "scp.h"

typedef struct ISRecognizer {
    void *core;
    void *disp;
    void *svc;
    void *comp;
    int a16;
    StarRec_PAL_Mutex mutex;
} ISRecognizer;

int CDispatcher_SendError2Router(void *d, const char *text);
int sISRecognizer_Reset(ISRecognizer *s) __asm__("FUN_00033e08");

int ISRecognizer_DeInit(ISRecognizer **pp)
{
    int ret = 0;
    ISRecognizer *s;
    register ISRecognizer *t __asm__ ("r4");

    if (pp == NULL) {
        ret = 1;
    } else if ((t = *pp) == NULL) {
        ret = 1;
    } else if (s = t, StarRec_PAL_MutexWait(t->mutex) != 0) {
        CDispatcher_SendError2Router(s->disp, "ISRecognizer_DeInit(): StarRec_PAL_MutexWait() failed.");
        ret = 1;
    } else if (sISRecognizer_Reset(s) != 0) {
        CDispatcher_SendError2Router(s->disp, "ISRecognizer_DeInit(): sISRecognizer_Reset() failed.");
        ret = 1;
    } else if (StarRec_PAL_MutexDeInit(&s->mutex) != 0) {
        CDispatcher_SendError2Router(s->disp, "ISRecognizer_DeInit(): StarRec_PAL_MutexDeInit() failed.");
        ret = 1;
    } else {
        internStarRec_PAL_free(s);
        *pp = NULL;
    }
    return ret;
}
