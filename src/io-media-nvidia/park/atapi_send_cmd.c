/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-force-mem -fno-strict-aliasing */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c clock_gettime=0x08044fac devctlv=0x08045b58 puts=0x080452ac usleep=0x080451f8 close=0x08045e10 open=0x08045d38 */
static inline _Bool NV_FAILED(int r) { return r < 0; }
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

struct atapi_dev;
struct atapi_dev_vt {
    void *pad[12];
    int (*load)(struct atapi_dev *d, int a, int b, int c);
    int (*retry)(struct atapi_dev *d);
    void *pad14;
    void (*abort)(struct atapi_dev *d);
};
struct atapi_dev {
    struct atapi_dev_vt *vt;
};

struct atapi {
    char pad0[12];
    int fd;
    char pad16[60 - 16];
    unsigned flags;
    char pad64[67 - 64];
    unsigned char status;
    char pad68[76 - 68];
    int x76;
    unsigned char x80;
    char pad81[84 - 81];
    int x84;
    int x88;
    unsigned x92;
    char pad96[112 - 96];
    char sense[20];
    char pad132[132 - 132];
    void *data;
    int x136;
    char pad140[152 - 140];
    int x152;
    char pad156[160 - 156];
    struct atapi_dev *dev;
    int has_dev;
    int x168;
    int x172;
    int x176;
    int timed_out;
    unsigned timeout;
};

extern struct nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

int atexit(void (*fn)(void));
void *_Znaj(unsigned int n);
int clock_gettime(int id, struct timespec *ts);
int devctlv(int fd, int dcmd, int sparts, int rparts, const iov_t *sv, const iov_t *rv, int *info);
int puts(const char *s);
int usleep(unsigned us);
int close(int fd);
int open(const char *path, int flags, ...);
void nv_trace_tcf(void) __asm__("FUN_080ac220");
void nv_trace_print(struct nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
int atapi_check(struct atapi *self, void *cmd, void *sense, int *a, int *b, int c) __asm__("FUN_080ab280");

extern const char s_start[] __asm__("s_082a6458");
extern const char s_stop[] __asm__("s_082a6440");
extern const char s_bail[] __asm__("s_082a6430");
extern const char s_cd0[] __asm__("s_082a62a4");
extern const char s_open_failed[] __asm__("s_082a6470");

static __inline__ struct nv_trace *nv_trace_get(void)
{
    if (nv_trace_guard == 0) {
        nv_trace_obj.x0 = 1;
        nv_trace_obj.x4 = 0;
        nv_trace_obj.level = 3;
        nv_trace_obj.size = 0x2000;
        nv_trace_obj.buf = _Znaj(0x2000);
        nv_trace_guard = 1;
        atexit(nv_trace_tcf);
    }
    return &nv_trace_obj;
}

int atapi_send_cmd(struct atapi *self) __asm__("FUN_080aae40");

int atapi_send_cmd(struct atapi *self0)
{
    struct timespec start;
    iov_t iov[3];
    int result;
    int x36;
    int n;
    int ok;
    int good;
    int r;
    struct atapi *self = self0;

    if (clock_gettime(0, &start) == -1)
        puts(s_start);
    for (;;) {
        struct timespec now;

        n = 2;
        self->x84 = 52;
        self->x76 = self->x152;
        self->x80 = 20;
        iov[0].iov_base = &self->flags;
        iov[1].iov_base = self->sense;
        iov[0].iov_len = 52;
        iov[1].iov_len = 20;
        if (self->x92) {
            if (self->flags & 0x200000) {
                self->x88 = self->x136;
            } else {
                n = 3;
                iov[2].iov_base = self->data;
                iov[2].iov_len = self->x92;
                self->x88 = 72;
            }
        }
        r = devctlv(self->fd, 0xc0340c07, n, n, iov, iov, 0);
        good = self->status == 1;
        if ((ok = r == 0) & good)
            return 0;
        atapi_check(self, &self->flags, self->sense, &x36, &result, 0);
        int retry = ok;
        if (ok <= 0) {
            struct timespec t0, t1;
            int failed = 1;

            if (clock_gettime(retry, &t0) == -1)
                puts(s_start);
            do {
                retry++;
                close(self->fd);
                usleep(250000);
                self->fd = open(s_cd0, 0);
                if (self->fd != -1) {
                    if (clock_gettime(0, &t1) == -1)
                        puts(s_stop);
                    failed = 0;
                    if (t1.tv_sec - t0.tv_sec > self->timeout) {
                        self->timed_out = 1;
                        return 0x8000000a;
                    }
                } else
                    nv_trace_print(nv_trace_get(), 1, s_open_failed, retry);
            } while (failed);
        }
        if (!((good = self->status != 1) & 1))
            return 0;
        if (self->has_dev) {
            struct timespec t0, t1;

            usleep(250000);
            if (clock_gettime(0, &t0) == -1)
                puts(s_start);
            for (;;) {
                if (!NV_FAILED(self->dev->vt->load(self->dev, self->x172, self->x176, self->x168)))
                    break;
                if (self->dev->vt->retry(self->dev) == 0)
                    return 0x8000000a;
                usleep(250000);
                if (clock_gettime(0, &t1) == -1)
                    puts(s_stop);
                if (t1.tv_sec - t0.tv_sec > self->timeout) {
                    self->dev->vt->abort(self->dev);
                    self->timed_out = 1;
                    return 0x8000000a;
                }
            }
        }
        if (result != 1)
            return 0x8000000a;
        if (clock_gettime(0, &now) == -1)
            puts(s_stop);
        if (__builtin_expect(now.tv_sec - start.tv_sec > self->timeout, 1)) {
            nv_trace_print(nv_trace_get(), 3, s_bail);
            self->timed_out = 1;
            return 0x8000000a;
        }
    }
}
