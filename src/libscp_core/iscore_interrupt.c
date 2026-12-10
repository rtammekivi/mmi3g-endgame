#include "scp.h"

typedef struct ISCoreInt {
    int a0[4];
    StarRec_PAL_Thread thread;
    StarRec_PAL_Sema sema;
} ISCoreInt;

int sISCore_AbortThread(void *arg) __asm__("FUN_0002d62c") __attribute__((visibility("hidden")));
int sISCore_Interrupt(ISCoreInt *c) __asm__("FUN_0002cf0c");

int sISCore_Interrupt(ISCoreInt *c)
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
            if (StarRec_PAL_ThreadInit(&c->thread, "sISCore_AbortThread", 3) != 0) {
                ret = 7;
            } else if (StarRec_PAL_ThreadCreate(c->thread, sISCore_AbortThread, c) != 0) {
                ret = 7;
            } else if (StarRec_PAL_SemaWait(c->sema) != 0) {
                ret = 7;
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
