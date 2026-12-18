/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

void internStarRec_PAL_free(void *p);

int sAmx_SetOutputLink(struct AmxMatrix *m, struct AmxInChan *c, void *out, unsigned int reset) __asm__("FUN_080f3ad8");

int sAmx_SetOutputLink(struct AmxMatrix *m, struct AmxInChan *c, void *out, unsigned int reset)
{
    int ret = 3;
    struct AmxLink *l;
    struct AmxLink *prev;
    struct AmxLink *n;

    if (m == 0)
        ret = 1;
    else if (c == 0)
        ret = 1;
    else if (out == 0)
        ret = 1;
    else if (reset > 1)
        ret = 1;
    else {
        l = c->links;
        prev = l;
        while (l != 0 && ret != 0) {
            if (l->out == out)
                ret = 0;
            else {
                prev = l;
                l = l->next;
            }
        }
        if (reset == 0) {
            if (ret == 3) {
                ret = 0;
                n = internStarRec_PAL_calloc(1, sizeof(struct AmxLink));
                if (n == 0)
                    ret = 6;
                else {
                    n->out = out;
                    n->next = c->links;
                    c->links = n;
                }
            } else
                ret = 2;
        } else if (ret == 0 && l != 0) {
            if (prev == l)
                c->links = l->next;
            else
                prev->next = l->next;
            internStarRec_PAL_free(l);
        }
    }
    return ret;
}
