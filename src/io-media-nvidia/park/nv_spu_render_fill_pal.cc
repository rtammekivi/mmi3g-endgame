/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __fpscr_values=0x0837a6b4 */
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

unsigned gf_rgb444(unsigned char y, unsigned char cb, unsigned char cr) __asm__("FUN_081f10e0");
unsigned gf_rgb888(unsigned char y, unsigned char cb, unsigned char cr) __asm__("FUN_081f1200");

void gf_fill_c1(gf_out *o, gf_pal *p) __asm__("FUN_081f1400");
void gf_fill_c1(gf_out *o, gf_pal *p)
{
    int i = 0;
    unsigned *d = o->d;
    for (; i < 4; i++) {
        unsigned char *c = p->rgb[p->color[i]];
        *d++ = gf_rgb444(c[0], c[1], c[2]) | (p->alpha[i] << 12);
    }
}

void gf_fill_d1(gf_out *o, gf_pal *p) __asm__("FUN_081f1480");
void gf_fill_d1(gf_out *o, gf_pal *p)
{
    int i = 0;
    unsigned *d = o->d;
    for (; i < 4; i++) {
        unsigned char *c = p->rgb[p->color[i]];
        *d++ = gf_rgb888(c[0], c[1], c[2]) | (p->alpha[i] << 28);
    }
}

void gf_fill_c2(gf_out *o, gf_pal *p) __asm__("FUN_081f1600");
void gf_fill_c2(gf_out *o, gf_pal *p)
{
    unsigned *d = o->d2;
    unsigned char *cp = o->color;
    unsigned char *ap = o->alpha;
    for (int i = 0; i < 4; i++) {
        unsigned char *c = p->rgb[*cp];
        *d = gf_rgb444(c[0], c[1], c[2]) | (*ap << 12);
        d++;
        cp++;
        ap++;
    }
}

void gf_fill_d2(gf_out *o, gf_pal *p) __asm__("FUN_081f1680");
void gf_fill_d2(gf_out *o, gf_pal *p)
{
    int i = 0;
    unsigned *d = o->d2;
    for (; i < 4; i++) {
        unsigned char *c = p->rgb[o->color[i]];
        *d++ = gf_rgb888(c[0], c[1], c[2]) | (o->alpha[i] << 28);
    }
}

void gf_fill_c3(gf_out *o, gf_pal *p, unsigned char c0, unsigned char a0, unsigned char c1, unsigned char a1,
                unsigned char c2, unsigned char a2, unsigned char c3, unsigned char a3) __asm__("FUN_081f18a0");
void gf_fill_c3(gf_out *o, gf_pal *p, unsigned char c0, unsigned char a0, unsigned char c1, unsigned char a1,
                unsigned char c2, unsigned char a2, unsigned char c3, unsigned char a3)
{
    unsigned *d = o->d2 + 3;
    { unsigned char *c = p->rgb[c0]; d[1] = gf_rgb444(c[0], c[1], c[2]) | (a0 << 12); }
    { unsigned char *c = p->rgb[c1]; d[2] = gf_rgb444(c[0], c[1], c[2]) | (a1 << 12); }
    { unsigned char *c = p->rgb[c2]; d[3] = gf_rgb444(c[0], c[1], c[2]) | (a2 << 12); }
    { unsigned char *c = p->rgb[c3]; d[4] = gf_rgb444(c[0], c[1], c[2]) | (a3 << 12); }
}

void gf_fill_d3(gf_out *o, gf_pal *p, unsigned char c0, unsigned char a0, unsigned char c1, unsigned char a1,
                unsigned char c2, unsigned char a2, unsigned char c3, unsigned char a3) __asm__("FUN_081f19a0");
void gf_fill_d3(gf_out *o, gf_pal *p, unsigned char c0, unsigned char a0, unsigned char c1, unsigned char a1,
                unsigned char c2, unsigned char a2, unsigned char c3, unsigned char a3)
{
    unsigned *d = o->d2 + 3;
    { unsigned char *c = p->rgb[c0]; d[1] = gf_rgb888(c[0], c[1], c[2]) | (a0 << 28); }
    { unsigned char *c = p->rgb[c1]; d[2] = gf_rgb888(c[0], c[1], c[2]) | (a1 << 28); }
    { unsigned char *c = p->rgb[c2]; d[3] = gf_rgb888(c[0], c[1], c[2]) | (a2 << 28); }
    { unsigned char *c = p->rgb[c3]; d[4] = gf_rgb888(c[0], c[1], c[2]) | (a3 << 28); }
}
