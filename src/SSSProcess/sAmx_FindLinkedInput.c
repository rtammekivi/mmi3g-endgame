/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

int sAmx_FindLinkedInput(struct AmxMatrix *m, void *out, struct AmxInChan **in) __asm__("FUN_080f5420");

int sAmx_FindLinkedInput(struct AmxMatrix *m, void *out, struct AmxInChan **in)
{
    int ret = 3;
    struct AmxInChan *c;
    struct AmxLink *l;

    if (m == 0)
        ret = 1;
    else if (out == 0)
        ret = 1;
    else if (in == 0)
        ret = 1;
    else if (*in != 0)
        ret = 1;
    else {
        c = m->inputs;
        while (c != 0 && ret != 0) {
            l = c->links;
            while (l != 0 && ret != 0) {
                if (out == l->out) {
                    *in = c;
                    ret = 0;
                } else
                    l = l->next;
            }
            if (ret != 0)
                c = c->next;
        }
    }
    return ret;
}
