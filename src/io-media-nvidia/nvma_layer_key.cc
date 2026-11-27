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

int nvma_layer_set_key(nvma_layer *l, int k) __asm__("FUN_0814da20");
int nvma_layer_set_key(nvma_layer *l, int k)
{
    if (!(l->disp->heads[l->head].caps & 0x10000)) {
        nvma_error = 0x320;
        return 0;
    }
    int r = nvma_ops_obj.set_key(l, k);
    if (!r)
        nvma_error = 3;
    return r;
}

int nvma_layer_enable(nvma_layer *l, int on) __asm__("FUN_0814daa0");
int nvma_layer_enable(nvma_layer *l, int on)
{
    int e = 1;
    if (!on)
        e = 0;
    if (!nvma_ops_obj.enable(l, e)) {
        nvma_error = 3;
        return 0;
    }
    return 1;
}

int nvma_layer_set_mode(nvma_layer *l, int m) __asm__("FUN_0814dae0");
int nvma_layer_set_mode(nvma_layer *l, int m)
{
    if (!(l->disp->heads[l->head].caps & 8)) {
        nvma_error = 0x19c;
        return 0;
    }
    if (!nvma_ops_obj.set_mode(l, m)) {
        nvma_error = 3;
        return 0;
    }
    return 1;
}
