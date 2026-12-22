/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spm.h"

struct SPMTrace {
    int f0[11];
    int enabled;
    void *tracer;
    void *mutex;
};

int Tracer_AddElem(void *tracer, void *a, void *b, void *c);
int SPMTrace_AddElem(struct SPMTrace *trace, void *a, void *b, void *c) __asm__("FUN_08075cb8");

int SPMTrace_AddElem(struct SPMTrace *trace, void *a, void *b, void *c)
{
    int ret = 0;
    int locked = 1;
    int valid;

    if (trace == 0 || a == 0 || b == 0) {
        ret = 1;
    } else if (trace->enabled == 1) {
        if (StarRec_PAL_MutexWait(trace->mutex) != 0) {
            ret = 1;
            locked = 0;
        } else {
            ret = Tracer_AddElem(trace->tracer, a, b, c);
        }
        valid = trace != 0;
        if (locked & valid) {
            if (StarRec_PAL_MutexSignal(trace->mutex) != 0)
                ret = 1;
        }
    }
    return ret;
}
