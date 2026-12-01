/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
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

void gf_fill_e2(gf_out *o) __asm__("FUN_081f1500");
void gf_fill_e2(gf_out *o)
{
    int i = 0;
    unsigned *d = o->d2;
    for (; i < 4; i++)
        *d++ = (o->color[i] << 4) | o->alpha[i];
}

void gf_fill_a2(gf_out *o) __asm__("FUN_081f1540");
void gf_fill_a2(gf_out *o)
{
    int i = 0;
    unsigned *d = o->d2;
    for (; i < 4; i++)
        *d++ = (o->alpha[i] << 4) | o->color[i];
}

void gf_fill_b2(gf_out *o, gf_pal *p) __asm__("FUN_081f1580");
void gf_fill_b2(gf_out *o, gf_pal *p)
{
    int i = 0;
    unsigned *d = o->d2;
    for (; i < 4; i++) {
        unsigned char *c = p->rgb[o->color[i]];
        *d++ = c[2] | (c[1] << 8) | (c[0] << 16) | (o->alpha[i] << 28);
    }
}

void gf_fill_c2(gf_out *o, gf_pal *p) __asm__("FUN_081f1600");
void gf_fill_c2(gf_out *o, gf_pal *p)
{
    unsigned *d = o->d2;
    unsigned char *ap = o->alpha;
    unsigned char *cp = o->color;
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
    unsigned *d = o->d2;
    unsigned char *ap = o->alpha;
    unsigned char *cp = o->color;
    for (int i = 0; i < 4; i++) {
        unsigned char *c = p->rgb[*cp];
        *d = gf_rgb888(c[0], c[1], c[2]) | (*ap << 28);
        d++;
        cp++;
        ap++;
    }
}
