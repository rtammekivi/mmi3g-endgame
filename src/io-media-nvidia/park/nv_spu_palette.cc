/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct FpRgb {
    unsigned char r;
    unsigned char g;
    unsigned char b;
};

struct FpPalOut {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void Palette(int id, FpRgb *pal);
};

struct FpPalMutex {
    int x[1];
};

struct FpPalSpu {
    char pad[0xc4];
    FpPalOut *out;
    void *render;
    char pad2[0x4ec - 0xcc];
    FpPalMutex lock;
    char pad3[0x54c - 0x4f0];
    int id;
};

void fp_pal_lock(FpPalMutex *m) __asm__("FUN_0824bb60");
void fp_pal_unlock(FpPalMutex *m) __asm__("FUN_0824bba0");
void fp_pal_render_set(void *r, FpRgb *pal) __asm__("FUN_081eff60");

int fp_spu_palette(FpPalSpu *s, FpRgb *pal) __asm__("FUN_08193aa0");
int fp_spu_palette(FpPalSpu *s, FpRgb *pal)
{
    FpRgb p[16];
    if (s->out)
        s->out->Palette(s->id, pal);
    unsigned char *s0 = &pal->r, *s1 = &pal->g, *s2 = &pal->b;
    unsigned char *d = (unsigned char *)p;
    for (unsigned int i = 0, k = 0; i < 16; i++, k += 3) {
        *d++ = s0[k];
        *d++ = s1[k];
        *d++ = s2[k];
    }
    fp_pal_lock(&s->lock);
    fp_pal_render_set(s->render, p);
    fp_pal_unlock(&s->lock);
    return 0;
}
