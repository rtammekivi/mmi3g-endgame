/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-thread-jumps */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c close=0x08045e10 devctl=0x08045690 memcpy=0x0804524c */
#define SWAP32(x) ((((x) >> 24) & 0xff) | (((x) >> 8) & 0xff00) | (((x) & 0xff00) << 8) | (((x) & 0xff) << 24))
#define SWAP24(x) ((((x) >> 16) & 0xff) | ((x) & 0xff00) | (((x) & 0xff) << 16))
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
extern const char s_passthru_failed[] __asm__("s_082a63d8");
extern const char s_no_drive_err_cb[] __asm__("s_082a640c");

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
    int (*on_err)(struct drive_err_cb *cb, int read, int key, int asc, int ascq, int *res);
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

struct cd_cdb {
    unsigned char op;
    unsigned char flags;
    unsigned int lba;
    unsigned int count : 24;
    unsigned char mode;
} __attribute__((packed));

struct cd_pt {
    union {
        unsigned int flags;
    };
    char x4[17];
    unsigned char cdb_len;
    char x16[10];
    union {
        unsigned int dlen;
    };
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
int cd_send_passthru(struct cd_drive *d) __asm__("FUN_080aae40");

int cd_read10(struct cd_drive *const d, unsigned int lba, unsigned int *count, char *buf)
{
    unsigned int be, c;
    struct cd_cdb *cdb;
    int r;
    int res;

    for (;;) {
        *count = d->single ? 1 : *count;
        __builtin_memset(&d->pt, 0, sizeof(d->pt));
        cdb = (struct cd_cdb *)d->pt.cdb;
        be = SWAP32(lba);
        c = SWAP24(*count);
        d->pt.cdb_len = 12;
        d->pt.dlen = *count << 11;
        d->pt.flags = 0x200040;
        cdb->op = 0x28;
        cdb->flags = 0;
        cdb->mode = 0xf0;
        cdb->lba = be;
        cdb->count = c;
        r = cd_send_passthru(d);
        int ok = (unsigned int)~r >> 31;
        if (ok && !d->single) {
            memcpy(buf, d->pt_data, *count << 11);
            d->retries = 32;
            return 0;
        }
        if (ok) {
            memcpy(buf, d->pt_data, *count << 11);
            if (--d->retries == 0)
                d->single = 0;
            return 0;
        }
        if (d->single)
            break;
        d->single = 1;
        if (r == 0 || !d->retry_once)
            continue;
        d->retry_once = 0;
        break;
    }
    d->retries = 32;
    d->single = 0;
    nv_trace_print(nv_trace_get(), 1, s_passthru_failed, r, lba);
    if (r == 0)
        goto fail;
    d->vt->reset_cache(d);
    if (d->err_cb->cb != 0) {
        d->err_cb->cb->vt->on_err(d->err_cb->cb, 1, d->sense[2] & 15, d->sense[12], d->sense[13], &res);
        switch (res) {
        case 0:
            return 0x8000000a;
        case 1:
            return 0x80000040;
        case 2:
            return 0x80000041;
        case 3:
            return 0x8000004d;
        }
        return 0x8000000a;
    }
    nv_trace_print(nv_trace_get(), 1, s_no_drive_err_cb);
fail:
    return 0x8000000a;
}
