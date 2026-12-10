#include "scp.h"

typedef struct ISCoreFin {
    int a0[6];
    StarRec_PAL_Thread thread;
    StarRec_PAL_Sema sema;
    int a32;
    int state;
} ISCoreFin;

int sISCore_FinishThread(void *arg) __asm__("FUN_0002d27c") __attribute__((visibility("hidden")));
int sISCore_Finish(ISCoreFin *c) __asm__("FUN_0002d078");

int sISCore_Finish(ISCoreFin *c)
{
    int ret = 0;
    int tmp = 0;

    if (c == NULL) {
        ret = 1;
    } else {
        if (c->thread != NULL) {
            if (StarRec_PAL_ThreadWait(c->thread, (int)&tmp) != 0) {
                ret = 7;
            } else if (StarRec_PAL_ThreadDeInit(&c->thread) != 0) {
                ret = 7;
            } else {
                c->thread = NULL;
            }
        }
        if (ret == 0) {
            if (StarRec_PAL_ThreadInit(&c->thread, "sISCore_FinishThread", 3) != 0) {
                ret = 7;
            } else if (StarRec_PAL_ThreadCreate(c->thread, sISCore_FinishThread, c) != 0) {
                ret = 7;
            } else if (StarRec_PAL_SemaWait(c->sema) != 0) {
                ret = 7;
            } else {
                c->state = 2;
            }
            if (ret != 0) {
                if (c->thread != NULL) {
                    StarRec_PAL_ThreadDeInit(&c->thread);
                    c->thread = NULL;
                }
            }
        }
    }
    return ret;
}
