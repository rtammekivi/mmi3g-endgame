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

struct nv_texcoord {
    short u;
    short v;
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

static inline unsigned int nv_swap_rb(unsigned int c)
{
    return (c & 0xff) << 16 | (c & 0xff0000) >> 16 | (c & 0xff00ff00);
}

static inline void nv_target_load(nv_target *t)
{
    nv_surf *surf = &t->surf;
    nv_fifo *f = t->gr->fifo;
    unsigned int offset = surf->offset;
    unsigned int size = t->size;
    unsigned short x = t->x;
    unsigned short y = t->y;
    NV_START(f, 1, 0x200, 5);
    NV_OUT(f, x << 16);
    NV_OUT(f, y << 16);
    NV_OUT(f, 0x108);
    NV_OUT(f, size | (size << 16));
    NV_OUT(f, offset);
}

void nv_image_setup(nv_fifo *f, int i, unsigned offset, unsigned pitch, unsigned w, unsigned short h, unsigned fmt,
                    unsigned point) __asm__("FUN_08153320");

void nv_gr_blit_quad(nv_target *t, unsigned char alpha, unsigned char rect_tex, unsigned int offset,
                     unsigned int pitch, unsigned short w, unsigned short h, const nv_rect *r, const nv_texcoord *tc,
                     unsigned int *color) __asm__("FUN_08154060");
void nv_gr_blit_quad(nv_target *t, unsigned char alpha, unsigned char rect_tex, unsigned int offset,
                     unsigned int pitch, unsigned short w, unsigned short h, const nv_rect *r, const nv_texcoord *tc,
                     unsigned int *color)
{
    nv_fifo *f = t->gr->fifo;
    unsigned int fmt;
    int x0, y0, x1, y1;

    x0 = r->x0 & 0xffff;
    x1 = r->x1 & 0xffff;
    y0 = r->y0;
    y1 = r->y1;
    color[0] = nv_swap_rb(color[0]);
    color[1] = nv_swap_rb(color[1]);
    color[2] = nv_swap_rb(color[2]);
    color[3] = nv_swap_rb(color[3]);
    fmt = !alpha ? 0x900 : 0x980;
    if (rect_tex == 2)
        fmt |= 2;
    else
        fmt |= 1;
    nv_blend_load(t);
    nv_target_load(t);
    NV_START(f, 1, 0x260, 1);
    NV_OUT(f, 0x14180000);
    NV_START(f, 1, 0x278, 1);
    NV_OUT(f, 0xc0);
    NV_START(f, 1, 0x268, 1);
    if (!alpha)
        NV_OUT(f, 0x04080000);
    else
        NV_OUT(f, 0x04200000);
    NV_START(f, 1, 0x280, 1);
    NV_OUT(f, 0xc0);
    NV_START(f, 1, 0x284, 1);
    NV_OUT(f, 0x10000000);
    NV_START(f, 1, 0x288, 2);
    NV_OUT(f, 12);
    NV_OUT(f, 0x1c00);
    nv_image_setup(f, 0, offset, pitch, w, h, fmt, 0x22000000);
    NV_START(f, 1, 0x22c, 1);
    NV_OUT(f, 0);
    if (tc[0].v != tc[1].v) {
        NV_START(f, 1, 0x3f0, 1);
        NV_OUT(f, 0);
    }
    NV_START(f, 1, 0xdfc, 1);
    NV_OUT(f, 8);
    NV_START(f, 1, 0xc6c, 1);
    NV_OUT(f, color[0]);
    NV_START(f, 1, 0xc98, 1);
    NV_OUT(f, tc[0].v << 16 | (tc[0].u & 0xffff));
    NV_START(f, 1, 0xc28, 2);
    NV_OUT(f, x0 | y0 << 16);
    NV_OUT(f, 0);
    NV_START(f, 1, 0xc6c, 1);
    NV_OUT(f, color[1]);
    NV_START(f, 1, 0xc98, 1);
    NV_OUT(f, tc[1].v << 16 | (tc[1].u & 0xffff));
    NV_START(f, 1, 0xc28, 2);
    NV_OUT(f, x1 | y0 << 16);
    NV_OUT(f, 0);
    NV_START(f, 1, 0xc6c, 1);
    NV_OUT(f, color[2]);
    NV_START(f, 1, 0xc98, 1);
    NV_OUT(f, tc[2].v << 16 | (tc[2].u & 0xffff));
    NV_START(f, 1, 0xc28, 2);
    NV_OUT(f, x1 | y1 << 16);
    NV_OUT(f, 0);
    NV_START(f, 1, 0xc6c, 1);
    NV_OUT(f, color[3]);
    NV_START(f, 1, 0xc98, 1);
    NV_OUT(f, tc[3].v << 16 | (tc[3].u & 0xffff));
    NV_START(f, 1, 0xc28, 2);
    NV_OUT(f, x0 | y1 << 16);
    NV_OUT(f, 0);
    NV_START(f, 1, 0xdfc, 1);
    NV_OUT(f, 0);
    if (tc[0].v != tc[1].v) {
        NV_START(f, 1, 0x3f0, 1);
        NV_OUT(f, 3);
    }
    nv_fifo_kick(f);
}
