/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

int AudioMatrix_HasInput(struct AmxMatrix *m, struct AmxInChan *c) __asm__("FUN_080f28c8");
int sAmxInputChannel_StatHdrFree(struct AmxMatrix *m, struct AmxStatHdr **pp) __asm__("FUN_080f3134");
int StarRec_PAL_SemaSignal(void *s);
void MemMgr_Free__(void *mm, void **p);

int sAmx_MsgFree(struct AmxMatrix *m, char *body) __asm__("FUN_080f320c");

int sAmx_MsgFree(struct AmxMatrix *m, char *body)
{
    int ret = 0;
    int unused = 0;
    void *p = 0;
    struct AmxMsg *h;

    if (m == 0)
        ret = 1;
    else if (body == 0)
        ret = 1;
    else {
        h = (struct AmxMsg *)(body - sizeof(struct AmxMsg));
        if (--h->state == 0) {
            if (h->owner != 0) {
                if (h->stathdr != 0 && h->stathdr->refs != 0)
                    h->stathdr->refs--;
                ret = AudioMatrix_HasInput(m, h->owner);
                switch (ret) {
                case 0:
                    if (h->owner->mode == 0 && h->release != 0)
                        ((AmxReleaseFn)h->release)((void *)h->arg);
                    if (h->stathdr != 0 && h->stathdr->refs == 0 && h->owner->stathdr != h->stathdr)
                        unused = 1;
                    break;
                case 3:
                    if (h->stathdr != 0 && h->stathdr->refs == 0)
                        unused = 1;
                    ret = 0;
                    break;
                }
                if (ret == 0 && unused)
                    ret = sAmxInputChannel_StatHdrFree(m, &h->stathdr);
            } else if (h->type == 2) {
                if (StarRec_PAL_SemaSignal(m->sema) != 0)
                    ret = 2;
            }
            p = (char *)h - h->prefix;
            MemMgr_Free__(m->memmgr, &p);
        }
    }
    return ret;
}
