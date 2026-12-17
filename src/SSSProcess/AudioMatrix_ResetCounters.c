/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

int AudioMatrix_ResetCounters(struct AmxMatrix *m) __asm__("FUN_080f33a8");

int AudioMatrix_ResetCounters(struct AmxMatrix *m)
{
    struct AmxInChan *in;
    struct AmxOutChan *out;
    struct AmxExOutChan *n;
    int ret = 0;

    if (m == 0)
        ret = 1;
    else {
        m->f56 = 0;
        for (in = m->inputs; in != 0; in = in->next) {
            in->f76 = 0;
            in->f80 = 0;
        }
        for (out = m->outputs; out != 0; out = out->next) {
            out->f68 = 0;
            out->f72 = 0;
        }
        for (n = m->exoutputs; n != 0; n = n->next) {
            n->f36 = 0;
            n->f40 = 0;
        }
    }
    return ret;
}
