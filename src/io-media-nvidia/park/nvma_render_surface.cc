/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
struct nvma_hw {
    char pad0[44];
    volatile unsigned int put;
    char pad30[52 - 48];
    volatile unsigned int get;
};

struct nvma_dev {
    char pad0[0x200];
    volatile unsigned int busy;
    char pad204[0x2fc - 0x204];
    nvma_hw hw;
};

struct nvma_ring {
    int handle;
    nvma_dev *dev;
    int cur;
    int max;
    int end;
    int put;
    unsigned int *buf;
    unsigned char flush;
    char pad1d[36 - 29];
    unsigned long long seq;
    unsigned long long fence;
    unsigned long long fence_base;
};

struct nvma_obj {
    char pad0[0x2c8];
    nvma_ring *ring;
};

struct nvma_context {
    char pad0[16];
    nvma_obj *obj;
};

struct nvma_surface {
    char pad0[36];
    unsigned short w;
    unsigned short h;
    unsigned int offset_c;
    unsigned int pitch;
    unsigned int status;
    unsigned long long used;
    unsigned long long rendered;
    char pad44[116 - 68];
    unsigned int offset_y;
};

struct nvma_macroblock {
    unsigned short x;
    unsigned short y;
    unsigned char type;
    unsigned char motion_type;
    unsigned char field_select;
    unsigned char dct_type;
    unsigned char dct_format;
    char pad9;
    short pmv[8];
    char pad1a[2];
    unsigned int index;
    unsigned short coded_block_pattern;
    unsigned short skip;
};

struct nvma_ring_ops {
    void (*wait)(int handle);
};
extern nvma_ring_ops nvma_ring_ops_obj __asm__("d_082c5438");

struct nv_pb_layer {
    unsigned char x0;
    unsigned char interlaced;
    unsigned char flags;
    unsigned char motion;
    unsigned short fmt;
    unsigned short x;
    unsigned short y;
    unsigned char field;
    char padb;
    const short *off;
    char pad10[20 - 16];
    unsigned char parity;
    char pad15[24 - 21];
    int second;
    int bob;
    int swap;
    unsigned int ctl;
};

typedef int (*nv_pb_emit)(unsigned int *pb, nv_pb_layer *s);
extern const nv_pb_emit nv_pb_overlay_tab[][4] __asm__("d_083750b8");
extern const short nv_pb_zero_mv[] __asm__("d_08382340");

void nvma_ring_reserve(nvma_ring *r, unsigned int n) __asm__("FUN_0815e880");
void nvma_ring_kick(nvma_ring *r) __asm__("FUN_0815e980");
const unsigned int *nvma_ring_pack(nvma_ring *r, const unsigned int *a, int fmt) __asm__("FUN_081609e0");

#define NVMA_OUT(r, v) ((r)->buf[(r)->put++] = (v))

static inline void nvma_ring_write(nvma_ring *r, const unsigned int *pb, int n)
{
    nvma_ring_reserve(r, n);
    const unsigned int *p = pb;
    unsigned int *d = r->buf + r->put;
    for (int i = n; i; i -= 4) {
        d[0] = p[0];
        d[1] = p[1];
        d[2] = p[2];
        d[3] = p[3];
        d += 4;
        p += 4;
    }
    r->put += n;
}

static inline void nvma_ring_flush(nvma_ring *r)
{
    if (r->put & 15)
        nvma_ring_reserve(r, 16 - (r->put & 15));
    for (;;) {
        if (!(r->put & 15))
            break;
        NVMA_OUT(r, 0x10000000);
    }
    nvma_ring_kick(r);
}

static inline unsigned int nv_pb_checker(nv_pb_layer *s)
{
    return 0x10000 | (unsigned short)((unsigned short)~s->x >> 4 << 15);
}

static inline unsigned int nv_pb_pos(const nv_pb_layer *s, unsigned int x, unsigned int y)
{
    if (!s->bob)
        y <<= 13;
    else
        y <<= 12;
    return x | y | 0xa0000000;
}

static inline void nv_pb_intra(unsigned int *pb, nv_pb_layer *s)
{
    unsigned int ctl = (s->bob << 19) | (s->parity << 17) | s->ctl;
    pb[0] = (s->swap << 23) | ctl | 0x9f000000;
    pb[1] = nv_pb_pos(s, s->x, s->y);
    pb[2] = ctl | 0x8c000000;
    pb[3] = nv_pb_pos(s, s->x, s->y >> 1);
}

void nvma_render_surface(nvma_context *ctx, nvma_surface *dst, nvma_surface *past, nvma_surface *future,
                         unsigned char structure, unsigned short field_offset, unsigned int flags, int num,
                         const nvma_macroblock *mb, const unsigned int *blocks) __asm__("FUN_081600c0");
void nvma_render_surface(nvma_context *ctx, nvma_surface *dst, nvma_surface *past, nvma_surface *future,
                         unsigned char structure, unsigned short field_offset, unsigned int flags, int num,
                         const nvma_macroblock *mb, const unsigned int *blocks)
{
    nv_pb_layer s;
    unsigned int pb[20];
    nvma_ring *r = ctx->obj->ring;
    int offset = field_offset * dst->pitch;
    unsigned int mask;
    int format;

    s.x0 = structure;
    s.bob = structure == 3;
    s.parity = structure == 2;
    s.second = !s.bob && (flags & 1);
    s.interlaced = 0;
    mask = 1;
    nvma_ring_reserve(r, 4);
    NVMA_OUT(r, 0x30000000 | dst->w << 12 | (dst->h - field_offset));
    NVMA_OUT(r, 0x31000000 | dst->pitch >> 5);
    NVMA_OUT(r, 0x20000000 | (dst->offset_y + offset) >> 5);
    NVMA_OUT(r, 0x21000000 | (dst->offset_c + (offset >> 1)) >> 5);
    if (past) {
        nvma_ring_reserve(r, 2);
        NVMA_OUT(r, 0x22000000 | (past->offset_y + offset) >> 5);
        NVMA_OUT(r, 0x23000000 | (past->offset_c + (offset >> 1)) >> 5);
        mask = 3;
        if (future) {
            nvma_ring_reserve(r, 2);
            NVMA_OUT(r, 0x24000000 | (future->offset_y + offset) >> 5);
            NVMA_OUT(r, 0x25000000 | (future->offset_c + (offset >> 1)) >> 5);
            mask = 7;
        } else {
            s.interlaced = 1;
        }
    }
    for (;; mb++) {
        if (num-- == 0)
            break;
        format = mb->dct_format & 3;
        const unsigned int *q;
        s.fmt = mb->coded_block_pattern & 63;
        s.flags = mb->type & mask;
        s.x = mb->x << 4;
        s.y = mb->y << 4;
        s.ctl = nv_pb_checker(&s);
        s.swap = s.bob && mb->dct_type == 1;
        unsigned short bit = 32;
        if (s.flags & 1) {
            s.fmt = 63;
            nv_pb_intra(pb, &s);
            nvma_ring_reserve(r, 4);
            unsigned int *d = r->buf + r->put;
            d[0] = pb[0];
            d[1] = pb[1];
            d[2] = pb[2];
            d[3] = pb[3];
            r->put += 4;
        } else {
            if (!(s.flags & 6) && !s.interlaced)
                continue;
            s.field = mb->field_select;
            s.motion = mb->motion_type & 3;
            if (!(s.flags & 6)) {
                s.off = nv_pb_zero_mv;
                s.field = s.parity;
                s.motion = s.bob ? 2 : 1;
                s.flags |= 2;
            } else {
                s.off = mb->pmv;
            }
            nvma_ring_write(r, pb, nv_pb_overlay_tab[s.bob][s.motion](pb, &s));
        }
        q = blocks + mb->index;
        for (; s.fmt; bit >>= 1) {
            if ((unsigned short)(s.fmt & bit)) {
                q = nvma_ring_pack(r, q, format);
                s.fmt ^= bit;
            }
        }
        bit = mb->skip;
        while (bit-- != 0) {
            s.x += 16;
            if (s.x >= dst->w) {
                s.x = 0;
                s.y += 16;
            }
            s.ctl = nv_pb_checker(&s);
            nvma_ring_write(r, pb, nv_pb_overlay_tab[s.bob][s.motion](pb, &s));
        }
        if (!(num & 15))
            nvma_ring_kick(r);
    }
    if ((++r->seq & 0xffffffffULL) == 0) {
        r->fence_base = r->seq;
        nvma_ring_reserve(r, 2);
        NVMA_OUT(r, 0x71000000);
        NVMA_OUT(r, 0);
        nvma_ring_reserve(r, 1);
        NVMA_OUT(r, 0x70000000);
        nvma_ring_flush(r);
        while (r->dev->hw.get != r->dev->hw.put)
            nvma_ring_ops_obj.wait(r->handle);
        for (;;) {
            if (!r->dev->busy)
                break;
            nvma_ring_ops_obj.wait(r->handle);
        }
        r->fence = r->seq;
        r->seq++;
    }
    dst->status |= 2;
    unsigned long long fence = r->seq & 0xffffffffULL;
    dst->rendered = fence;
    if (past) {
        past->status |= 1;
        past->used = fence;
        if (future) {
            future->status |= 1;
            future->used = fence;
        }
    }
    nvma_ring_reserve(r, 3);
    NVMA_OUT(r, 0x71000000);
    NVMA_OUT(r, fence);
    NVMA_OUT(r, 0x70000000);
    nvma_ring_flush(r);
}
