/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

int sAmx_ResetTrace(struct AmxMatrix *m) __asm__("FUN_080f33a8");

int sAmx_ResetTrace(struct AmxMatrix *m)
{
    struct AmxInChan *in;
    struct AmxOutChan *out;
    struct AmxExOutChan *n;
    int ret = 0;

    if (m == 0)
        ret = 1;
    else {
        m->traceperiod = 0;
        for (in = m->inputs; in != 0; in = in->next) {
            in->trace = 0;
            in->tracecnt = 0;
        }
        for (out = m->outputs; out != 0; out = out->next) {
            out->trace = 0;
            out->tracecnt = 0;
        }
        for (n = m->exoutputs; n != 0; n = n->next) {
            n->trace = 0;
            n->tracecnt = 0;
        }
    }
    return ret;
}
