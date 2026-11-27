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

void gf_fill_e3(gf_out *o, gf_pal *p, unsigned char c0, unsigned char a0, unsigned char c1, unsigned char a1,
                unsigned char c2, unsigned char a2, unsigned char c3, unsigned char a3) __asm__("FUN_081f1700");
void gf_fill_e3(gf_out *o, gf_pal *p, unsigned char c0, unsigned char a0, unsigned char c1, unsigned char a1,
                unsigned char c2, unsigned char a2, unsigned char c3, unsigned char a3)
{
    o->d3[0] = (c0 << 4) | a0;
    o->d3[1] = (c1 << 4) | a1;
    o->d3[2] = (c2 << 4) | a2;
    o->d3[3] = (c3 << 4) | a3;
}

void gf_fill_a3(gf_out *o, gf_pal *p, unsigned char c0, unsigned char a0, unsigned char c1, unsigned char a1,
                unsigned char c2, unsigned char a2, unsigned char c3, unsigned char a3) __asm__("FUN_081f1760");
void gf_fill_a3(gf_out *o, gf_pal *p, unsigned char c0, unsigned char a0, unsigned char c1, unsigned char a1,
                unsigned char c2, unsigned char a2, unsigned char c3, unsigned char a3)
{
    o->d3[0] = (a0 << 4) | c0;
    o->d3[1] = (a1 << 4) | c1;
    o->d3[2] = (a2 << 4) | c2;
    o->d3[3] = (a3 << 4) | c3;
}

void gf_fill_b3(gf_out *o, gf_pal *p, unsigned char c0, unsigned char a0, unsigned char c1, unsigned char a1,
                unsigned char c2, unsigned char a2, unsigned char c3, unsigned char a3) __asm__("FUN_081f17c0");
void gf_fill_b3(gf_out *o, gf_pal *p, unsigned char c0, unsigned char a0, unsigned char c1, unsigned char a1,
                unsigned char c2, unsigned char a2, unsigned char c3, unsigned char a3)
{
    unsigned *d = o->d2 + 3;
    { unsigned char *c = p->rgb[c0]; d[1] = c[2] | (c[1] << 8) | (c[0] << 16) | (a0 << 28); }
    { unsigned char *c = p->rgb[c1]; d[2] = c[2] | (c[1] << 8) | (c[0] << 16) | (a1 << 28); }
    { unsigned char *c = p->rgb[c2]; d[3] = c[2] | (c[1] << 8) | (c[0] << 16) | (a2 << 28); }
    { unsigned char *c = p->rgb[c3]; d[4] = c[2] | (c[1] << 8) | (c[0] << 16) | (a3 << 28); }
}
