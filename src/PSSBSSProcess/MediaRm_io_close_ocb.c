/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "mediarm_io.h"

struct MediaRm_ocb {
    struct MediaRm_dev *attr;
};

struct ctp_info {
    int rcvid;
    unsigned int nd;
    unsigned int srcnd;
    int pid;
    int tid;
    int chid;
    int scoid;
    int coid;
};

void iofunc_notify_remove(struct resmgr_context *ctp, void *nop) __asm__("FUN_08047f90");
int iofunc_close_ocb_default(struct resmgr_context *ctp, void *reserved, struct MediaRm_ocb *ocb) __asm__("FUN_08048578");
int MsgError(int rcvid, int err) __asm__("FUN_080478ac");
int StarRec_PAL_MutexWait(void *m) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *m) __asm__("FUN_08048b7c");

int MediaRm_io_close_ocb(struct resmgr_context *ctp, void *reserved, struct MediaRm_ocb *ocb) __asm__("FUN_081ff894");
void a2dp_absvol_stream(int on);

static int MediaRm_DropParked(struct MediaRm_dev *dev, struct resmgr_context *ctp, int same_rcvid)
{
    struct ctp_info *a = (struct ctp_info *)&dev->ctp;
    struct ctp_info *b = (struct ctp_info *)ctp;
    int rcvid = 0;

    if (StarRec_PAL_MutexWait(dev->mutex) != 0)
        return 0;
    if (dev->pending != 0 && (same_rcvid ? a->rcvid == b->rcvid : a->scoid == b->scoid && a->coid == b->coid)) {
        rcvid = a->rcvid;
        dev->pending = 0;
    }
    StarRec_PAL_MutexSignal(dev->mutex);
    return rcvid;
}

int MediaRm_io_unblock(struct resmgr_context *ctp, void *msg, struct MediaRm_ocb *ocb)
{
    struct MediaRm_dev *dev;
    int rcvid;

    if (ocb != 0 && ctp != 0 && (dev = ocb->attr) != 0 && (rcvid = MediaRm_DropParked(dev, ctp, 1)) != 0)
        MsgError(rcvid, 4);
    return 0x80000000;
}

int MediaRm_io_close_ocb(struct resmgr_context *ctp, void *reserved, struct MediaRm_ocb *ocb)
{
    int (*close_ocb)(struct resmgr_context *, void *, struct MediaRm_ocb *) = iofunc_close_ocb_default;
    struct MediaRm_dev *dev;
    int rcvid;

    if (ocb == 0)
        return 22;
    if ((dev = ocb->attr) == 0)
        return 22;
    if (dev->buf == 0)
        return 22;
    if (ctp == 0)
        return 22;
    if ((rcvid = MediaRm_DropParked(dev, ctp, 0)) != 0)
        MsgError(rcvid, 9);
    iofunc_notify_remove(ctp, dev->notify);
    rcvid = close_ocb(ctp, reserved, ocb);
    if (dev->buf->wring == 0 && *(unsigned short *)((char *)dev + 16) == 0)
        a2dp_absvol_stream(0);
    return rcvid;
}
