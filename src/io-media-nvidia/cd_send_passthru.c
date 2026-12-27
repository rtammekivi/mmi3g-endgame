/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c clock_gettime=0x08044fac devctlv=0x08045b58 puts=0x080452ac usleep=0x080451f8 close=0x08045e10 open=0x08045d38 */
#define NV_FAILED(r) ((unsigned int)(r) >> 31)

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

struct timespec {
    long tv_sec;
    long tv_nsec;
};

typedef struct {
    void *iov_base;
    unsigned iov_len;
} iov_t;

struct cd_dev;
struct cd_dev_vt {
    void *pad[12];
    int (*load)(struct cd_dev *d, int a, int b, int c);
    int (*retry)(struct cd_dev *d);
    void *pad14;
    void (*abort)(struct cd_dev *d);
};
struct cd_dev {
    struct cd_dev_vt *vt;
};

struct cd_drive {
    char pad0[12];
    int fd;
    char pad16[60 - 16];
    unsigned flags;
    char pad64[67 - 64];
    unsigned char status;
    char pad68[76 - 68];
    int x76;
    unsigned char sense_len;
    char pad81[84 - 81];
    union {
        int cmd_len;
    };
    int data_ofs;
    union {
        unsigned dlen;
    };
    char pad96[112 - 96];
    char sense[20];
    void *data;
    int data_paddr;
    char pad140[152 - 140];
    int x152;
    char pad156[160 - 156];
    struct cd_dev *dev;
    int has_dev;
    int x168;
    int x172;
    int x176;
    int timed_out;
    unsigned timeout;
};

extern struct nv_trace nv_trace_obj __asm__("d_083807ac");
#define NV_TRACE (&nv_trace_obj)
extern char nv_trace_guard __asm__("d_0838079c");
#define NV_TRACE_GUARD (&nv_trace_guard)

int atexit(void (*fn)(void));
void *_Znaj(unsigned int n);
int clock_gettime(int id, struct timespec *ts);
int devctlv(int fd, int dcmd, int sparts, int rparts, const iov_t *sv, const iov_t *rv, int *info);
int puts(const char *s);
int usleep(unsigned us);
int close(int fd);
int open(const char *path, int flags, ...);
void cd_trace_tcf(void) __asm__("FUN_080ac220");
void nv_trace_print(struct nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
int cd_check_sense(struct cd_drive *d, void *cmd, void *sense, int *a, int *again, int c) __asm__("FUN_080ab280");

extern const char s_start[] __asm__("s_082a6458");
extern const char s_stop[] __asm__("s_082a6440");
extern const char s_bail[] __asm__("s_082a6430");
extern const char s_cd0[] __asm__("s_082a62a4");
extern const char s_open_failed[] __asm__("s_082a6470");

static __inline__ struct nv_trace *nv_trace_get(void)
{
    if (*NV_TRACE_GUARD == 0) {
        struct nv_trace *t = NV_TRACE;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = _Znaj(0x2000);
        *NV_TRACE_GUARD = 1;
        atexit(cd_trace_tcf);
    }
    return NV_TRACE;
}

static __inline__ void clock_read(int id, struct timespec *t, const char *msg)
{
    if (clock_gettime(id, t) == -1)
        puts(msg);
}

int cd_send_passthru(struct cd_drive *d) __asm__("FUN_080aae40");

int cd_send_passthru(struct cd_drive *d)
{
    struct timespec start;
    iov_t iov[3];
    int again;
    int x36;
    int n;
    int ok;
    int good;
    int r;

    clock_read(0, &start, s_start);
    for (;;) {
        struct timespec now;

        n = 2;
        d->cmd_len = 52;
        d->x76 = d->x152;
        d->sense_len = 20;
        iov[0].iov_base = &d->flags;
        iov[0].iov_len = 52;
        iov[1].iov_base = d->sense;
        iov[1].iov_len = 20;
        if (d->dlen) {
            if (d->flags & 0x200000) {
                d->data_ofs = d->data_paddr;
            } else {
                n = 3;
                iov[2].iov_base = d->data;
                iov[2].iov_len = d->dlen;
                d->data_ofs = 72;
            }
        }
        r = devctlv(d->fd, 0xc0340c07, n, n, iov, iov, 0);
        good = d->status == 1;
        ok = r == 0;
        if (ok & good)
            return 0;
        cd_check_sense(d, &d->flags, d->sense, &x36, &again, 0);
        int retry = ok;
        if (__builtin_expect(r != 0, 0)) {
            struct timespec t0, t1;
            int failed = 1;

            clock_read(retry, &t0, s_start);
            while (failed) {
                retry++;
                close(d->fd);
                usleep(250000);
                d->fd = open(s_cd0, 0);
                if (__builtin_expect(d->fd == -1, 1)) {
                    nv_trace_print(nv_trace_get(), 1, s_open_failed, retry);
                } else {
                    clock_read(0, &t1, s_stop);
                    failed = 0;
                    if (t1.tv_sec - t0.tv_sec > d->timeout) {
                        d->timed_out = 1;
                        return 0x8000000a;
                    }
                }
            }
        }
        good = d->status != 1;
        good &= 1;
        if (!good)
            return 0;
        if (d->has_dev) {
            struct timespec t0, t1;

            usleep(250000);
            clock_read(0, &t0, s_start);
            for (;;) {
                if (!NV_FAILED(d->dev->vt->load(d->dev, d->x172, d->x176, d->x168)))
                    break;
                if (__builtin_expect(d->dev->vt->retry(d->dev) == 0, 0))
                    return 0x8000000a;
                usleep(250000);
                if (clock_gettime(0, &t1) == -1)
                    puts(s_stop);
                if (t1.tv_sec - t0.tv_sec > d->timeout) {
                    d->dev->vt->abort(d->dev);
                    d->timed_out = 1;
                    return 0x8000000a;
                }
            }
        }
        if (again != 1)
            return 0x8000000a;
        retry = 1;
        if (clock_gettime(0, &now) == -1)
            puts(s_stop);
        if (__builtin_expect(now.tv_sec - start.tv_sec > d->timeout, 1)) {
            nv_trace_print(nv_trace_get(), 3, s_bail);
            d->timed_out = 1;
            return 0x8000000a;
        }
    }
}
