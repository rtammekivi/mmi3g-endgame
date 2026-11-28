/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "mediarm_io.h"

int MsgReply(int rcvid, int status, const void *msg, int size) __asm__("FUN_08049110");
int StarRec_PAL_MutexWait(void *m) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *m) __asm__("FUN_08048b7c");
void *StarRec_PAL_memcpy(void *d, const void *s, int n) __asm__("FUN_08048e38");

void MediaRm_ReplyPending(struct MediaRm_dev *dev) __asm__("FUN_081fed0c");

void MediaRm_ReplyPending(struct MediaRm_dev *dev)
{
    void *data = 0;
    int len = 0;
    struct MediaRm_buf *buf;
    struct resmgr_context ctp;

    if (dev == 0 || (buf = dev->buf) == 0 || StarRec_PAL_MutexWait(dev->mutex) != 0)
        return;
    if (dev->pending == 0) {
        StarRec_PAL_MutexSignal(dev->mutex);
        return;
    }
    if (MediaRm_RingGet(buf->ring, &data, dev->nbytes, &len) != 0)
        len = 0;
    StarRec_PAL_memcpy(&ctp, &dev->ctp, sizeof(ctp));
    dev->pending = 0;
    StarRec_PAL_MutexSignal(dev->mutex);
    MediaRm_ReplyData(dev, &ctp, data, len);
    MediaRm_RingRelease(buf->ring);
    MsgReply(ctp.rcvid, ctp.status, 0, 0);
}
