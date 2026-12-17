/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

extern const char amx_allmodes[] __asm__("d_081754ec");
int sAmxExOutputChannel_SetModeNotification(struct AmxMatrix *m, struct AmxExOutChan *c, const char *mode, unsigned int on) __asm__("FUN_080f5d3c");
int sAmx_SetExOutputLink(struct AmxMatrix *m, struct AmxInChan *c, void *out, unsigned int reset) __asm__("FUN_080f3b9c");
void internStarRec_PAL_free(void *p);

static int sAmx_UnlinkExOutput(struct AmxMatrix *m, struct AmxExOutChan *c)
{
    int ret = 0;
    struct AmxInChan *l;

    if (c == 0)
        ret = 1;
    else {
        l = m->inputs;
        while (l != 0 && ret == 0) {
            ret = sAmx_SetExOutputLink(m, l, c, 1);
            if (ret == 0)
                l = l->next;
            else if (ret == 3) {
                ret = 0;
                l = l->next;
            }
        }
    }
    return ret;
}

int AudioMatrix_RemoveExOutputChannel(struct AmxMatrix *m, struct AmxExOutChan *c) __asm__("FUN_080f6b34");

int AudioMatrix_RemoveExOutputChannel(struct AmxMatrix *m, struct AmxExOutChan *c)
{
    int ret = 0;
    struct AmxExOutChan *cur;
    struct AmxExOutChan *prev;
    struct AmxExOutChan *d = c;

    if (m == 0)
        ret = 1;
    else if (c == 0)
        ret = 1;
    else if (StarRec_PAL_MutexWait(m->mutex) != 0)
        ret = 2;
    else {
        {
            ret = sAmxExOutputChannel_SetModeNotification(m, c, amx_allmodes, 1);
            if ((ret != 0) & (ret != 3)) {} else {
                cur = m->exoutputs;
                prev = cur;
                ret = 3;
                while (cur != 0 && ret != 0) {
                    if (d == cur) {
                        if (prev == cur)
                            m->exoutputs = cur->next;
                        else
                            prev->next = cur->next;
                        ret = sAmx_UnlinkExOutput(m, c);
                        if (ret == 0) {
                            internStarRec_PAL_free(cur->name);
                            internStarRec_PAL_free(cur);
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
