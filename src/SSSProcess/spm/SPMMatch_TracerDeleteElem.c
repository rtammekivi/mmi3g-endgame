/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "match.h"

int Tracer_DeleteElem(void *tracer, const char *group, const char *name);
int SPMMatch_TracerDeleteElem(struct SPMMatcher *matcher, const char *group, const char *name) __asm__("FUN_0807c874");

int SPMMatch_TracerDeleteElem(struct SPMMatcher *matcher, const char *group, const char *name)
{
    int ret = 0;
    int locked = 1;

    if (matcher == 0 || group == 0 || name == 0) {
        ret = 1;
    } else if (matcher->tracing == 1) {
        if (StarRec_PAL_MutexWait(matcher->traceMutex) != 0) {
            ret = 1;
            locked = 0;
        } else {
            ret = Tracer_DeleteElem(matcher->tracer, group, name);
        }
        if (locked == 1 && StarRec_PAL_MutexSignal(matcher->traceMutex) != 0)
            ret = 1;
    }
    return ret;
}
