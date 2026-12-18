/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "mediarm_io.h"
#include "mediarm_ext.h"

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
int StarRec_PAL_MutexWait(void *m) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *m) __asm__("FUN_08048b7c");
int MsgError(int rcvid, int err) __asm__("FUN_080478ac");
int a2dp_dbg_read(struct MediaRm_dev *dev, int parked, int pid, int tid, char *line);
void a2dp_dbg_eof(struct MediaRm_dev *dev, int parked, int pid, int tid);
void a2dp_dbg_write(const char *line, int n);

int MediaRm_io_read(struct resmgr_context *ctp, struct io_read *msg, struct MediaRm_ocb *ocb) __asm__("FUN_081fedb0");

int MediaRm_io_read(struct resmgr_context *ctp, struct io_read *msg, struct MediaRm_ocb *ocb)
{
    int ret = 0;
    int nonblock = 0;
    void *data = 0;
    int len = 0;
    int n;
    int old;
    char line[256];
    struct MediaRm_dev *dev;
    struct MediaRm_buf *buf;
    struct MediaRm_ext *st;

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
    if (StarRec_PAL_MutexWait(dev->mutex) != 0) {
        ret = 14;
        goto out;
    }
    st = MediaRm_Ext(dev);
    if (st != 0) {
        st->reader = ocb;
        if (st->ended || st->stopped == ocb) {
            StarRec_PAL_MutexSignal(dev->mutex);
            a2dp_dbg_eof(dev, 0, ((int *)ctp)[3], ((int *)ctp)[4]);
            ctp->status = 0;
            ret = 0;
            goto out;
        }
    }
    if (MediaRm_RingGet(buf->ring, &data, msg->nbytes, &len) == 14) {
        StarRec_PAL_MutexSignal(dev->mutex);
        goto out;
    }
    if (len == 0 && buf->state != 1) {
        StarRec_PAL_MutexSignal(dev->mutex);
        a2dp_dbg_eof(dev, 0, ((int *)ctp)[3], ((int *)ctp)[4]);
        ctp->status = 0;
        ret = 0;
    } else if (len == 0) {
        old = dev->pending != 0 ? dev->ctp.rcvid : 0;
        StarRec_PAL_memcpy(&dev->ctp, ctp, sizeof(dev->ctp));
        dev->nbytes = msg->nbytes;
        dev->pending = 1;
        n = a2dp_dbg_read(dev, 1, ((int *)ctp)[3], ((int *)ctp)[4], line);
        StarRec_PAL_MutexSignal(dev->mutex);
        if (old != 0)
            MsgError(old, 16);
        a2dp_dbg_write(line, n);
        ret = 0x80000000;
    } else {
        n = a2dp_dbg_read(dev, 0, ((int *)ctp)[3], ((int *)ctp)[4], line);
        StarRec_PAL_MutexSignal(dev->mutex);
        a2dp_dbg_write(line, n);
        ret = MediaRm_ReplyData(dev, ctp, data, len);
        if (MediaRm_RingRelease(buf->ring) != 0)
            ret = 89;
    }
out:
    return ret;
}
