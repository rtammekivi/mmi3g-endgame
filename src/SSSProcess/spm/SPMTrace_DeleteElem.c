/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spm.h"

struct SPMTrace {
    int f0[11];
    int enabled;
    void *tracer;
    void *mutex;
};

int Tracer_DeleteElem(void *tracer, void *a, void *b);
int SPMTrace_DeleteElem(struct SPMTrace *trace, void *a, void *b) __asm__("FUN_08075c2c");

int SPMTrace_DeleteElem(struct SPMTrace *trace, void *a, void *b)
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
            ret = Tracer_DeleteElem(trace->tracer, a, b);
        }
        valid = trace != 0;
        if (locked & valid) {
            if (StarRec_PAL_MutexSignal(trace->mutex) != 0)
                ret = 1;
        }
    }
    return ret;
}
