/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

int AudioMatrix_FindInput(struct AmxMatrix *m, const char *name, struct AmxInChan **out) __asm__("FUN_080f2b3c");

int AudioMatrix_FindInput(struct AmxMatrix *m, const char *name, struct AmxInChan **out)
{
    int ret = 3;
    struct AmxInChan *p;

    if (m == 0)
        ret = 1;
    else if (name == 0)
        ret = 1;
    else if (*name == 0)
        ret = 1;
    else if (out == 0)
        ret = 1;
    else {
        p = m->inputs;
        while (p != 0 && ret != 0) {
            if (StarRec_PAL_strcmp(name, p->name) == 0) {
                *out = p;
                ret = 0;
            } else
                p = p->next;
        }
    }
    return ret;
}
