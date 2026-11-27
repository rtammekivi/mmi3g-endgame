/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __divdi3_i4=0x08045630 */
static inline bool NV_FAILED(int r) { return r < 0; }

struct NvCdOwner {
    char pad0[8];
    void *owner;
};

struct NvCdTime {
    long long pos;
    int valid;
    int x12;
};

struct NvCdAInfo {
    int type;
    int pad4;
    int rate;
    int ch;
    int freq;
    int bits;
    int pad24[8];
    int x56;
    int pad60[2];
    int x68;
};

struct NvCdSrc {
    void *vt;
    char pad4[0x44];
    volatile float speed;
    char pad4c[0x30];
    NvCdOwner o;
    char ev[0x2c];
    void *ptr;
    unsigned long long size;
    int flags;
    int xc4;
    int xc8;
    int xcc;
    int xd0;
    char queue[4];
};

int nv_cd_init(void *e, int x) __asm__("FUN_0819dba0");
int nv_cd_destroy(void *e) __asm__("FUN_0819dbc0");
int nv_cd_start(void *e, int x, int a, int b) __asm__("FUN_0819dc00");
int nv_cd_size(void *e, int x, unsigned long long *d) __asm__("FUN_0819dca0");
int nv_cd_flags(void *e, int *f) __asm__("FUN_0819fc00");
int nv_queue_init(void *q, int size) __asm__("FUN_08106b80");
int nv_queue_destroy(void *q) __asm__("FUN_08106ba0");

int nv_cd_src_open(NvCdSrc *s, void *owner) __asm__("FUN_080f3de0");
int nv_cd_src_open(NvCdSrc *s, void *owner)
{
    s->o.owner = owner;
    int r = nv_cd_init(s->ev, 0);
    if (__builtin_expect(NV_FAILED(r), 1))
        return r;
    r = nv_queue_init(s->queue, 0x930);
    if (NV_FAILED(r)) {
        nv_cd_destroy(s->ev);
        return r;
    }
    return 0;
}

int nv_cd_src_close(NvCdSrc *s) __asm__("FUN_080f3e60");
int nv_cd_src_close(NvCdSrc *s)
{
    nv_queue_destroy(s->queue);
    nv_cd_destroy(s->ev);
    return 0;
}

int nv_cd_src_start(NvCdSrc *s, int x) __asm__("FUN_080f3ea0");
int nv_cd_src_start(NvCdSrc *s, int x)
{
    int r = nv_cd_size(s->ev, x, &s->size);
    if (__builtin_expect(NV_FAILED(r), 1))
        return r;
    r = nv_cd_start(s->ev, x, 0, 0);
    if (NV_FAILED(r))
        return r;
    r = nv_cd_flags(s->ev, &s->flags);
    s->xc4 = 0;
    s->xc8 = 0;
    s->xcc = 0;
    s->xd0 = 1;
    return r;
}

int nv_cd_src_get_time(NvCdSrc *s, NvCdTime *t) __asm__("FUN_080f3f40");
int nv_cd_src_get_time(NvCdSrc *s, NvCdTime *t)
{
    long long v = s->size >> 2;
    t->pos = v * 90000 / 44100;
    t->valid = 1;
    t->x12 = 1;
    return 0;
}

int nv_cd_src_one(NvCdSrc *s) __asm__("FUN_080f3fc0");
int nv_cd_src_one(NvCdSrc *s)
{
    return 1;
}
