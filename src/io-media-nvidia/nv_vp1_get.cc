/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct hd_cmdbuf {
    int idx, cnt;
    unsigned char *base;
    int id, wr;
    void *f20;
    int f24, len;
    int pad[10];
};

struct hd_out {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int v3(void *d);
    virtual int open(int *id, unsigned char **base, unsigned *avail);
    virtual int release(int id);
    virtual int lock(int *h, void **p, unsigned *size);
    virtual int unlock(int h);
    virtual int submit(hd_cmdbuf *b);
};

struct hd_ring {
    unsigned char *base;
    int id;
    unsigned wr, avail;
    int cnt;
    void *f20;
    int f24;
    unsigned pos, size;
};

static inline int hd_failed(int r)
{
    return r < 0;
}

static inline int hd_ok(int r)
{
    return r >= 0;
}

struct CNvH264PredVP1 {
    void *vptr;
    unsigned m4, m8;
    hd_ring ring[4];
    short *m156;
    unsigned char *m160;
    void *m164;
    void *m168;
    hd_out *m172;
    int m176, m180, m184;
    char pad188[0x25c - 188];
    int hist[5];

    int flush2() __asm__("FUN_08251540");
    int get(int f, int n, int idx, unsigned char **pp, int *pn) __asm__("FUN_082515e0");
};

int CNvH264PredVP1::get(int f, int n, int idx, unsigned char **pp, int *pn)
{
    hd_ring *r = &ring[idx];
    unsigned need = 0x480;
    unsigned lim = 0x400;
    if (!f) {
        need = n * 36;
        lim = 0x200;
    }
    __asm__ ("" : "+r" (r));
    if (r->avail && (r->wr + need > r->avail || r->pos * 2 + lim > r->size)) {
        if (idx > 1)
            flush2();
        hd_cmdbuf b;
        b.idx = idx;
        b.base = r->base;
        b.f20 = r->f20;
        b.cnt = r->cnt;
        b.id = r->id;
        b.wr = r->wr;
        b.f24 = r->f24;
        b.len = r->pos * 2;
        m172->submit(&b);
        m172->release(r->id);
        m172->unlock(r->f24);
        r->avail = 0;
    }
    int rc;
    if (!r->avail) {
        hist[2] = 0;
        hist[1] = 0;
        hist[0] = 0;
        hist[4] = 0;
        hist[3] = 0;
        rc = m172->open(&r->id, &r->base, &r->avail);
        r->cnt = 0;
        r->wr = 0;
        if (hd_ok(rc)) {
            void *t;
            rc = m172->lock(&r->f24, &t, &r->size);
            r->f20 = t;
            r->pos = 0;
            if (hd_failed(rc)) {
                m172->release(r->id);
                r->avail = 0;
                r->base = 0;
            }
        }
    } else
        rc = 0;
    if (__builtin_expect(!hd_ok(rc), 0)) {
        *pp = 0;
        *pn = 0;
        return 0x8000000a;
    }
    *pp = r->base + r->wr;
    *pn = (int)r->f20 + r->pos * 2;
    return 0;
}
