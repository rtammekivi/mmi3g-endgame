/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "mediarm_io.h"

struct io_read {
    short type;
    short combine_len;
    int nbytes;
    unsigned int xtype;
};

struct MediaRm_ocb {
    struct MediaRm_dev *attr;
};

int iofunc_read_verify(struct resmgr_context *ctp, struct io_read *msg, struct MediaRm_ocb *ocb, int *nonblock) __asm__("FUN_080482d8");
void *StarRec_PAL_memcpy(void *d, const void *s, int n) __asm__("FUN_08048e38");

int MediaRm_io_read(struct resmgr_context *ctp, struct io_read *msg, struct MediaRm_ocb *ocb) __asm__("FUN_081fedb0");

int MediaRm_io_read(struct resmgr_context *ctp, struct io_read *msg, struct MediaRm_ocb *ocb)
{
    int ret = 0;
    int nonblock = 0;
    void *data = 0;
    int len = 0;
    struct MediaRm_dev *dev;
    struct MediaRm_buf *buf;

    ret = 22;
    if (ocb == 0)
        goto out;
    if ((dev = ocb->attr) == 0)
        goto out;
    if ((buf = dev->buf) == 0)
        goto out;
    if (ctp == 0)
        goto out;
    if (msg == 0)
        goto out;
    ret = iofunc_read_verify(ctp, msg, ocb, &nonblock);
    if (ret != 0)
        goto out;
    if ((unsigned char)msg->xtype != 0) {
        ret = 89;
        goto out;
    }
    if (MediaRm_RingGet(buf->ring, &data, msg->nbytes, &len) == 14)
        goto out;
    if (len == 0) {
        dev->pending = 1;
        StarRec_PAL_memcpy(&dev->ctp, ctp, sizeof(dev->ctp));
        ret = 0x80000000;
        dev->nbytes = msg->nbytes;
    } else {
        ret = MediaRm_ReplyData(dev, ctp, data, len);
        if (MediaRm_RingRelease(buf->ring) != 0)
            ret = 89;
    }
out:
    return ret;
}
