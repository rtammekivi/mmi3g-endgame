/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "mediarm_io.h"
#include "mediarm_ext.h"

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
int MsgReply(int rcvid, int status, const void *msg, int size) __asm__("FUN_08049110");
int StarRec_PAL_MutexWait(void *m) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *m) __asm__("FUN_08048b7c");

int MediaRm_io_close_ocb(struct resmgr_context *ctp, void *reserved, struct MediaRm_ocb *ocb) __asm__("FUN_081ff894");
void a2dp_absvol_car(void *mgr, unsigned int dcmd);
void a2dp_dbg_conn(const char *tag, int a, int b, int c);
void a2dp_dbg_eof(struct MediaRm_dev *dev, int parked, int pid, int tid);

static int MediaRm_DropParked(struct MediaRm_dev *dev, struct resmgr_context *ctp, int same_rcvid, void *ocb, int *was_reader)
{
    struct ctp_info *a = (struct ctp_info *)&dev->ctp;
    struct ctp_info *b = (struct ctp_info *)ctp;
    struct MediaRm_ext *st;
    int rcvid = 0;

    if (StarRec_PAL_MutexWait(dev->mutex) != 0)
        return 0;
    if (ocb != 0 && (st = MediaRm_Ext(dev)) != 0) {
        if (st->stopped == ocb)
            st->stopped = 0;
        if (was_reader != 0 && st->reader == ocb) {
            st->reader = 0;
            *was_reader = 1;
        }
    }
    if (dev->pending != 0 && (same_rcvid ? a->rcvid == b->rcvid : a->scoid == b->scoid && a->coid == b->coid)) {
        rcvid = a->rcvid;
        dev->pending = 0;
    }
    StarRec_PAL_MutexSignal(dev->mutex);
    return rcvid;
}

void MediaRm_EndParked(struct MediaRm_dev *dev)
{
    struct ctp_info *a;
    int rcvid = 0;
    int pid = 0;
    int tid = 0;

    if (dev == 0 || StarRec_PAL_MutexWait(dev->mutex) != 0)
        return;
    if (dev->pending != 0) {
        a = (struct ctp_info *)&dev->ctp;
        rcvid = a->rcvid;
        pid = a->pid;
        tid = a->tid;
        dev->pending = 0;
    }
    StarRec_PAL_MutexSignal(dev->mutex);
    if (rcvid != 0) {
        MsgReply(rcvid, 0, 0, 0);
        a2dp_dbg_eof(dev, 1, pid, tid);
    }
}

void MediaRm_SetEnded(struct MediaRm_dev *dev, int ended)
{
    struct MediaRm_ext *st;
    struct ctp_info *a;
    int rcvid = 0;
    int pid = 0;
    int tid = 0;

    if (dev == 0 || StarRec_PAL_MutexWait(dev->mutex) != 0)
        return;
    if ((st = MediaRm_Ext(dev)) != 0)
        st->ended = ended;
    if (ended && dev->pending != 0) {
        a = (struct ctp_info *)&dev->ctp;
        rcvid = a->rcvid;
        pid = a->pid;
        tid = a->tid;
        dev->pending = 0;
    }
    StarRec_PAL_MutexSignal(dev->mutex);
    if (rcvid != 0) {
        MsgReply(rcvid, 0, 0, 0);
        a2dp_dbg_eof(dev, 1, pid, tid);
    }
}

void MediaRm_StopReader(struct MediaRm_dev *dev, void *ocb, int stop)
{
    struct MediaRm_ext *st;
    struct ctp_info *a;
    int rcvid = 0;
    int pid = 0;
    int tid = 0;

    if (dev == 0 || StarRec_PAL_MutexWait(dev->mutex) != 0)
        return;
    if ((st = MediaRm_Ext(dev)) != 0) {
        if (stop) {
            st->stopped = ocb;
            if (dev->pending != 0 && (st->reader == ocb || st->reader == 0)) {
                a = (struct ctp_info *)&dev->ctp;
                rcvid = a->rcvid;
                pid = a->pid;
                tid = a->tid;
                dev->pending = 0;
            }
        } else {
            if (st->stopped == ocb)
                st->stopped = 0;
            st->ended = 0;
        }
    }
    StarRec_PAL_MutexSignal(dev->mutex);
    if (rcvid != 0) {
        MsgReply(rcvid, 0, 0, 0);
        a2dp_dbg_eof(dev, 1, pid, tid);
    }
}

static int (*open_default)(struct resmgr_context *ctp, void *msg, struct MediaRm_dev *dev, void *extra);
static int (*stat_default)(struct resmgr_context *ctp, void *msg, struct MediaRm_ocb *ocb);

static int slot_shown;

static int MediaRm_Linked(struct MediaRm_dev *dev)
{
    int up = dev != 0 && dev->buf != 0 && dev->buf->state == 1;

    if (slot_shown != up + 1) {
        slot_shown = up + 1;
        a2dp_dbg_conn("slot", up, 0, 0);
    }
    return up;
}

static int MediaRm_io_open(struct resmgr_context *ctp, void *msg, struct MediaRm_dev *dev, void *extra)
{
    if (!MediaRm_Linked(dev))
        return 2;
    return open_default(ctp, msg, dev, extra);
}

static int MediaRm_io_stat(struct resmgr_context *ctp, void *msg, struct MediaRm_ocb *ocb)
{
    if (ocb == 0 || !MediaRm_Linked(ocb->attr))
        return 9;
    return stat_default(ctp, msg, ocb);
}

void MediaRm_FollowLink(void **open, void **stat)
{
    open_default = *open;
    stat_default = *stat;
    *open = MediaRm_io_open;
    *stat = MediaRm_io_stat;
}

int MediaRm_io_unblock(struct resmgr_context *ctp, void *msg, struct MediaRm_ocb *ocb)
{
    struct MediaRm_dev *dev;
    int rcvid;

    if (ocb != 0 && ctp != 0 && (dev = ocb->attr) != 0 && (rcvid = MediaRm_DropParked(dev, ctp, 1, 0, 0)) != 0)
        MsgError(rcvid, 4);
    return 0x80000000;
}

int MediaRm_io_close_ocb(struct resmgr_context *ctp, void *reserved, struct MediaRm_ocb *ocb)
{
    int (*close_ocb)(struct resmgr_context *, void *, struct MediaRm_ocb *) = iofunc_close_ocb_default;
    struct MediaRm_dev *dev;
    int rcvid;
    int was_reader = 0;

    if (ocb == 0)
        return 22;
    if ((dev = ocb->attr) == 0)
        return 22;
    if (dev->buf == 0)
        return 22;
    if (ctp == 0)
        return 22;
    if ((rcvid = MediaRm_DropParked(dev, ctp, 0, ocb, &was_reader)) != 0)
        MsgError(rcvid, 9);
    if (StarRec_PAL_MutexWait(dev->mutex) == 0) {
        iofunc_notify_remove(ctp, dev->notify);
        StarRec_PAL_MutexSignal(dev->mutex);
    } else
        iofunc_notify_remove(ctp, dev->notify);
    rcvid = close_ocb(ctp, reserved, ocb);
    if (dev->buf->wring == 0 && (was_reader || *(unsigned short *)((char *)dev + 16) == 0))
        a2dp_absvol_car(dev->buf->gcfMsgMgr, 0x514);
    return rcvid;
}
