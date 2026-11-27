/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "mediarm_io.h"

int StarRec_PAL_SemaWait(void *s) __asm__("FUN_08047dd0");
int resmgr_msgread(struct resmgr_context *ctp, void *msg, int size, int offset) __asm__("FUN_08047238");
int MsgReply(int rcvid, int status, const void *msg, int size) __asm__("FUN_08049110");

void *MediaRm_WriterThread(void *arg) __asm__("FUN_081fee8c");

void *MediaRm_WriterThread(void *arg)
{
    struct MediaRm_dev *dev = 0;
    void *data = 0;
    int len = 0;
    int err = 0;
    struct MediaRm_buf *buf;

    dev = arg;
    if (dev == 0 || (buf = dev->buf) == 0)
        goto out;
    while (dev->wstop == 0) {
        if (StarRec_PAL_SemaWait(dev->wsema) != 0)
            err = 5;
        else if (dev->wstop != 1) {
            while (dev->wdone < dev->wnbytes && err == 0) {
                if (MediaRm_RingReserve(buf->wring, &data, dev->wnbytes - dev->wdone, &len) != 0)
                    err = 5;
                else if (len != resmgr_msgread(&dev->wctp, data, len, dev->woff))
                    err = 5;
                else if (MediaRm_RingCommit(buf->wring) != 0)
                    err = 5;
                else {
                    dev->wdone += len;
                    dev->woff += len;
                }
            }
            if (err == 0) {
                (&dev->wctp)->status = dev->wdone;
                dev->flags |= 5;
                if (MsgReply(dev->wctp.rcvid, dev->wdone, 0, 0) == -1)
                    err = 89;
                else {
                    dev->wdone = 0;
                    dev->wnbytes = 0;
                    dev->woff = 0;
                }
            }
        }
        if (err != 0)
            break;
    }
out:
    return 0;
}

