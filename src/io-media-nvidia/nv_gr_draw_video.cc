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

struct nv_surf {
    char pad0[32];
    unsigned int offset;
};

struct nv_target {
    char pad0[20];
    unsigned char enable;
    unsigned char src;
    unsigned char dst;
    char pad17[2];
    unsigned char eq;
    char pad1a[2];
    unsigned int color;
    nv_gr *gr;
    unsigned short x;
    unsigned short y;
    unsigned int size;
    char pad2c[124 - 44];
    nv_surf surf;
};

struct nv_rect {
    short x0;
    short y0;
    short x1;
    short y1;
};

void nv_fifo_wait(nv_fifo *f, int n) __asm__("FUN_081518e0");
void nv_fifo_kick(nv_fifo *f) __asm__("FUN_081519a0");
void nv_blend_load(nv_target *t) __asm__("FUN_08153180");
void nv_target_load(nv_target *t) __asm__("FUN_08153860");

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

struct nv_layer {
    char pad0[96];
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

void nv_gr_draw_video(nv_layer *l, nv_target *t, const nv_rect *dst, const nv_picture *pic, const nv_rect *src)
    __asm__("FUN_08160e80");
void nv_gr_draw_video(nv_layer *l, nv_target *t, const nv_rect *dst, const nv_picture *pic, const nv_rect *src)
{
    nv_fifo *f = t->gr->fifo;
    float cx0, cy0, cx1, cy1;
    int dx0, dy0, dx1, dy1;
    unsigned int offset_y, w, offset_c, cw;
    unsigned int ch, h;
    unsigned int pitch_c, pitch_y;
    int field;
    float x0, y0, x1, y1;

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
    x0 = src->x0;
    x1 = src->x1;
    y0 = src->y0;
    y1 = src->y1;
    if (!pic && l->chroma_full) {
        cx0 = x0;
        cx1 = x1;
        cy0 = y0;
        cy1 = y1;
    } else {
        cx0 = x0 * 0.5;
        cx1 = x1 * 0.5;
        cy0 = y0 * 0.5;
        cy1 = y1 * 0.5;
    }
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
        pitch_y *= 2;
        pitch_c *= 2;
        h >>= 1;
        ch >>= 1;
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
        pitch_y *= 2;
        pitch_c *= 2;
        h >>= 1;
        ch >>= 1;
        break;
    }
    dx0 = dst->x0 & 0xffff;
    dx1 = dst->x1 & 0xffff;
    dy0 = dst->y0;
    dy1 = dst->y1;
    NV_START(f, 1, 0x290, 1);
    if (l->colour_std != 1)
        NV_OUT(f, 0x10000000);
    else
        NV_OUT(f, 0x30000000);
    nv_blend_load(t);
    nv_target_load(t);
    NV_START(f, 1, 0x270, 2);
    NV_OUT(f, 0xff0000);
    NV_OUT(f, 0xffff);
    NV_START(f, 1, 0x260, 1);
    NV_OUT(f, 0);
    NV_START(f, 1, 0x278, 1);
    NV_OUT(f, 0);
    NV_START(f, 1, 0x268, 1);
    NV_OUT(f, 0x01080209);
    NV_START(f, 1, 0x280, 1);
    NV_OUT(f, 0xc00);
    NV_START(f, 1, 0x284, 1);
    NV_OUT(f, 0x10000000);
    NV_START(f, 1, 0x288, 2);
    NV_OUT(f, 12);
    NV_OUT(f, 0x2000);
    nv_image_setup(f, 0, offset_y, pitch_y, w, h, 0x981, 0x22000000);
    nv_image_setup(f, 1, offset_c, pitch_c, cw, ch, 0xd81, 0x22000000);
    NV_START(f, 1, 0xdfc, 1);
    NV_OUT(f, 8);
    NV_START(f, 1, 0xc90, 2);
    NV_OUT(f, nv_float_bits(x0));
    NV_OUT(f, nv_float_bits(y0));
    NV_START(f, 1, 0xcb8, 2);
    NV_OUT(f, nv_float_bits(cx0));
    NV_OUT(f, nv_float_bits(cy0));
    NV_START(f, 1, 0xc28, 2);
    NV_OUT(f, dy0 << 16 | dx0);
    NV_OUT(f, 0);
    NV_START(f, 1, 0xc90, 2);
    NV_OUT(f, nv_float_bits(x1));
    NV_OUT(f, nv_float_bits(y0));
    NV_START(f, 1, 0xcb8, 2);
    NV_OUT(f, nv_float_bits(cx1));
    NV_OUT(f, nv_float_bits(cy0));
    NV_START(f, 1, 0xc28, 2);
    NV_OUT(f, dy0 << 16 | dx1);
    NV_OUT(f, 0);
    NV_START(f, 1, 0xc90, 2);
    NV_OUT(f, nv_float_bits(x1));
    NV_OUT(f, nv_float_bits(y1));
    NV_START(f, 1, 0xcb8, 2);
    NV_OUT(f, nv_float_bits(cx1));
    NV_OUT(f, nv_float_bits(cy1));
    NV_START(f, 1, 0xc28, 2);
    NV_OUT(f, dy1 << 16 | dx1);
    NV_OUT(f, 0);
    NV_START(f, 1, 0xc90, 2);
    NV_OUT(f, nv_float_bits(x0));
    NV_OUT(f, nv_float_bits(y1));
    NV_START(f, 1, 0xcb8, 2);
    NV_OUT(f, nv_float_bits(cx0));
    NV_OUT(f, nv_float_bits(cy1));
    NV_START(f, 1, 0xc28, 2);
    NV_OUT(f, dy1 << 16 | dx0);
    NV_OUT(f, 0);
    NV_START(f, 1, 0xdfc, 1);
    NV_OUT(f, 0);
    NV_START(f, 1, 0x290, 1);
    NV_OUT(f, 0);
    nv_fifo_kick(f);
}
