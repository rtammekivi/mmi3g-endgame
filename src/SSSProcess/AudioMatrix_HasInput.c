/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

int AudioMatrix_HasInput(struct AmxMatrix *m, struct AmxInChan *c) __asm__("FUN_080f28c8");

int AudioMatrix_HasInput(struct AmxMatrix *m, struct AmxInChan *c)
{
    int ret = 3;
    struct AmxInChan *p;

    if (m == 0)
        ret = 1;
    else if (c == 0)
        ret = 1;
    else {
        p = m->inputs;
        while (p != 0 && ret != 0) {
            if (c == p)
                ret = 0;
            else
                p = p->next;
        }
    }
    return ret;
}
