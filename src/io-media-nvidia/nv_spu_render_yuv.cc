/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __fpscr_values=0x0837a6b4 */
struct gf_rsub {
    int x0;
    int x4;
    int x8;
    int x12;
    int x16;
    int x20;
    int x24;
    int x28;
    int x32;
    int x36;
    int x40;
    int x44;
    int state;
    short x52;
    unsigned short pos;
    short x56;
};

struct gf_dim {
    unsigned short w;
    unsigned short h;
};

struct gf_render {
    char pad0[8];
    unsigned char *data;
    char pad12[124 - 12];
    gf_rsub sub;
    char pad184[0x34408 - 184];
    gf_dim dim;
};

int gf_skip(gf_render *r) __asm__("FUN_081f1040");
int gf_skip(gf_render *r)
{
    r->sub.pos += 14;
    return 0;
}

int gf_size(gf_render *r) __asm__("FUN_081f1060");
int gf_size(gf_render *r)
{
    r->sub.x56 = 0;
    unsigned short pos = r->sub.pos;
    r->dim.w = r->data[pos] << 8;
    r->dim.w |= r->data[pos + 1];
    r->dim.h = r->data[pos + 2] << 8;
    r->dim.h |= r->data[pos + 3];
    if (r->dim.w > 0xcfe4 || r->dim.h > 0xcfe3) {
        r->sub.state = 4;
        return 1;
    }
    r->sub.state = 1;
    return 0;
}

unsigned gf_rgb444(unsigned char y, unsigned char cb, unsigned char cr) __asm__("FUN_081f10e0");
unsigned gf_rgb444(unsigned char y, unsigned char cb, unsigned char cr)
{
    float l = ((float)y - 16.0) * 1.164;
    int r, g, b;
    r = (int)(l + 1.596 * ((float)cr - 128.0));
    g = (int)(l - 0.391 * ((float)cb - 128.0) - 0.813 * ((float)cr - 128.0));
    b = (int)(l + 2.018 * ((float)cb - 128.0));
    if (r < 0) r = 0;
    if (r > 255) r = 255;
    if (g < 0) g = 0;
    if (g > 255) g = 255;
    if (b < 0) b = 0;
    if (b > 255) b = 255;
    return ((unsigned char)r >> 4 << 8) | (g & 0xf0) | ((unsigned)b >> 4 & 15);
}

unsigned gf_rgb888(unsigned char y, unsigned char cb, unsigned char cr) __asm__("FUN_081f1200");
unsigned gf_rgb888(unsigned char y, unsigned char cb, unsigned char cr)
{
    float l = ((float)y - 16.0) * 1.164;
    int r, g, b;
    r = (int)(l + 1.596 * ((float)cr - 128.0));
    g = (int)(l - 0.391 * ((float)cb - 128.0) - 0.813 * ((float)cr - 128.0));
    b = (int)(l + 2.018 * ((float)cb - 128.0));
    if (r < 0) r = 0;
    if (r > 255) r = 255;
    if (g < 0) g = 0;
    if (g > 255) g = 255;
    if (b < 0) b = 0;
    if (b > 255) b = 255;
    return (r << 16) | (g << 8) | b;
}

struct gf_pal {
    char pad0[32];
    unsigned char color[4];
    unsigned char alpha[4];
    char pad40[52 - 40];
    unsigned char rgb[16][3];
};

struct gf_out {
    char pad0[0x3442c];
    unsigned char color[4];
    unsigned char alpha[4];
    char pad34434[0x344a0 - 0x34434];
    unsigned d[4];
    unsigned d2[4];
    unsigned d3[4];
};

void gf_fill_e1(gf_out *o, gf_pal *p) __asm__("FUN_081f1320");
void gf_fill_e1(gf_out *o, gf_pal *p)
{
    unsigned *d = o->d;
    for (int i = 0; i < 4; i++)
        *d++ = (p->color[i] << 4) | p->alpha[i];
}

void gf_fill_a1(gf_out *o, gf_pal *p) __asm__("FUN_081f1360");
void gf_fill_a1(gf_out *o, gf_pal *p)
{
    unsigned *d = o->d;
    for (int i = 0; i < 4; i++)
        *d++ = (p->alpha[i] << 4) | p->color[i];
}

void gf_fill_b1(gf_out *o, gf_pal *p) __asm__("FUN_081f13a0");
void gf_fill_b1(gf_out *o, gf_pal *p)
{
    int i = 0;
    unsigned *d = o->d;
    for (; i < 4; i++) {
        unsigned char *c = p->rgb[p->color[i]];
        *d++ = c[2] | (c[1] << 8) | (c[0] << 16) | (p->alpha[i] << 28);
    }
}

void gf_fill_c1(gf_out *o, gf_pal *p) __asm__("FUN_081f1400");
void gf_fill_c1(gf_out *o, gf_pal *p)
{
    unsigned *d = o->d;
    for (int i = 0; i < 4; i++) {
        unsigned char *c = p->rgb[p->color[i]];
        *d = gf_rgb444(c[0], c[1], c[2]) | (p->alpha[i] << 12);
        d++;
    }
}

void gf_fill_d1(gf_out *o, gf_pal *p) __asm__("FUN_081f1480");
void gf_fill_d1(gf_out *o, gf_pal *p)
{
    unsigned *d = o->d;
    for (int i = 0; i < 4; i++) {
        unsigned char *c = p->rgb[p->color[i]];
        *d = gf_rgb888(c[0], c[1], c[2]) | (p->alpha[i] << 28);
        d++;
    }
}
