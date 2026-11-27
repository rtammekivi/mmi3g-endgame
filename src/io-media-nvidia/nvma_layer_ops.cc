/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
extern int nvma_error __asm__("d_0838215c");

struct nvma_head {
    char pad0[16];
    unsigned char type;
    char pad11[19];
    unsigned int caps;
    char pad28[0x198 - 40];
};

struct nvma_disp {
    char pad0[0x418];
    nvma_head heads[4];
};

struct nvma_layer {
    char pad0[32];
    nvma_disp *disp;
    unsigned char head;
    char pad25[23];
    unsigned char lut_id;
    char pad3d[3];
    char *lut_addr;
    char pad44[4];
    unsigned char lut_dirty;
    char pad49;
    short x;
    short y;
    char pad4e[2];
    unsigned int *gamma;
};

struct nvma_ops {
    void *pad0[5];
    int (*enable)(nvma_layer *l, int on);
    void *pad18[5];
    void (*gamma_update)(nvma_layer *l);
    int (*set_alpha)(nvma_layer *l, float a);
    void *pad34[18];
    int (*lut_update)(nvma_layer *l, int f);
    void (*set_pos)(nvma_layer *l, int x, int y);
    void *pad84;
    int (*set_key)(nvma_layer *l, int k);
    void *pad8c[6];
    int (*set_mode)(nvma_layer *l, int m);
    int (*set_level)(nvma_layer *l, float a);
};
extern nvma_ops nvma_ops_obj __asm__("d_082c53f8");

void nvma_dev_copy(nvma_disp *d, unsigned char id, char *dst, int dpitch, unsigned short w, unsigned short h, const void *src, int spitch, int flag) __asm__("FUN_0814aac0");

int nvma_layer_set_alpha(nvma_layer *l, float a) __asm__("FUN_0814d7e0");
int nvma_layer_set_alpha(nvma_layer *l, float a)
{
    if (l->disp->heads[l->head].type != 2) {
        nvma_error = 0x195;
        return 0;
    }
    if (a > 1.0)
        a = 1.0f;
    else if (a < 0.0)
        a = 0.0f;
    nvma_ops_obj.set_alpha(l, a);
    return 1;
}

int nvma_layer_set_level(nvma_layer *l, float a) __asm__("FUN_0814d880");
int nvma_layer_set_level(nvma_layer *l, float a)
{
    if (!(l->disp->heads[l->head].caps & 8)) {
        nvma_error = 0x19c;
        return 0;
    }
    if (a < 0.0)
        a = 0.0f;
    else if (a > 1.0)
        a = 1.0f;
    if (!nvma_ops_obj.set_level(l, a)) {
        nvma_error = 3;
        return 0;
    }
    return 1;
}

int nvma_layer_set_gamma(nvma_layer *l, const unsigned short *r, const unsigned short *g, const unsigned short *b)
    __asm__("FUN_0814d900");
int nvma_layer_set_gamma(nvma_layer *l, const unsigned short *r, const unsigned short *g, const unsigned short *b)
{
    unsigned int *p = l->gamma;
    for (int i = 0; i < 256; i++)
        *p++ = (*b++ >> 6) | ((*g++ & 0xffc0) << 4) | ((*r++ & 0xffc0) << 14);
    nvma_ops_obj.gamma_update(l);
    return 1;
}

int nvma_layer_set_lut(nvma_layer *l, const void *lut) __asm__("FUN_0814d960");
int nvma_layer_set_lut(nvma_layer *l, const void *lut)
{
    nvma_dev_copy(l->disp, l->lut_id, l->lut_addr, 0x100, 0x100, 64, lut, 0x100, 1);
    if (l->lut_dirty)
        nvma_ops_obj.lut_update(l, 1);
    return 1;
}
