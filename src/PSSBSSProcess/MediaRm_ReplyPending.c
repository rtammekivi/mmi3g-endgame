/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "mediarm_io.h"

int MsgReply(int rcvid, int status, const void *msg, int size) __asm__("FUN_08049110");

void MediaRm_ReplyPending(struct MediaRm_dev *dev) __asm__("FUN_081fed0c");

void MediaRm_ReplyPending(struct MediaRm_dev *dev)
{
    void *data = 0;
    int len = 0;
    struct MediaRm_buf *buf;

    if (dev == 0 || (buf = dev->buf) == 0 || dev->pending == 0)
        return;
    if (MediaRm_RingGet(buf->ring, &data, dev->nbytes, &len) != 0)
        len = 0;
    MediaRm_ReplyData(dev, &dev->ctp, data, len);
    MediaRm_RingRelease(buf->ring);
    if (MsgReply(dev->ctp.rcvid, dev->ctp.status, 0, 0) != -1)
        dev->pending = 0;
}
