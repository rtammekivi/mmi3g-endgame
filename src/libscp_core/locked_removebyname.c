#include "scp.h"

int sQueue_RemoveByName(StarRec_PAL_Mutex *o, const char *name, void **p) __asm__("FUN_000175b4");
int sLocked_RemoveByName(StarRec_PAL_Mutex *o, const char *name, void **out) __asm__("FUN_000178c4");

int sLocked_RemoveByName(StarRec_PAL_Mutex *o, const char *name, void **out)
{
    register int ret __asm__ ("r8");
    register void **p __asm__ ("r10") = out;

    if (o == NULL || name == NULL || p == NULL || *p != NULL) {
        ret = 1;
    } else {
        ret = 3;
        if (StarRec_PAL_MutexWait(*o) == 0) {
            ret = sQueue_RemoveByName(o, name, p);
            if (StarRec_PAL_MutexSignal(*o) != 0) {
                ret = 3;
            }
        }
    }
    return ret;
}
