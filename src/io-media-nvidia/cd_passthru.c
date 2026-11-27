/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c close=0x08045e10 devctl=0x08045690 memcpy=0x0804524c */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern struct nv_trace nv_trace_obj __asm__("d_083807ac");
#define NV_TRACE (&nv_trace_obj)
extern char nv_trace_guard __asm__("d_0838079c");
#define NV_TRACE_GUARD (&nv_trace_guard)

int atexit(void (*fn)(void));
void *_Znaj(unsigned int n);
int close(int fd);
int devctl(int fd, int dcmd, void *data, int nbytes, int *info);
void *memcpy(void *d, const void *s, unsigned int n);
void cd_trace_tcf(void) __asm__("FUN_080ac220");
void nv_trace_print(struct nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");

extern const char s_cdromread_failed[] __asm__("s_082a6398");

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

struct drive_err_cb;
struct drive_err_cb_vt {
    void (*on_err)(struct drive_err_cb *cb, int read, int key, int asc, int ascq, int *res);
};
struct drive_err_cb {
    struct drive_err_cb_vt *vt;
};
struct drive_err_holder {
    struct drive_err_cb *cb;
};

struct cd_drive;
struct cd_drive_vt {
    void *fn[9];
    int (*reset_cache)(struct cd_drive *d);
};

struct cd_pt {
    unsigned int flags;
    char x4[17];
    unsigned char cdb_len;
    char x16[10];
    unsigned int dlen;
    unsigned char cdb[12];
    int x48;
};

struct cd_drive {
    struct cd_drive_vt *vt;
    int x4;
    int x8;
    int fd;
    int cache2048;
    int x20;
    unsigned int raw_lba;
    int raw_idx;
    int cache;
    unsigned int raw_avail;
    unsigned int raw_end;
    int raw_cache;
    unsigned int lba;
    unsigned int start;
    unsigned int end;
    struct cd_pt pt;
    unsigned char sense[14];
    char x126[6];
    char *pt_data;
    int x136;
    int retries;
    int single;
    int x148;
    int x152;
    struct drive_err_holder *err_cb;
    int x160;
    int x164;
    int x168;
    int x172;
    int x176;
    int retry_once;
};

int cd_close(struct cd_drive *d) __asm__("FUN_080aa440");
int cd_reset_cache(struct cd_drive *d) __asm__("FUN_080aa480");
int cd_set_164(struct cd_drive *d, int a) __asm__("FUN_080aa4a0");
int cd_set_168(struct cd_drive *d, int a, int b, int c) __asm__("FUN_080aa4c0");
int cd_read_raw(struct cd_drive *d, unsigned int lba, int n, char *buf, unsigned int size) __asm__("FUN_080aa4e0");
int cd_read_raw_cached(struct cd_drive *d, unsigned int lba, int n, char *buf) __asm__("FUN_080aa520");
int cd_cdromread(struct cd_drive *d, int lba, int n, int *hdr) __asm__("FUN_080aa640");
int cd_set_cache2048(struct cd_drive *d, int on) __asm__("FUN_080aa740");
int cd_read_sector(struct cd_drive *d, unsigned int lba, char *buf) __asm__("FUN_080aa760");
int cd_read10(struct cd_drive *d, unsigned int lba, unsigned int *count, char *buf) __asm__("FUN_080aa8c0");
int cd_readcd(struct cd_drive *d, unsigned int lba, unsigned int n, char *buf) __asm__("FUN_080aac40");

int cd_close(struct cd_drive *d)
{
    if (d->fd >= 0)
        close(d->fd);
    d->fd = -1;
    return 0;
}

int cd_reset_cache(struct cd_drive *d)
{
    d->raw_avail = 0;
    d->raw_idx = 0;
    d->raw_lba = 0;
    d->lba = 0;
    d->start = 0;
    d->end = 0;
    return 0;
}

int cd_set_164(struct cd_drive *d, int a)
{
    d->x164 = a;
    return 0;
}

int cd_set_168(struct cd_drive *d, int a, int b, int c)
{
    d->x168 = a;
    d->x172 = b;
    d->x176 = c;
    return 0;
}

int cd_read_raw(struct cd_drive *d, unsigned int lba, int n, char *buf, unsigned int size)
{
    if (d->fd >= 0) {
        if (size >= (unsigned int)(n * 2352))
            return cd_read_raw_cached(d, lba, n, buf);
        return 0x8000000a;
    }
    return 0x8000000a;
}

int cd_read_raw_cached(struct cd_drive *d, unsigned int lba, int n, char *buf)
{
    int r = 0;
    unsigned int cnt;

    if (n != 1 || !d->raw_cache)
        return cd_readcd(d, lba, n, buf);
    if (lba != d->raw_lba || d->raw_avail == 0) {
        cnt = d->raw_end - lba;
        if (cnt > 64)
            cnt = 64;
        if (cd_readcd(d, lba, cnt, (char *)d->cache) < 0)
            return 0x8000000a;
        d->raw_avail = cnt;
        d->raw_idx = r;
        d->raw_lba = lba;
    }
    memcpy(buf, (char *)d->cache + d->raw_idx * 2352, n * 2352);
    d->raw_lba += n;
    d->raw_idx += n;
    d->raw_avail -= n;
    if (d->raw_idx == 64) {
        cnt = 64;
        if (d->raw_lba < d->raw_end) {
            if (d->raw_lba + 64 > d->raw_end)
                cnt = d->raw_end - d->raw_lba;
            r = cd_readcd(d, d->raw_lba, cnt, (char *)d->cache);
            d->raw_avail += cnt;
            if (d->raw_idx == 64)
                d->raw_idx = 0;
        }
    }
    return r;
}

int cd_cdromread(struct cd_drive *d, int lba, int n, int *hdr)
{
    int r;

    hdr[0] = lba - 150;
    hdr[1] = n;
    hdr[2] = 0;
    r = devctl(d->fd, 0xc00c0c3d, hdr, n * 2352, 0);
    if (r == 0)
        return 0;
    nv_trace_print(nv_trace_get(), 1, s_cdromread_failed, r, lba);
    return 0x8000000b;
}

int cd_set_cache2048(struct cd_drive *d, int on)
{
    d->cache2048 = on;
    return 0;
}

int cd_read_sector(struct cd_drive *d, unsigned int lba, char *buf)
{
    unsigned int n = 1;
    unsigned int cnt;
    int r = 0;

    if (!d->cache2048)
        return cd_read10(d, lba, &n, buf);
    if (lba != d->lba || d->raw_avail == 0) {
        if (d->raw_avail == 0 || lba < d->start || lba >= d->end) {
            cnt = 64;
            r = cd_read10(d, lba, &cnt, (char *)d->cache);
            if ((unsigned int)r >> 31)
                return r;
            d->raw_avail = cnt;
            d->raw_idx = 0;
            d->lba = lba;
            d->start = lba;
            d->end = lba + cnt;
        } else {
            d->lba = lba;
            d->raw_idx = lba - d->start;
        }
    }
    memcpy(buf, (char *)d->cache + d->raw_idx * 2048, n * 2048);
    d->lba += n;
    d->raw_idx += n;
    d->raw_avail -= n;
    if (d->raw_idx == 64) {
        unsigned int l = d->lba;
        cnt = 64;
        r = cd_read10(d, l, &cnt, (char *)d->cache);
        d->raw_avail += cnt;
        d->start = l;
        d->end = l + cnt;
        if (d->raw_idx == 64)
            d->raw_idx = 0;
    }
    return r;
}
