/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "mediarm_io.h"

struct MediaRm_ocb {
    struct MediaRm_dev *attr;
};

int StarRec_PAL_MutexWait(void *m) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *m) __asm__("FUN_08048b7c");
int iofunc_notify(struct resmgr_context *ctp, void *msg, void *nop, int trig, const int *counts, int *armed) __asm__("FUN_08047cf0");

int MediaRm_io_notify(struct resmgr_context *ctp, void *msg, struct MediaRm_ocb *ocb) __asm__("FUN_081ff7f4");

int MediaRm_io_notify(struct resmgr_context *ctp, void *msg, struct MediaRm_ocb *ocb)
{
    int ret = 0;
    int trig = 0;
    struct MediaRm_dev *dev;

    if (ocb == 0 || (dev = ocb->attr) == 0 || dev->buf == 0) {
        ret = 22;
        goto out;
    }
    if (ctp == 0) {
        ret = 22;
        goto out;
    }
    if (msg == 0) {
        ret = 22;
        goto out;
    }
    if (StarRec_PAL_MutexWait(dev->mutex) != 0)
        ret = 14;
    else {
        if (dev->avail != 0)
            trig = 0x40000000;
        if (StarRec_PAL_MutexSignal(dev->mutex) != 0)
            ret = 14;
        else
            ret = iofunc_notify(ctp, msg, dev->notify, trig, 0, 0);
    }
out:
    return ret;
}
