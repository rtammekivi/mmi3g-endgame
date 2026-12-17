/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "mediarm_io.h"
#include "mediarm_ext.h"

int MsgReply(int rcvid, int status, const void *msg, int size) __asm__("FUN_08049110");
int StarRec_PAL_MutexWait(void *m) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *m) __asm__("FUN_08048b7c");
void *StarRec_PAL_memcpy(void *d, const void *s, int n) __asm__("FUN_08048e38");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
int sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08048658");
int time(int *t) __asm__("FUN_08048310");
int open(const char *path, int flags, ...) __asm__("FUN_08048f50");
int write(int fd, const void *buf, int n) __asm__("FUN_08047858");
int close(int fd) __asm__("FUN_08049228");
long lseek(int fd, long off, int whence) __asm__("FUN_08047484");

void MediaRm_ReplyPending(struct MediaRm_dev *dev) __asm__("FUN_081fed0c");

struct a2dp_ring {
    char pad0[0x18];
    unsigned int size;
    char pad1c[0x28 - 0x1c];
    unsigned int head;
    unsigned int tail;
};

struct MediaRm_ext *MediaRm_Ext(void *dev)
{
    struct MediaRm_ext **p = (struct MediaRm_ext **)((char *)dev + 0x21c);

    if (*p == 0)
        *p = internStarRec_PAL_calloc(1, sizeof(struct MediaRm_ext));
    return *p;
}

static int a2dp_dbg_on(void)
{
    static int on;

    if (on == 0) {
        int fd = open("/HBpersistence/a2dp_dbg", 0);
        on = fd >= 0 ? 1 : 2;
        if (fd >= 0)
            close(fd);
    }
    return on == 1;
}

static int a2dp_dbg_line(struct MediaRm_dev *dev, struct MediaRm_ext *d, char *line)
{
    int t;

    if (d == 0 || !a2dp_dbg_on())
        return 0;
    t = time(0);
    if (t == d->t)
        return 0;
    d->t = t;
    t = sprintf(line, "t=%d notify=%u idle=%u replies=%u bytes=%u eof=%u reads=%u direct=%u parked=%u depth=%u max=%u/%u pending=%d rd=%d/%d\n",
                t, d->notify, d->idle, d->replies, d->bytes, d->eof, d->reads, d->direct, d->parked, d->depth,
                d->maxdepth, d->size, dev->pending, d->rpid, d->rtid);
    d->maxdepth = 0;
    return t > 0 ? t : 0;
}

void a2dp_dbg_write(const char *line, int n)
{
    int fd;

    if (n <= 0 || !a2dp_dbg_on())
        return;
    fd = open("/fs/tmpfs/a2dp_dbg.txt", 01 | 010 | 0400, 0666);
    if (fd < 0)
        return;
    if (lseek(fd, 0, 2) < 0x100000)
        write(fd, line, n);
    close(fd);
}

void a2dp_dbg_stack(void *ring, int kind, unsigned int n)
{
    char line[160];
    struct MediaRm_dev *dev;
    struct MediaRm_ext *d;
    int t;
    int len;

    if (ring == 0 || (dev = *(struct MediaRm_dev **)((char *)ring + 0x38)) == 0 || (d = MediaRm_Ext(dev)) == 0)
        return;
    if (kind == 0 || kind == 3) {
        d->stk[kind]++;
        d->stk[kind + 1] += n;
    } else
        d->stk[kind]++;
    if (!a2dp_dbg_on())
        return;
    t = time(0);
    if (t == d->stk_t)
        return;
    d->stk_t = t;
    len = sprintf(line, "t=%d stack pkts=%u bytes=%u nobuf=%u gaps=%u push=%u pbytes=%u pfail=%u starve=%u\n", t,
                  d->stk[0], d->stk[1], d->stk[2], d->stk[5], d->stk[3], d->stk[4], d->stk[6], d->stk[7]);
    a2dp_dbg_write(line, len > 0 ? len : 0);
}

void a2dp_dbg_ev(int type, int status)
{
    char line[64];
    int len;

    if (!a2dp_dbg_on())
        return;
    len = sprintf(line, "t=%d avdtp ev=%d status=%d\n", time(0), type, status);
    a2dp_dbg_write(line, len > 0 ? len : 0);
}

void a2dp_dbg_conn(const char *tag, int a, int b, int c)
{
    char line[80];
    int len;

    if (!a2dp_dbg_on())
        return;
    len = sprintf(line, "t=%d %s %d %d %d\n", time(0), tag, a, b, c);
    a2dp_dbg_write(line, len > 0 ? len : 0);
}

void a2dp_dbg_gap(const char *tag, int code, int handle, const char *service)
{
    char line[96];
    int len;

    if (!a2dp_dbg_on())
        return;
    len = sprintf(line, "t=%d %s %d %d %.40s\n", time(0), tag, code, handle, service ? service : "");
    a2dp_dbg_write(line, len > 0 ? len : 0);
}

void a2dp_dbg_hist(const char *addr, const char *service, int exact, unsigned removed)
{
    char line[128];
    int len;

    if (!a2dp_dbg_on())
        return;
    len = sprintf(line, "t=%d histrm %.17s \"%.32s\" %d %u\n", time(0), addr, service, exact, removed);
    a2dp_dbg_write(line, len > 0 ? len : 0);
}

int a2dp_dbg_cmd(int dcmd, int pid, int tid, int start, int status, char *line)
{
    int n;

    if (!a2dp_dbg_on())
        return 0;
    n = sprintf(line, "t=%d cmd=%x %s %d/%d status=%d\n", time(0), dcmd, start ? "start" : "end", pid, tid, status);
    return n > 0 ? n : 0;
}

int a2dp_dbg_read(struct MediaRm_dev *dev, int parked, int pid, int tid, char *line)
{
    struct MediaRm_ext *d = MediaRm_Ext(dev);
    int n;

    if (d == 0)
        return 0;
    d->reads++;
    d->rpid = pid;
    d->rtid = tid;
    if (!parked) {
        d->direct++;
        return a2dp_dbg_line(dev, d, line);
    }
    d->parked++;
    if (d->quiet == d->notify + 1)
        return 0;
    n = a2dp_dbg_line(dev, d, line);
    if (n != 0)
        d->quiet = d->notify + 1;
    return n;
}

void a2dp_dbg_eof(struct MediaRm_dev *dev, int parked, int pid, int tid)
{
    struct MediaRm_ext *d = MediaRm_Ext(dev);

    if (d != 0)
        d->eof++;
    a2dp_dbg_conn("eof", parked, pid, tid);
}

void MediaRm_ReplyPending(struct MediaRm_dev *dev)
{
    void *data = 0;
    int len = 0;
    int n;
    struct MediaRm_buf *buf;
    struct resmgr_context ctp;
    struct MediaRm_ext *d;
    struct a2dp_ring *r;
    char line[256];

    if (dev == 0 || (buf = dev->buf) == 0 || StarRec_PAL_MutexWait(dev->mutex) != 0)
        return;
    d = MediaRm_Ext(dev);
    r = buf->ring;
    if (d != 0) {
        d->notify++;
        if (r != 0 && r->size != 0) {
            d->size = r->size;
            d->depth = (r->head + r->size - r->tail) % r->size;
            if (d->depth > d->maxdepth)
                d->maxdepth = d->depth;
        }
    }
    if (dev->pending == 0) {
        if (d != 0)
            d->idle++;
        n = a2dp_dbg_line(dev, d, line);
        StarRec_PAL_MutexSignal(dev->mutex);
        a2dp_dbg_write(line, n);
        return;
    }
    if (MediaRm_RingGet(buf->ring, &data, dev->nbytes, &len) != 0)
        len = 0;
    if (len == 0) {
        if (d != 0)
            d->idle++;
        n = a2dp_dbg_line(dev, d, line);
        StarRec_PAL_MutexSignal(dev->mutex);
        a2dp_dbg_write(line, n);
        return;
    }
    if (d != 0) {
        d->replies++;
        d->bytes += len;
    }
    StarRec_PAL_memcpy(&ctp, &dev->ctp, sizeof(ctp));
    dev->pending = 0;
    n = a2dp_dbg_line(dev, d, line);
    StarRec_PAL_MutexSignal(dev->mutex);
    MediaRm_ReplyData(dev, &ctp, data, len);
    MediaRm_RingRelease(buf->ring);
    MsgReply(ctp.rcvid, ctp.status, 0, 0);
    a2dp_dbg_write(line, n);
}
