/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memset=0x08045954 */
extern "C" void *memset(void *, int, unsigned) throw();

struct hf_rect16 {
    unsigned short x0;
    unsigned short y0;
    unsigned short x1;
    unsigned short y1;
};

struct hf_clip_win {
    char pad0[20];
    hf_rect16 r;
};

struct hf_spu_out {
    char pad0[0x34424];
    hf_rect16 src;
    char pad3442c[0x34490 - 0x3442c];
    int cx0;
    int cx1;
    int cy0;
    int cy1;
};

int hf_spu_clip(hf_spu_out *o, hf_clip_win *w) __asm__("FUN_08259a20");
int hf_spu_clip(hf_spu_out *o, hf_clip_win *w)
{
    o->cx0 = o->src.x0;
    o->cx1 = o->src.x1;
    o->cy0 = o->src.y0;
    o->cy1 = o->src.y1;
    if (o->cx0 < w->r.x0)
        o->cx0 = w->r.x0;
    if (o->cx1 > w->r.x1)
        o->cx1 = w->r.x1;
    if (o->cy0 < w->r.y0)
        o->cy0 = w->r.y0;
    if (o->cy1 > w->r.y1)
        o->cy1 = w->r.y1;
    if (o->cx0 > o->cx1)
        return 1;
    return o->cy0 > o->cy1;
}

struct hf_spu_buf {
    char pad0[16];
    unsigned char *buf;
    unsigned short width;
    unsigned short height;
    unsigned short stride;
};

void hf_spu_clear(hf_spu_buf *b, hf_clip_win *w) __asm__("FUN_08259ac0");
void hf_spu_clear(hf_spu_buf *b, hf_clip_win *w)
{
    unsigned char *buf = b->buf;
    if (!buf)
        return;
    int y = 0;
    int off = 0;
    for (; y < w->r.y0; y++) {
        memset(buf + off, 0, b->width);
        off += b->stride;
    }
    int right = b->width - w->r.x1 - 1;
    if (right < 0)
        right = 0;
    for (; y < w->r.y1; y++) {
        if (w->r.x0)
            memset(buf + off, 0, w->r.x0);
        if (right)
            memset(&buf[off + w->r.x1 + 1], 0, right);
        off += b->stride;
    }
    for (; y < b->height; y++) {
        memset(buf + off, 0, b->width);
        off += b->stride;
    }
}

void hf_spu_clear16(hf_spu_buf *b, hf_clip_win *w) __asm__("FUN_08259c00");
void hf_spu_clear16(hf_spu_buf *b, hf_clip_win *w)
{
    unsigned char *buf = b->buf;
    if (!buf)
        return;
    int y = 0;
    int off = 0;
    for (; y < w->r.y0; y++) {
        memset(buf + off, 0, b->width * 2);
        off += b->stride;
    }
    int right = b->width - w->r.x1 - 1;
    if (right < 0)
        right = 0;
    for (; y < w->r.y1; y++) {
        if (w->r.x0)
            memset(buf + off, 0, w->r.x0 * 2);
        if (right) {
            int rx = w->r.x1 + 1;
            memset(&buf[rx * 2 + off], 0, right * 2);
        }
        off += b->stride;
    }
    for (; y < b->height; y++) {
        memset(buf + off, 0, b->width * 2);
        off += b->stride;
    }
}

void hf_spu_clear32(hf_spu_buf *b, hf_clip_win *w) __asm__("FUN_08259d40");
void hf_spu_clear32(hf_spu_buf *b, hf_clip_win *w)
{
    unsigned char *buf = b->buf;
    if (!buf)
        return;
    int y = 0;
    int off = 0;
    for (; y < w->r.y0; y++) {
        memset(buf + off, 0, b->width * 4);
        off += b->stride;
    }
    int right = b->width - w->r.x1 - 1;
    if (right < 0)
        right = 0;
    for (; y < w->r.y1; y++) {
        if (w->r.x0)
            memset(buf + off, 0, w->r.x0 * 4);
        if (right) {
            int rx = w->r.x1 + 1;
            memset(&buf[rx * 4 + off], 0, right * 4);
        }
        off += b->stride;
    }
    for (; y < b->height; y++) {
        memset(buf + off, 0, b->width * 4);
        off += b->stride;
    }
}
