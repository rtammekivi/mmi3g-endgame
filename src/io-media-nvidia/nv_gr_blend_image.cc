/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
#define NV_START(f, subch, method, n)                                                                                  \
    do {                                                                                                               \
        if ((f)->free <= (n))                                                                                          \
            nv_fifo_wait((f), (n));                                                                                    \
        (f)->buf[(f)->put++] = ((n) << 18) | ((subch) << 13) | (method);                                              \
        (f)->free -= (n) + 1;                                                                                          \
    } while (0)
#define NV_OUT(f, v) ((f)->buf[(f)->put++] = (v))

struct nv_fifo {
    void *dev;
    int chid;
    void *ch;
    char padc[20 - 12];
    int put;
    int free;
    unsigned int *buf;
};

struct nv_gr {
    char pad0[88];
    nv_fifo *fifo;
};

struct nv_rect {
    short x0;
    short y0;
    short x1;
    short y1;
};

void nv_fifo_wait(nv_fifo *f, int n) __asm__("FUN_081518e0");
void nv_fifo_kick(nv_fifo *f) __asm__("FUN_081519a0");

void pb_scaler_set(nv_fifo *f, unsigned offset, unsigned size, unsigned short x, unsigned short y, unsigned fmt)
    __asm__("FUN_081537a0");
void nv_image_setup(nv_fifo *f, int i, unsigned offset, unsigned pitch, unsigned w, unsigned short h, unsigned fmt,
                    unsigned point) __asm__("FUN_08153320");

struct nv_picture {
    char pad0[20];
    int field;
    char pad18[36 - 24];
    unsigned short w;
    unsigned short h;
    unsigned int offset_c;
    unsigned int pitch;
    char pad30[116 - 48];
    unsigned int offset_y;
};

struct nv_image {
    char pad0[24];
    unsigned short w;
    unsigned short h;
    unsigned int pitch;
    char pad20[40 - 32];
    unsigned int offset;
};

struct nv_layer {
    char pad0[88];
    nv_gr *gr;
    int x5c;
    unsigned short w;
    unsigned short h;
    char pad64[1172 - 100];
    unsigned char colour_std;
    char pad495[1240 - 1173];
    unsigned int pitch;
    int field;
    char pad4e0[1276 - 1248];
    unsigned int offset_y;
    int x500;
    unsigned int offset_c;
    int x508;
    unsigned int offset_y2;
    int x510;
    unsigned int offset_c2;
    unsigned char chroma_full;
};

#define nv_float_bits(v) (*(unsigned int *)&(v))

void nv_gr_blend_image(nv_layer *l, const nv_picture *pic, const nv_rect *dst, const nv_image *img, const nv_rect *src,
                     unsigned char bypass) __asm__("FUN_08161a20");
void nv_gr_blend_image(nv_layer *l, const nv_picture *pic, const nv_rect *dst, const nv_image *img, const nv_rect *src,
                     unsigned char bypass)
{
    nv_fifo *f = l->gr->fifo;
    int field;
    unsigned int fmt;
    unsigned int offset_y, w, pitch_y, offset_c, cw, ch, pitch_c, h;
    float sx0, sx1, sy0, sy1;
    float x0, x1, y0, y1;
    float cx0, cx1, cy0, cy1;
    int dx0, dy0, dx1, dy1;

    if (pic) {
        field = pic->field;
        offset_y = pic->offset_y;
        w = pic->w;
        h = pic->h;
        pitch_y = pic->pitch;
        offset_c = pic->offset_c;
        cw = w >> 1;
        ch = h >> 1;
        pitch_c = pitch_y;
    } else {
        field = l->field;
        pitch_y = l->pitch;
        w = l->w;
        h = l->h;
        if (l->chroma_full) {
            pitch_c = pitch_y * 2;
            offset_y = l->offset_y2;
            offset_c = l->offset_c2;
            cw = w;
            ch = h;
        } else {
            pitch_c = pitch_y;
            offset_y = l->offset_y;
            offset_c = l->offset_c;
            cw = w >> 1;
            ch = (unsigned short)(h >> 1);
        }
    }
    l->field = 3;
    l->chroma_full = 1;
    sx0 = src->x0;
    sy0 = src->y0;
    sx1 = src->x1;
    sy1 = src->y1;
    dx0 = dst->x0;
    dx1 = dst->x1;
    dy0 = dst->y0;
    dy1 = dst->y1;
    if (dx0 > dx1) {
        int t = dx0;
        float s = sx0;
        dx0 = dx1;
        dx1 = t;
        sx0 = sx1;
        sx1 = s;
    }
    if (dy0 > dy1) {
        int t = dy0;
        float s = sy0;
        dy0 = dy1;
        dy1 = t;
        sy0 = sy1;
        sy1 = s;
    }
    float scale_x = (sx1 - sx0) / (dx1 - dx0);
    float scale_y = (sy1 - sy0) / (dy1 - dy0);
    int ox0 = dx0, ox1 = dx1, oy0 = dy0, oy1 = dy1;
    dx0 = (dx0 - 2) & ~1;
    dx1 = (dx1 + 3) & ~1;
    dy0 = (dy0 - 2) & ~1;
    dy1 = (dy1 + 3) & ~1;
    if (dx0 < 0)
        dx0 = 0;
    if (dx1 > w)
        dx1 = w;
    if (dy0 < 0)
        dy0 = 0;
    if (dy1 > h)
        dy1 = h;
    sx0 -= (ox0 - dx0) * scale_x;
    sx1 += (dx1 - ox1) * scale_x;
    sy0 -= (oy0 - dy0) * scale_y;
    sy1 += (dy1 - oy1) * scale_y;
    x0 = dx0;
    x1 = dx1;
    y0 = dy0;
    y1 = dy1;
    cx0 = x0 * 0.5;
    cx1 = x1 * 0.5;
    dx0 &= 0xffff;
    dx1 &= 0xffff;
    cy0 = y0 * 0.5;
    cy1 = y1 * 0.5;
    switch (field) {
    case 1:
        y0 *= 0.5;
        y1 *= 0.5;
        y0 += 0.25;
        y1 += 0.25;
        cy0 *= 0.5;
        cy1 *= 0.5;
        cy0 += 0.25;
        cy1 += 0.25;
        h >>= 1;
        ch >>= 1;
        pitch_y *= 2;
        pitch_c *= 2;
        break;
    case 2:
        y0 *= 0.5;
        y1 *= 0.5;
        y0 -= 0.25;
        y1 -= 0.25;
        cy0 *= 0.5;
        cy1 *= 0.5;
        cy0 -= 0.25;
        cy1 -= 0.25;
        offset_y += pitch_y;
        offset_c += pitch_c;
        h >>= 1;
        ch >>= 1;
        pitch_y *= 2;
        pitch_c *= 2;
        break;
    }
    NV_START(f, 1, 0x304, 1);
    NV_OUT(f, 0);
    pb_scaler_set(f, l->offset_y2, l->pitch, l->w, l->h, 9);
    nv_image_setup(f, 0, img->offset, img->pitch, img->w, img->h, 0x901, 0x22000000);
    if (!bypass) {
        nv_image_setup(f, 1, offset_y, pitch_y, w, h, 0x981, field == 3 ? 0x11000000 : 0x22000000);
        fmt = 0x900;
    } else {
        fmt = 0;
        NV_START(f, 1, 0x22c, 1);
        NV_OUT(f, fmt);
    }
    NV_START(f, 1, 0x270, 1);
    NV_OUT(f, 0xff0000);
    NV_START(f, 1, 0x260, 1);
    NV_OUT(f, 0);
    NV_START(f, 1, 0x278, 1);
    NV_OUT(f, 0);
    NV_START(f, 1, 0x268, 1);
    NV_OUT(f, 0x01080000);
    NV_START(f, 1, 0x280, 1);
    NV_OUT(f, 0x20c0);
    NV_START(f, 1, 0x284, 1);
    NV_OUT(f, 0x10000000);
    NV_START(f, 1, 0x288, 2);
    NV_OUT(f, 0x180c0000 | fmt);
    NV_OUT(f, 0);
    NV_START(f, 1, 0xdfc, 1);
    NV_OUT(f, 8);
    NV_START(f, 1, 0xc90, 2);
    NV_OUT(f, nv_float_bits(sx0));
    NV_OUT(f, nv_float_bits(sy0));
    NV_START(f, 1, 0xcb8, 2);
    NV_OUT(f, nv_float_bits(x0));
    NV_OUT(f, nv_float_bits(y0));
    NV_START(f, 1, 0xc28, 2);
    NV_OUT(f, dy0 << 16 | dx0);
    NV_OUT(f, 0);
    NV_START(f, 1, 0xc90, 2);
    NV_OUT(f, nv_float_bits(sx1));
    NV_OUT(f, nv_float_bits(sy0));
    NV_START(f, 1, 0xcb8, 2);
    NV_OUT(f, nv_float_bits(x1));
    NV_OUT(f, nv_float_bits(y0));
    NV_START(f, 1, 0xc28, 2);
    NV_OUT(f, dy0 << 16 | dx1);
    NV_OUT(f, 0);
    NV_START(f, 1, 0xc90, 2);
    NV_OUT(f, nv_float_bits(sx1));
    NV_OUT(f, nv_float_bits(sy1));
    NV_START(f, 1, 0xcb8, 2);
    NV_OUT(f, nv_float_bits(x1));
    NV_OUT(f, nv_float_bits(y1));
    NV_START(f, 1, 0xc28, 2);
    NV_OUT(f, dy1 << 16 | dx1);
    NV_OUT(f, 0);
    NV_START(f, 1, 0xc90, 2);
    NV_OUT(f, nv_float_bits(sx0));
    NV_OUT(f, nv_float_bits(sy1));
    NV_START(f, 1, 0xcb8, 2);
    NV_OUT(f, nv_float_bits(x0));
    NV_OUT(f, nv_float_bits(y1));
    NV_START(f, 1, 0xc28, 2);
    NV_OUT(f, dy1 << 16 | dx0);
    NV_OUT(f, 0);
    NV_START(f, 1, 0xdfc, 1);
    NV_OUT(f, 0);
    nv_fifo_kick(f);
    pb_scaler_set(f, l->offset_c2, l->pitch * 2, l->w, l->h, 10);
    if (!bypass) {
        nv_image_setup(f, 1, offset_c, pitch_c, cw, ch, 0xb81, 0x22000000);
        fmt = 0x900;
    } else {
        fmt = 0x1100;
    }
    NV_START(f, 1, 0x270, 2);
    NV_OUT(f, 0x8000ff00);
    NV_OUT(f, 0xff);
    NV_START(f, 1, 0x268, 1);
    NV_OUT(f, 0x01080208);
    NV_START(f, 1, 0x280, 1);
    NV_OUT(f, 0x30cd);
    NV_START(f, 1, 0x26c, 1);
    NV_OUT(f, 0x020c010d);
    NV_START(f, 1, 0x284, 1);
    NV_OUT(f, 0x20000c00);
    NV_START(f, 1, 0x288, 1);
    NV_OUT(f, 0x180c0000 | fmt);
    NV_START(f, 1, 0xdfc, 1);
    NV_OUT(f, 8);
    NV_START(f, 1, 0xc90, 2);
    NV_OUT(f, nv_float_bits(sx0));
    NV_OUT(f, nv_float_bits(sy0));
    NV_START(f, 1, 0xcb8, 2);
    NV_OUT(f, nv_float_bits(cx0));
    NV_OUT(f, nv_float_bits(cy0));
    NV_START(f, 1, 0xc28, 2);
    NV_OUT(f, dy0 << 16 | dx0);
    NV_OUT(f, 0);
    NV_START(f, 1, 0xc90, 2);
    NV_OUT(f, nv_float_bits(sx1));
    NV_OUT(f, nv_float_bits(sy0));
    NV_START(f, 1, 0xcb8, 2);
    NV_OUT(f, nv_float_bits(cx1));
    NV_OUT(f, nv_float_bits(cy0));
    NV_START(f, 1, 0xc28, 2);
    NV_OUT(f, dy0 << 16 | dx1);
    NV_OUT(f, 0);
    NV_START(f, 1, 0xc90, 2);
    NV_OUT(f, nv_float_bits(sx1));
    NV_OUT(f, nv_float_bits(sy1));
    NV_START(f, 1, 0xcb8, 2);
    NV_OUT(f, nv_float_bits(cx1));
    NV_OUT(f, nv_float_bits(cy1));
    NV_START(f, 1, 0xc28, 2);
    NV_OUT(f, dy1 << 16 | dx1);
    NV_OUT(f, 0);
    NV_START(f, 1, 0xc90, 2);
    NV_OUT(f, nv_float_bits(sx0));
    NV_OUT(f, nv_float_bits(sy1));
    NV_START(f, 1, 0xcb8, 2);
    NV_OUT(f, nv_float_bits(cx0));
    NV_OUT(f, nv_float_bits(cy1));
    NV_START(f, 1, 0xc28, 2);
    NV_OUT(f, dy1 << 16 | dx0);
    NV_OUT(f, 0);
    NV_START(f, 1, 0xdfc, 1);
    NV_OUT(f, 0);
    nv_fifo_kick(f);
}

int nv_gr_ready(void) __asm__("FUN_08162e80");
int nv_gr_ready(void)
{
    return 1;
}
