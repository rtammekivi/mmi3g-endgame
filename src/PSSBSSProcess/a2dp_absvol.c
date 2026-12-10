/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/iofunc.h>
#include <sys/dispatch.h>
#include "avctp.h"

struct a2dp_absvol {
    iofunc_attr_t attr;
    dispatch_t *dpp;
    resmgr_connect_funcs_t cf;
    resmgr_io_funcs_t iof;
    resmgr_attr_t rattr;
    struct avctp *c;
    int label;
    int vol;
    int seq;
    int pending;
    struct avctp_req req;
    unsigned char buf[2];
};

struct a2dp_shared {
    char pad0[100];
    struct a2dp_absvol *absvol;
};

struct MediaRm_ringHead {
    char pad0[0x34];
    void (*notify)(void *arg);
    void *notifyArg;
};

extern struct MediaRm_ringHead *MediaRm_rings[16] __asm__("d_083e929c");

void MediaRm_ReplyPending(void *dev) __asm__("FUN_081fed0c");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");
void BSS_NotifyEvm(void) __asm__("FUN_081a93d0");
int avctp_vendor(struct avctp *c, struct avctp_req *r, unsigned char pdu, unsigned char arg, unsigned char type) __asm__("FUN_0821ff54");

int a2dp_absvol_register(struct avctp *c, unsigned char label);
int a2dp_absvol_set(int v);
void a2dp_absvol_init(void *dev);

static struct a2dp_absvol *absvol_get(void)
{
    struct MediaRm_ringHead *r;
    struct a2dp_shared *s;
    int i;

    for (i = 0; i < 16; i++) {
        r = MediaRm_rings[i];
        if (r != 0 && r->notify == MediaRm_ReplyPending) {
            s = *(struct a2dp_shared **)((char *)r->notifyArg + 0x21c);
            return s != 0 ? s->absvol : 0;
        }
    }
    return 0;
}

static int absvol_live(struct a2dp_absvol *a)
{
    struct avctp *c = a->c;

    if (c != 0 && dl_contains(&avct.chans, &c->ch.link) && c->ch.sm.state == 5)
        return 1;
    a->c = 0;
    a->pending = 0;
    return 0;
}

static void absvol_changed(struct a2dp_absvol *a)
{
    struct avctp *c = a->c;

    if (!absvol_live(a))
        return;
    a->buf[0] = 0x0d;
    a->buf[1] = a->vol;
    a->req.pdu = 0x31;
    a->req.len = 2;
    a->req.data = a->buf;
    a->req.cont = 0;
    if (avctp_vendor(c, &a->req, 13, 0, a->label) == 2) {
        a->c = 0;
        a->pending = 0;
    } else {
        a->pending = 1;
    }
}

int a2dp_absvol_register(struct avctp *c, unsigned char label)
{
    struct a2dp_absvol *a = absvol_get();

    if (a == 0 || label > 15)
        return -1;
    a->c = c;
    a->label = label;
    a->pending = 0;
    return a->vol;
}

int a2dp_absvol_set(int v)
{
    struct a2dp_absvol *a = absvol_get();

    if (a == 0)
        return -1;
    a->vol = v;
    a->seq++;
    return v;
}

static int absvol_read(resmgr_context_t *ctp, io_read_t *msg, iofunc_ocb_t *ocb)
{
    struct a2dp_absvol *a = (struct a2dp_absvol *)ocb->attr;
    char line[40];
    int nonblock;
    int st;
    int n;
    int off;

    if ((st = iofunc_read_verify(ctp, msg, ocb, &nonblock)) != EOK)
        return st;
    if ((msg->i.xtype & _IO_XTYPE_MASK) != _IO_XTYPE_NONE)
        return ENOSYS;
    BSS_Lock();
    if (a->pending)
        absvol_changed(a);
    n = sprintf(line, "%d %d %d\n", a->seq, a->vol, absvol_live(a));
    BSS_Unlock();
    BSS_NotifyEvm();
    off = (int)ocb->offset;
    if (off >= n)
        n = 0;
    else {
        n -= off;
        if (n > msg->i.nbytes)
            n = msg->i.nbytes;
        ocb->offset = off + n;
    }
    MsgReply(ctp->rcvid, n, line + off, n);
    return _RESMGR_NOREPLY;
}

static int absvol_write(resmgr_context_t *ctp, io_write_t *msg, iofunc_ocb_t *ocb)
{
    struct a2dp_absvol *a = (struct a2dp_absvol *)ocb->attr;
    char buf[16];
    int nonblock;
    int st;
    int n;
    unsigned long v;

    if ((st = iofunc_write_verify(ctp, msg, ocb, &nonblock)) != EOK)
        return st;
    if ((msg->i.xtype & _IO_XTYPE_MASK) != _IO_XTYPE_NONE)
        return ENOSYS;
    n = msg->i.nbytes < (int)sizeof(buf) - 1 ? msg->i.nbytes : (int)sizeof(buf) - 1;
    n = resmgr_msgread(ctp, buf, n, sizeof(msg->i));
    if (n <= 0)
        return EIO;
    buf[n] = 0;
    v = strtoul(buf, 0, 10);
    if (v > 127)
        return EINVAL;
    BSS_Lock();
    if (a->vol != (int)v) {
        a->vol = v;
        absvol_changed(a);
    }
    BSS_Unlock();
    BSS_NotifyEvm();
    _IO_SET_WRITE_NBYTES(ctp, msg->i.nbytes);
    return EOK;
}

static void *absvol_thread(void *arg)
{
    struct a2dp_absvol *a = arg;
    dispatch_context_t *ctp = dispatch_context_alloc(a->dpp);

    while (ctp != 0 && (ctp = dispatch_block(ctp)) != 0)
        dispatch_handler(ctp);
    return 0;
}

void a2dp_absvol_init(void *dev)
{
    struct a2dp_shared **p = (struct a2dp_shared **)((char *)dev + 0x21c);
    struct a2dp_absvol *a;
    pthread_attr_t attr;

    if (*p == 0)
        *p = internStarRec_PAL_calloc(1, sizeof(struct a2dp_shared));
    if (*p == 0 || (*p)->absvol != 0)
        return;
    a = internStarRec_PAL_calloc(1, sizeof(*a));
    if (a == 0 || (a->dpp = dispatch_create()) == 0)
        return;
    a->vol = 64;
    iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &a->cf, _RESMGR_IO_NFUNCS, &a->iof);
    a->iof.read = (void *)absvol_read;
    a->iof.write = (void *)absvol_write;
    iofunc_attr_init(&a->attr, S_IFNAM | 0666, 0, 0);
    if (resmgr_attach(a->dpp, &a->rattr, "/dev/a2dp_absvol", _FTYPE_ANY, 0, &a->cf, &a->iof, &a->attr) == -1)
        return;
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    if (pthread_create(0, &attr, absvol_thread, a) == 0)
        (*p)->absvol = a;
}
