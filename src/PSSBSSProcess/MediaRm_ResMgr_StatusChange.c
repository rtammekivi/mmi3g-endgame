/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "mediarm_io.h"

int StarRec_PAL_MutexWait(void *m) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *m) __asm__("FUN_08048b7c");
void iofunc_notify_trigger(void *nop, int count, int index) __asm__("FUN_08047200");

int MediaRm_ResMgr_StatusChange(struct MediaRm_buf *rm, int status) __asm__("FUN_081ffd38");

int MediaRm_ResMgr_StatusChange(struct MediaRm_buf *rm, int status)
{
    int ret = 0;
    struct MediaRm_dev *dev;

    if (rm == 0 || (dev = rm->dev) == 0)
        ret = 1;
    else if (StarRec_PAL_MutexWait(dev->mutex) != 0)
        ret = 5;
    else {
        dev->avail |= status;
        iofunc_notify_trigger(dev->notify, 1, 2);
        if (StarRec_PAL_MutexSignal(dev->mutex) != 0)
            ret = 5;
    }
    return ret;
}
