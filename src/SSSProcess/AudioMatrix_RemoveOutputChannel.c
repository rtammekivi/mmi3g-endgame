/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

extern const char amx_allmodes[] __asm__("d_081754ec");
int sAmxOutputChannel_SetModeNotification(struct AmxMatrix *m, struct AmxOutChan *c, const char *mode, unsigned int on) __asm__("FUN_080f54ac");
int sAmx_SetOutputLink(struct AmxMatrix *m, struct AmxInChan *c, void *out, unsigned int reset) __asm__("FUN_080f3ad8");
int sAmx_FlushQueue(struct AmxMatrix *m, void *q) __asm__("FUN_080f330c");
int MsgQueue_DeInit(struct MsgQueue **q);
void internStarRec_PAL_free(void *p);

static int sAmx_UnlinkOutput(struct AmxMatrix *m, struct AmxOutChan *c)
{
    int ret = 0;
    struct AmxInChan *l;

    if (c == 0)
        ret = 1;
    else {
        l = m->inputs;
        while (l != 0 && ret == 0) {
            ret = sAmx_SetOutputLink(m, l, c, 1);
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

int AudioMatrix_RemoveOutputChannel(struct AmxMatrix *m, struct AmxOutChan *c) __asm__("FUN_080f6898");

int AudioMatrix_RemoveOutputChannel(struct AmxMatrix *m, struct AmxOutChan *c)
{
    int ret = 0;
    struct AmxOutChan *cur;
    struct AmxOutChan *prev;
    struct AmxOutChan *d = c;

    if (m == 0)
        ret = 1;
    else if (c == 0)
        ret = 1;
    else if (StarRec_PAL_MutexWait(m->mutex) != 0)
        ret = 2;
    else {
        {
            ret = sAmxOutputChannel_SetModeNotification(m, c, amx_allmodes, 1);
            if ((ret != 0) & (ret != 3)) {} else {
                cur = m->outputs;
                prev = cur;
                ret = 3;
                while (cur != 0 && ret != 0) {
                    if (d == cur) {
                        if (prev == cur)
                            m->outputs = cur->next;
                        else
                            prev->next = cur->next;
                        ret = sAmx_UnlinkOutput(m, c);
                        if (ret == 0) {
                            ret = sAmx_FlushQueue(m, d->queue);
                            if (ret == 0) {
                                if (MsgQueue_DeInit(&cur->queue) != 0)
                                    ret = 2;
                                else {
                                    internStarRec_PAL_free(cur->name);
                                    internStarRec_PAL_free(cur);
                                }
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
