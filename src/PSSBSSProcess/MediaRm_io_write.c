/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "mediarm_io.h"

struct io_write {
    short type;
    short combine_len;
    int nbytes;
    unsigned int xtype;
};

struct MediaRm_ocb {
    struct MediaRm_dev *attr;
};

int iofunc_write_verify(struct resmgr_context *ctp, struct io_write *msg, struct MediaRm_ocb *ocb, int *nonblock) __asm__("FUN_0804863c");
void *StarRec_PAL_memcpy(void *d, const void *s, int n) __asm__("FUN_08048e38");
int StarRec_PAL_SemaSignal(void *s) __asm__("FUN_08047e24");

int MediaRm_io_write(struct resmgr_context *ctp, struct io_write *msg, struct MediaRm_ocb *ocb) __asm__("FUN_081fefb0");

int MediaRm_io_write(struct resmgr_context *ctp, struct io_write *msg, struct MediaRm_ocb *ocb)
{
    int ret = 0;
    int nonblock = 0;
    void *data = 0;
    int len = 0;
    struct MediaRm_dev *dev;
    struct MediaRm_buf *buf;

    if (ocb == 0) {
        ret = 22;
        goto out;
    }
    if ((dev = ocb->attr) == 0) {
        ret = 22;
        goto out;
    }
    if ((buf = dev->buf) == 0) {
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
    ret = iofunc_write_verify(ctp, msg, ocb, &nonblock);
    if (ret != 0)
        goto out;
    if ((unsigned char)msg->xtype != 0)
        ret = 89;
    else if (MediaRm_RingReserve(buf->wring, &data, msg->nbytes, &len) != 14) {
        dev->wdone = 0;
        dev->wnbytes = msg->nbytes;
        dev->woff = 16;
        StarRec_PAL_memcpy(&dev->wctp, ctp, sizeof(dev->wctp));
        ret = 89;
        if (StarRec_PAL_SemaSignal(dev->wsema) == 0)
            ret = 0x80000000;
    }
out:
    return ret;
}
