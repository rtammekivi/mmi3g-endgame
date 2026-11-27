/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "cvc.h"

void *internStarRec_PAL_malloc(unsigned int size) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int audio_sink_register(struct cvc_dev *sink) __asm__("FUN_081efeb8");
int audio_sink_enable(struct cvc_dev *sink, int mask) __asm__("FUN_081eff24");
int bt_coreRegister(struct cvc_core *r, unsigned char flags) __asm__("FUN_081ea5f8");

int cvc_open(struct cvc_dev **pdev, void (*callback)(struct cvc_dev *dev, void *ev), void *ctx) __asm__("FUN_08200cd4");

int cvc_open(struct cvc_dev **pdev, void (*callback)(struct cvc_dev *dev, void *ev), void *ctx)
{
    int ret = 0;

    if (pdev == 0)
        return 4;
    if (*pdev != 0)
        return 4;
    *pdev = internStarRec_PAL_malloc(sizeof(struct cvc_dev));
    if (*pdev == 0)
        ret = 1;
    else {
        struct cvc_dev *dev = *pdev;

        dev->ctx = ctx;
        dev->self = dev;
        dev->callback = callback;
        (*pdev)->sinkCallback = (void (*)(const unsigned char *))cvc_nop;
        (*pdev)->f2c = 0;
        (*pdev)->f4 = 0;
        (*pdev)->f0 = 0;
        if (audio_sink_register(*pdev) != 0) {
            internStarRec_PAL_free(*pdev);
            ret = 1;
            *pdev = 0;
        } else if (audio_sink_enable(*pdev, 0xffff) != 0) {
            internStarRec_PAL_free(*pdev);
            ret = 1;
            *pdev = 0;
        } else {
            cvc_current = *pdev;
            (*pdev)->core.f8 = 0;
            (*pdev)->core.fc = 0;
            (*pdev)->core.handler = cvc_event;
            (*pdev)->core.f14 = 0;
            bt_coreRegister(&(*pdev)->core, 1);
        }
    }
    return ret;
}

