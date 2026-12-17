/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

extern const char amx_allmodes[] __asm__("d_081754ec");
int sAmxInputChannel_SetModeNotification(struct AmxMatrix *m, struct AmxInChan *c, const char *mode, unsigned int on) __asm__("FUN_080f3f7c");
int sAmxInputChannel_StatHdrFree(struct AmxMatrix *m, struct AmxStatHdr **pp) __asm__("FUN_080f3134");
void internStarRec_PAL_free(void *p);

static int sAmx_FreeLinks(struct AmxInChan *c)
{
    int ret = 0;
    struct AmxLink *l;

    if (c == 0)
        ret = 1;
    else {
        while (c->links != 0) {
            l = c->links;
            c->links = l->next;
            internStarRec_PAL_free(l);
        }
        while (c->exlinks != 0) {
            l = c->exlinks;
            c->exlinks = l->next;
            internStarRec_PAL_free(l);
        }
    }
    return ret;
}

int AudioMatrix_RemoveInputChannel(struct AmxMatrix *m, struct AmxInChan *c) __asm__("FUN_080f656c");

int AudioMatrix_RemoveInputChannel(struct AmxMatrix *m, struct AmxInChan *c)
{
    int ret = 0;
    struct AmxInChan *cur;
    struct AmxInChan *prev;
    struct AmxInChan *x = c;

    if (m == 0)
        ret = 1;
    else if (c == 0)
        ret = 1;
    else if (StarRec_PAL_MutexWait(m->mutex) != 0)
        ret = 2;
    else {
        {
            ret = sAmxInputChannel_SetModeNotification(m, c, amx_allmodes, 1);
            if ((ret != 0) & (ret != 3)) {} else {
                cur = m->inputs;
                prev = cur;
                ret = 3;
                while (cur != 0 && ret == 3) {
                    if (x == cur) {
                        ret = 0;
                        if (prev == cur)
                            m->inputs = cur->next;
                        else
                            prev->next = cur->next;
                        if (sAmx_FreeLinks(x) != 0)
                            ret = 2;
                        else {
                            if (cur->stathdr != 0 && cur->stathdr->refs == 0) {
                                if (sAmxInputChannel_StatHdrFree(m, &cur->stathdr) != 0)
                                    ret = 2;
                            }
                            if (ret == 0) {
                                internStarRec_PAL_free(cur->name);
                                internStarRec_PAL_free(cur);
                            }
                        }
                    } else {
                        prev = cur;
                        cur = cur->next;
                    }
                }
            }
            if (StarRec_PAL_MutexSignal(m->mutex) != 0)
                ret = 2;
        }
    }
    return ret;
}
