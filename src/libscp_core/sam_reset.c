#include "scp.h"

typedef struct SAMState {
    StarRec_PAL_Mutex mutex;
    int a4[5];
    StarRec_PAL_Thread thread;
    int restarts;
    StarRec_PAL_Sema sema;
} SAMState;

int sSAM_Restart(SAMState *sam) __asm__("FUN_00020e70") __attribute__((visibility("hidden")));

int SAM_Reset(SAMState *s)
{
    int ret = 0;
    int tmp = 0;

    if (s == NULL) {
        ret = 1;
    } else {
        if (s->thread != NULL) {
            if (StarRec_PAL_ThreadWait(s->thread, (int)&tmp) != 0 || StarRec_PAL_ThreadDeInit(&s->thread) != 0) {
                ret = 3;
            } else {
                s->thread = NULL;
            }
        }
        if (ret == 0) {
            if (StarRec_PAL_ThreadInit(&s->thread, "sSAM_ResetThread", 3) != 0) {
                ret = 3;
            } else if (StarRec_PAL_ThreadCreate(s->thread, (StarRec_PAL_ThreadFunc)sSAM_Restart, s) != 0) {
                StarRec_PAL_ThreadDeInit(&s->thread);
                ret = 3;
            } else if (StarRec_PAL_SemaWait(s->sema) != 0) {
                StarRec_PAL_ThreadDeInit(&s->thread);
                ret = 3;
            }
            if (ret != 0) {
                StarRec_PAL_ThreadDeInit(&s->thread);
                s->thread = NULL;
            }
        }
    }
    return ret;
}
