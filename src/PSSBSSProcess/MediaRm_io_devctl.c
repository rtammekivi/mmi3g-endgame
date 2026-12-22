/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

struct iovec {
    void *iov_base;
    unsigned int iov_len;
};

struct resmgr_context {
    int rcvid;
    char pad4[0x54 - 4];
    struct iovec iov[1];
};

struct io_devctl {
    short type;
    short combine_len;
    int dcmd;
    int nbytes;
    int zero;
};

struct io_devctl_reply {
    int zero;
    int ret_val;
    int nbytes;
    int zero2;
};

typedef union {
    struct io_devctl i;
    struct io_devctl_reply o;
} io_devctl_t;

struct MediaRm {
    char pad0[0xc];
    void *gcfMsgMgr;
    char pad10[0x218 - 0x10];
    int connectionState;
    int state;
    int mediaCommand;
    char pad224[0x234 - 0x224];
    void *ring;
    void *pcm;
    int f23c;
    int f240;
    int usePcm;
    char *title;
    char *artist;
    char *album;
    char *genre;
    int trackNumber;
    int numTracks;
    int duration;
    int position;
    int valid;
    int handle;
    int f270;
    int f274;
};

struct MediaRm_dev {
    char pad0[0x12c];
    struct MediaRm *rm;
    char pad130[0x13c - 0x130];
    void *mutex;
    unsigned int avail;
};

struct MediaRm_ocb {
    struct MediaRm_dev *attr;
};

int iofunc_devctl_default(struct resmgr_context *ctp, io_devctl_t *msg, struct MediaRm_ocb *ocb) __asm__("FUN_08046a74");
int StarRec_PAL_MutexWait(void *m) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *m) __asm__("FUN_08048b7c");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int MediaRm_RingGetInfo(void *r, int *a, int *rate) __asm__("FUN_0822fc20");
int MediaRm_PcmGetInfo(void *p, int *a, int *b, int *rate) __asm__("FUN_0823008c");
int MediaRm_MediaPlayerSendCommand_Call(struct MediaRm *m, int command) __asm__("FUN_08230240");
int MediaRm_BssAvrcpGetMediaInfo_Call(struct MediaRm *m) __asm__("FUN_08230664");
int MediaRm_BssAvrcpGetPlayerSetting_Call(struct MediaRm *m, int attr, int *value) __asm__("FUN_08230af4");
int MediaRm_BssAvrcpSetPlayerSetting_Call(struct MediaRm *m, int attr, int value) __asm__("FUN_08230d6c");

int a2dp_dbg_cmd(int dcmd, int pid, int tid, int start, int status, char *line);
void a2dp_absvol_car(void *mgr, unsigned int dcmd);
void a2dp_dbg_conn(const char *tag, int a, int b, int c);
void a2dp_dbg_write(const char *line, int n);
void MediaRm_SetEnded(struct MediaRm_dev *dev, int ended);
void MediaRm_StopReader(struct MediaRm_dev *dev, void *ocb, int stop);
int MediaRm_io_devctl(struct resmgr_context *ctp, io_devctl_t *msg, struct MediaRm_ocb *ocb) __asm__("FUN_081ff080");

static __inline__ int MediaRm_SendCommand(struct MediaRm *m, int dcmd)
{
    int err = 0;
    int cmd = 1;

    if (m == 0)
        err = 1;
    else
        switch (dcmd) {
        case 0x50a: cmd = 1; break;
        case 0x50c: cmd = 3; break;
        case 0x50d: cmd = 6; break;
        case 0x50e: cmd = 7; break;
        case 0x50f: cmd = 8; break;
        case 0x510: cmd = 5; break;
        case 0x511: cmd = 4; break;
        case 0x514: cmd = 2; break;
        default: err = 1; break;
        }
    if (err == 0 && MediaRm_MediaPlayerSendCommand_Call(m, cmd) != 0)
        err = 5;
    return err;
}

#include "mediarm_ext.h"

void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
int MediaRm_ResMgr_StatusChange(struct MediaRm *m, int status) __asm__("FUN_081ffd38");
int pthread_attr_init(void *attr);
int pthread_attr_setdetachstate(void *attr, int state);
int pthread_create(int *tid, void *attr, void *(*fn)(void *), void *arg);

void avctp_idleWait(void);

static void *MediaRm_FetchThread(void *arg)
{
    struct MediaRm_dev *dev = arg;
    struct MediaRm_ext *st = MediaRm_Ext(dev);
    int r;
    int n = 0;
    int again;

    do {
        r = MediaRm_BssAvrcpGetMediaInfo_Call(dev->rm);
        n++;
        if (r != 0 && n < 3)
            avctp_idleWait();
        StarRec_PAL_MutexWait(dev->mutex);
        again = (r != 0 || st->stale) && n < 3;
        st->stale = 0;
        if (!again)
            st->fetch = 0;
        StarRec_PAL_MutexSignal(dev->mutex);
    } while (again);
    a2dp_dbg_conn("metafetch", r, n, dev->rm->valid);
    if (r == 0)
        MediaRm_ResMgr_StatusChange(dev->rm, 16);
    return 0;
}

static int MediaRm_InfoReady(struct MediaRm_dev *dev, int dcmd)
{
    struct MediaRm_ext *st = MediaRm_Ext(dev);
    int attr[64];
    int tid;
    int ready = 0;
    int start = 0;

    if (st == 0 || StarRec_PAL_MutexWait(dev->mutex) != 0)
        return 0;
    if (st->fetch) {
        if (dcmd == 0x40010565)
            st->stale = 1;
    } else if (dev->rm->valid)
        ready = 1;
    else {
        st->fetch = 1;
        start = 1;
    }
    StarRec_PAL_MutexSignal(dev->mutex);
    if (start) {
        pthread_attr_init(attr);
        pthread_attr_setdetachstate(attr, 1);
        if (pthread_create(&tid, attr, MediaRm_FetchThread, dev) != 0)
            st->fetch = 0;
    }
    return ready;
}

static __inline__ int MediaRm_GetInfoString(struct MediaRm_dev *dev, int dcmd, char **out)
{
    struct MediaRm *m = dev->rm;

    switch (dcmd) {
    case 0x40010564:
    case 0x40010565:
    case 0x40010566:
    case 0x40010567:
        break;
    default:
        *out = 0;
        return 1;
    }
    if (!MediaRm_InfoReady(dev, dcmd)) {
        *out = 0;
        return 0;
    }
    switch (dcmd) {
    case 0x40010564: *out = m->title; break;
    case 0x40010565: *out = m->artist; break;
    case 0x40010566: *out = m->album; break;
    default: *out = m->genre; break;
    }
    return 0;
}

static __inline__ int MediaRm_GetInfoTrack(struct MediaRm_dev *dev, int dcmd, int *out)
{
    struct MediaRm *m = dev->rm;

    *out = 0;
    if (dcmd != 0x40040568 && dcmd != 0x40040569)
        return 1;
    if (MediaRm_InfoReady(dev, dcmd))
        *out = dcmd == 0x40040568 ? m->trackNumber : m->numTracks;
    return 0;
}

static __inline__ int MediaRm_GetInfoTime(struct MediaRm_dev *dev, int *out)
{
    struct MediaRm *m = dev->rm;

    out[0] = 0;
    out[1] = 0;
    if (MediaRm_InfoReady(dev, 0x4008056e)) {
        out[1] = m->duration;
        out[0] = m->position;
    }
    return 0;
}

#define DATA ((int *)(&msg->i + 1))

int MediaRm_io_devctl(struct resmgr_context *ctp, io_devctl_t *msg, struct MediaRm_ocb *ocb)
{
    char *str;
    int playing;
    int rate;
    int started;
    int status = 0;
    int def = 0;
    int nbytes = 0;
    int ret_val = 0;
    int *q;
    struct MediaRm_dev *dev;
    struct MediaRm *m;
    int *p;
    unsigned int n;

    playing = 0;
    started = 0;
    rate = 0;
    str = 0;
    status = 22;
    if (ocb == 0)
        goto out;
    if ((dev = ocb->attr) == 0)
        goto out;
    if ((m = dev->rm) == 0)
        goto out;
    if (ctp == 0)
        goto out;
    if (msg == 0)
        goto out;
    __asm__ volatile ("" : : "r" (msg));
    status = iofunc_devctl_default(ctp, msg, ocb);
    switch (status) {
    case (int)0x80000001:
        def = 1;
        status = 0;
        break;
    case 0:
        break;
    default:
        status = 14;
        break;
    }
    if (def && status == 0) {
        switch (msg->i.dcmd) {
        case 0x50a:
        case 0x50c:
        case 0x50d:
        case 0x50e:
        case 0x50f:
        case 0x510:
        case 0x511:
        case 0x514:
            {
                char line[96];
                int pid = ((int *)ctp)[3];
                int tid = ((int *)ctp)[4];

                a2dp_dbg_write(line, a2dp_dbg_cmd(msg->i.dcmd, pid, tid, 1, 0, line));
                if (msg->i.dcmd == 0x514)
                    MediaRm_SetEnded(dev, 1);
                else if (msg->i.dcmd == 0x50a || msg->i.dcmd == 0x50d)
                    MediaRm_SetEnded(dev, 0);
                if (m->state != 1)
                    status = 89;
                else if (m->handle == -1)
                    status = 89;
                else if (MediaRm_SendCommand(m, msg->i.dcmd) != 0)
                    status = 14;
                a2dp_dbg_write(line, a2dp_dbg_cmd(msg->i.dcmd, pid, tid, 0, status, line));
                if (msg->i.dcmd == 0x50c || msg->i.dcmd == 0x514 || m->state == 1)
                    a2dp_absvol_car(m->gcfMsgMgr, msg->i.dcmd);
            }
            break;
        case 0x400405c8:
            if (DATA == 0)
                status = 14;
            else if (StarRec_PAL_MutexWait(dev->mutex) != 0)
                status = 14;
            else {
                DATA[0] = dev->avail;
                dev->avail &= ~(4 | 8 | 16 | 32 | 256 | 512);
                if (StarRec_PAL_MutexSignal(dev->mutex) != 0)
                    status = 14;
                else
                    nbytes = 4;
            }
            break;
        case 0x4004051e:
            {
            int v;

            if (DATA == 0)
                status = 14;
            else if (StarRec_PAL_MutexWait(dev->mutex) != 0)
                status = 14;
            else {
                dev->avail &= ~1;
                if (StarRec_PAL_MutexSignal(dev->mutex) != 0)
                    status = 14;
                else {
                    v = 0;
                    switch (m->state) {
                    case 0: v = 0; break;
                    case 1: v = 1; break;
                    default: v = 0; break;
                    }
                    DATA[0] = v;
                    nbytes = 4;
                }
            }
            }
            break;
        case 0x4004051f:
            {
                int v;

                p = DATA;

                if (p == 0)
                    status = 14;
                else if (StarRec_PAL_MutexWait(dev->mutex) != 0)
                    status = 14;
                else {
                    dev->avail &= ~2;
                    if (StarRec_PAL_MutexSignal(dev->mutex) != 0)
                        status = 14;
                    else {
                        v = 0;
                        switch (m->connectionState) {
                        case 0: v = 0; break;
                        case 1: v = 1; break;
                        case 2: v = 2; break;
                        case 3: v = 3; break;
                        case 4:
                        case 5: v = 4; break;
                        default: v = 0; break;
                        }
                        p[0] = v;
                        nbytes = 4;
                    }
                }
            }
            break;
        case 0x40040528:
            {
                int v;

                if (m->state != 1)
                    status = 89;
                else if (m->handle == -1)
                    status = 89;
                else if ((p = DATA) == 0)
                    status = 14;
                else if (StarRec_PAL_MutexWait(dev->mutex) != 0)
                    status = 14;
                else {
                    dev->avail &= ~8;
                    if (StarRec_PAL_MutexSignal(dev->mutex) != 0)
                        status = 14;
                    else {
                        v = 0;
                        switch (m->mediaCommand) {
                        case 1: v = 2; break;
                        case 2: v = 1; break;
                        case 3: v = 3; break;
                        case 4: v = 8; break;
                        case 5: v = 7; break;
                        case 6: v = 4; break;
                        case 7: v = 5; break;
                        case 8: v = 6; break;
                        case 9: v = 9; break;
                        case 10: v = 10; break;
                        case 11: v = 11; break;
                        case 12: v = 12; break;
                        default: v = 0; break;
                        }
                        p[0] = v;
                        nbytes = 4;
                    }
                }
            }
            break;
        case 0x40010564:
        case 0x40010565:
        case 0x40010566:
        case 0x40010567:
            {
                a2dp_dbg_conn("meta", msg->i.dcmd & 0xfff, m->handle, m->valid);
                if (m->state != 1)
                    status = 89;
                else if (m->handle == -1)
                    status = 89;
                else if ((p = DATA) == 0)
                    status = 14;
                else if (StarRec_PAL_MutexWait(dev->mutex) != 0)
                    status = 14;
                else {
                    dev->avail &= ~16;
                    if (StarRec_PAL_MutexSignal(dev->mutex) != 0)
                        status = 14;
                    else if (MediaRm_GetInfoString(dev, msg->i.dcmd, &str) != 0)
                        status = 14;
                    else if (str == 0) {
                        *(char *)p = 0;
                        nbytes = 1;
                        ret_val = 1;
                    } else {
                        n = StarRec_PAL_strlen(str) + 1 < (unsigned int)msg->i.nbytes ? StarRec_PAL_strlen(str) + 1 : (unsigned int)msg->i.nbytes;
                        StarRec_PAL_strncpy((char *)p, str, n);
                        ((char *)p)[n - 1] = 0;
                        nbytes = n;
                        ret_val = StarRec_PAL_strlen(str) + 1;
                    }
                }
            }
            break;
        case 0x40040568:
        case 0x40040569:
            {
                if (m->state != 1)
                    status = 89;
                else if (m->handle == -1)
                    status = 89;
                else if ((p = DATA) == 0)
                    status = 14;
                else if (StarRec_PAL_MutexWait(dev->mutex) != 0)
                    status = 14;
                else {
                    dev->avail &= ~16;
                    if (StarRec_PAL_MutexSignal(dev->mutex) != 0)
                        status = 14;
                    else if (MediaRm_GetInfoTrack(dev, msg->i.dcmd, p) != 0)
                        status = 14;
                    else
                        nbytes = 4;
                }
            }
            break;
        case 0x4008056e:
            {
                if (m->state != 1)
                    status = 89;
                else if (m->handle == -1)
                    status = 89;
                else if ((q = DATA) == 0)
                    status = 14;
                else if (StarRec_PAL_MutexWait(dev->mutex) != 0)
                    status = 14;
                else {
                    dev->avail &= ~32;
                    if (StarRec_PAL_MutexSignal(dev->mutex) != 0)
                        status = 14;
                    else if (MediaRm_GetInfoTime(dev, q) != 0)
                        status = 14;
                    else
                        nbytes = 8;
                }
            }
            break;
        case 0xc0080579:
            if (m->state != 1)
                status = 89;
            else if (m->handle == -1)
                status = 89;
            else if (DATA == 0 || MediaRm_BssAvrcpGetPlayerSetting_Call(m, DATA[0], &DATA[1]) != 0)
                status = 14;
            else
                nbytes = 8;
            break;
        case 0x80080578:
            {
                int *p;

                if (m->state != 1)
                    status = 89;
                else if (m->handle == -1)
                    status = 89;
                else if ((p = DATA) == 0 || MediaRm_BssAvrcpSetPlayerSetting_Call(m, p[0], p[1]) != 0)
                    status = 14;
            }
            break;
        case 0x4004057a:
            if (m->state != 1)
                status = 89;
            else if (m->handle == -1)
                status = 89;
            else if (DATA == 0)
                status = 14;
            else if (StarRec_PAL_MutexWait(dev->mutex) != 0)
                status = 14;
            else {
                dev->avail &= ~64;
                if (StarRec_PAL_MutexSignal(dev->mutex) != 0)
                    status = 14;
                else {
                    DATA[0] = m->f274;
                    nbytes = 4;
                }
            }
            break;
        case 0x4004057b:
            if (m->state != 1)
                status = 89;
            else if (m->handle == -1)
                status = 89;
            else if (DATA == 0)
                status = 14;
            else if (StarRec_PAL_MutexWait(dev->mutex) != 0)
                status = 14;
            else {
                dev->avail &= ~128;
                if (StarRec_PAL_MutexSignal(dev->mutex) != 0)
                    status = 14;
                else {
                    DATA[0] = m->f270;
                    nbytes = 4;
                }
            }
            break;
        case 0x400c0520:
            {
                int *p = DATA;

                if (p == 0)
                    status = 14;
                else if (m->usePcm == 0) {
                    if (MediaRm_RingGetInfo(m->ring, &playing, &rate) != 0)
                        status = 14;
                    else if (playing == 0 && m->state == 1 && m->f23c == 1) {
                        playing = 1;
                        rate = 44100;
                    }
                } else if (MediaRm_PcmGetInfo(m->pcm, &playing, &started, &rate) != 0)
                    status = 14;
                if (status != 0)
                    break;
                if (playing != 0)
                    p[0] = 1;
                else
                    p[0] = 0;
                if (rate == 44100)
                    p[2] = 0;
                else if (rate == 48000)
                    p[2] = 1;
                else
                    p[2] = 2;
                if (m->f23c == 1)
                    p[1] = 0;
                else
                    switch (m->f240) {
                    case 0: p[1] = 1; break;
                    case 1: p[1] = 2; break;
                    case 2: p[1] = 3; break;
                    case 3: p[1] = 4; break;
                    default: p[1] = 5; break;
                    }
                nbytes = 12;
            }
            break;
        case 0x5fc:
            MediaRm_StopReader(dev, ocb, 1);
            break;
        case 0x5fd:
            MediaRm_StopReader(dev, ocb, 0);
            break;
        default:
            status = 25;
            break;
        }
    }
    if (status == 0) {
        StarRec_PAL_memset(&msg->o, 0, sizeof(msg->o));
        status = -1;
        msg->o.nbytes = nbytes;
        msg->o.ret_val = ret_val;
        ctp->iov[0].iov_base = &msg->o;
        ctp->iov[0].iov_len = nbytes + sizeof(msg->o);
    }
out:
    return status;
}
