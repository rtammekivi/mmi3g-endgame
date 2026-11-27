/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "mediarm_io.h"

void dispatch_unblock(void *ctp) __asm__("FUN_08046f7c");
void dispatch_context_free(void *ctp) __asm__("FUN_08048460");
int resmgr_detach(void *dpp, int id, unsigned int flags) __asm__("FUN_080487a8");
int dispatch_destroy(void *dpp) __asm__("FUN_08047ba0");
int StarRec_PAL_ThreadWait(void *t, int *status) __asm__("FUN_080472fc");
int StarRec_PAL_ThreadDeInit(void **t) __asm__("FUN_08046a58");
int StarRec_PAL_SemaDeInit(void **s) __asm__("FUN_080480a8");
int StarRec_PAL_SemaSignal(void *s) __asm__("FUN_08047e24");
int StarRec_PAL_MutexDeInit(void **m) __asm__("FUN_08046924");
int MediaRm_RingDeInit(void **ring) __asm__("FUN_0822fbb4");
int MediaRm_WRingDeInit(void **ring) __asm__("FUN_08230020");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

int MediaRm_ResMgr_DeInit(struct MediaRm_buf *rm) __asm__("FUN_081ff8e8");

int MediaRm_ResMgr_DeInit(struct MediaRm_buf *rm)
{
    int ret = 0;
    int status = 0;
    struct MediaRm_dev *dev;

    if (rm == 0 || (dev = rm->dev) == 0) {
        ret = 1;
        goto out;
    }
    if (dev->ctpp != 0) {
        if (dev->thread != 0) {
            dev->stop = 1;
            dispatch_unblock(dev->ctpp);
            if (StarRec_PAL_ThreadWait(dev->thread, &status) != 0)
                ret = 5;
            else {
                dev->stop = 0;
                if (StarRec_PAL_ThreadDeInit(&dev->thread) != 0)
                    ret = 5;
            }
        }
        dispatch_context_free(dev->ctpp);
        dev->ctpp = 0;
    }
    if (dev->dpp != 0) {
        if (dev->resid != -1) {
            if (resmgr_detach(dev->dpp, dev->resid, 0) != 0)
                ret = 5;
            else
                dev->resid = -1;
        }
        if (dispatch_destroy(dev->dpp) != 0)
            ret = 5;
        else
            dev->dpp = 0;
    }
    if (dev->sema != 0 && StarRec_PAL_SemaDeInit(&dev->sema) != 0)
        ret = 5;
    if (rm->ring != 0 && MediaRm_RingDeInit(&rm->ring) != 0)
        ret = 5;
    if (rm->wring != 0 && MediaRm_WRingDeInit(&rm->wring) != 0)
        ret = 5;
    dev->wstop = 1;
    if (StarRec_PAL_SemaSignal(dev->wsema) != 0)
        ret = 5;
    if (StarRec_PAL_ThreadWait(dev->wthread, &status) != 0 || StarRec_PAL_ThreadDeInit(&dev->wthread) != 0)
        ret = 5;
    if (StarRec_PAL_SemaDeInit(&dev->wsema) != 0)
        ret = 5;
    if (StarRec_PAL_MutexDeInit(&dev->mutex) != 0)
        ret = 5;
    internStarRec_PAL_free(dev);
    rm->dev = 0;
out:
    return ret;
}
