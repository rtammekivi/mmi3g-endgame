/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
struct NvDev {
    char pad[72];
    volatile int busy;
};

struct Pb {
    int handle;
    int x4;
    NvDev *dev;
    int xc;
    int x10;
    int put;
    int free;
    unsigned *buf;
    unsigned long long seq;
    unsigned long long last;
    unsigned long long wrap;
};

struct NvHal {
    void *f[16];
    void (*yield)(int);
};

extern NvHal nv_hal __asm__("d_082c53f8");
void pb_make_room(Pb *pb, int n) __asm__("FUN_081518e0");
void pb_kick(Pb *pb) __asm__("FUN_081519a0");

static inline void pb_begin(Pb *pb, int subch, int method, int n)
{
    if (pb->free <= n)
        pb_make_room(pb, n);
    pb->buf[pb->put++] = (n << 18) | (subch << 13) | method;
    pb->free -= n + 1;
}

static inline void pb_out(Pb *pb, unsigned v)
{
    pb->buf[pb->put++] = v;
}

unsigned long long pb_fence(Pb *pb) __asm__("FUN_0814b960");
unsigned long long pb_fence(Pb *pb)
{
    pb->seq++;
    if ((pb->seq & 0xffffffffULL) == 0) {
        pb->wrap = pb->seq;
        if (pb->free <= 1)
            pb_make_room(pb, 1);
        pb->buf[pb->put++] = 0x40050;
        pb->free -= 2;
        pb->buf[pb->put++] = 0;
        pb_kick(pb);
        while (pb->dev->busy)
            nv_hal.yield(pb->handle);
        unsigned long long s = pb->seq;
        pb->last = s;
        pb->seq = s + 1;
    }
    return pb->seq;
}

struct NvSurf {
    unsigned offset;
    int x4;
    unsigned handle;
};

void pb_set_dst(Pb *pb, NvSurf *s, unsigned pitch) __asm__("FUN_0814ba20");
void pb_set_dst(Pb *pb, NvSurf *s, unsigned pitch)
{
    if (pb->free <= 2)
        pb_make_room(pb, 2);
    pb->buf[pb->put++] = 0x80060;
    pb->free -= 3;
    pb->buf[pb->put++] = s->handle;
    pb->buf[pb->put++] = s->offset << 4;
    if (pb->free <= 1)
        pb_make_room(pb, 1);
    pb->buf[pb->put++] = 0x4006c;
    pb->free -= 2;
    pb->buf[pb->put++] = pitch;
    pb_kick(pb);
}

struct NvSync {
    unsigned offset;
    volatile int count;
    unsigned handle;
    int xc;
    int x10;
    char local;
};

static inline int atomic_fetch_inc(volatile int *p)
{
    int old;
    __asm__ __volatile__("mov %1,r1\n1: .short 0x0163\n\tmov r0,%0\n\tadd #1,r0\n\t.short 0x0173\n\tbf 1b"
                         : "=&r"(old) : "r"(p) : "r0", "r1", "r2", "r3", "t", "memory");
    return old;
}

int pb_sync_release(Pb *pb, NvSync *s) __asm__("FUN_0814bb00");
int pb_sync_release(Pb *pb, NvSync *s)
{
    int v = 0;
    if (!s->local)
        v = atomic_fetch_inc(&s->count);
    if (pb->free <= 3)
        pb_make_room(pb, 3);
    pb->buf[pb->put++] = 0xc0060;
    pb->free -= 4;
    pb->buf[pb->put++] = s->handle;
    pb->buf[pb->put++] = s->offset << 4;
    pb->buf[pb->put++] = v;
    return v + 1;
}

struct NvGr {
    char pad[88];
    Pb *pb;
};

void nv_gr_set_state(NvGr *g, unsigned char fmt, unsigned char c, unsigned char d, int x, int y, int w, int h)
    __asm__("FUN_0814be60");

void nv_gr_fill(NvGr *g, unsigned char fmt, unsigned char c, int x, int y, unsigned short a, unsigned short b,
                unsigned short e, unsigned short f, unsigned color) __asm__("FUN_0814bba0");
void nv_gr_fill(NvGr *g, unsigned char fmt, unsigned char c, int x, int y, unsigned short a, unsigned short b,
                unsigned short e, unsigned short f, unsigned color)
{
    Pb *pb = g->pb;
    nv_gr_set_state(g, fmt, c, 0, x, x, y, y);
    if (pb->free <= 3)
        pb_make_room(pb, 3);
    pb->buf[pb->put++] = 0xca3fc;
    pb->free -= 4;
    pb->buf[pb->put++] = color;
    pb->buf[pb->put++] = b | (a << 16);
    pb->buf[pb->put++] = f | (e << 16);
    pb_kick(pb);
}

void nv_gr_blit(NvGr *g, unsigned char fmt, unsigned char c, unsigned char d, int x, int y, int w, int h,
                unsigned short sx, unsigned short sy, unsigned short dx, unsigned short dy, unsigned short cw,
                unsigned short ch) __asm__("FUN_0814bc60");
void nv_gr_blit(NvGr *g, unsigned char fmt, unsigned char c, unsigned char d, int x, int y, int w, int h,
                unsigned short sx, unsigned short sy, unsigned short dx, unsigned short dy, unsigned short cw,
                unsigned short ch)
{
    Pb *pb = g->pb;
    nv_gr_set_state(g, fmt, c, d, x, y, w, h);
    if (pb->free <= 3)
        pb_make_room(pb, 3);
    pb->buf[pb->put++] = 0xcc300;
    pb->free -= 4;
    pb->buf[pb->put++] = sx | (sy << 16);
    pb->buf[pb->put++] = dx | (dy << 16);
    pb->buf[pb->put++] = cw | (ch << 16);
    pb_kick(pb);
}

void pb_wait_seq(Pb *pb, unsigned long long seq) __asm__("FUN_0814b0c0");

void pb_finish(Pb *pb) __asm__("FUN_0814bd40");
void pb_finish(Pb *pb)
{
    unsigned long long s = pb_fence(pb);
    if (pb->free <= 1)
        pb_make_room(pb, 1);
    pb->buf[pb->put++] = 0x40050;
    pb->free -= 2;
    pb->buf[pb->put++] = (unsigned)s;
    pb_kick(pb);
    pb_wait_seq(pb, s);
}

struct NvU64 {
    unsigned lo;
    unsigned hi;
};

NvU64 nv_parity64(NvU64 x) __asm__("FUN_0814bde0");
NvU64 nv_parity64(NvU64 x)
{
    x.lo ^= x.lo >> 1;
    x.lo ^= x.lo >> 2;
    x.lo ^= x.lo >> 4;
    x.lo ^= x.lo >> 8;
    x.lo ^= x.lo >> 16;
    x.hi ^= x.hi >> 1;
    x.hi ^= x.hi >> 2;
    x.hi ^= x.hi >> 4;
    x.hi ^= x.hi >> 8;
    x.hi ^= x.hi >> 16;
    if (x.hi & 1)
        x.lo = ~x.lo;
    return x;
}

void nv_gr_set_state(NvGr *g, unsigned char fmt, unsigned char c, unsigned char d, int x, int y, int w, int h)
{
    Pb *pb = g->pb;
    int f = fmt == 2 ? 5 : fmt == 4 ? 11 : 1;
    if (d) {
        if (pb->free <= 1)
            pb_make_room(pb, 1);
        pb->buf[pb->put++] = 0x40184;
        pb->free -= 2;
        if (d == 1)
            pb->buf[pb->put++] = 1;
        else
            pb->buf[pb->put++] = 2;
    }
    if (c) {
        if (pb->free <= 1)
            pb_make_room(pb, 1);
        pb->buf[pb->put++] = 0x40188;
        pb->free -= 2;
        if (c == 1)
            pb->buf[pb->put++] = 1;
        else
            pb->buf[pb->put++] = 2;
    }
    if (pb->free <= 4)
        pb_make_room(pb, 4);
    pb->buf[pb->put++] = 0x100300;
    pb->free -= 5;
    pb->buf[pb->put++] = f;
    pb->buf[pb->put++] = h | (w << 16);
    pb->buf[pb->put++] = y;
    pb->buf[pb->put++] = x;
}
