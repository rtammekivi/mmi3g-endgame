/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: calloc=0x08045510 free=0x08045e64 */
extern "C" void *calloc(unsigned int n, unsigned int size);
extern "C" void free(void *p);

extern int nvma_error __asm__("d_0838215c");

struct nvma_layer_cfg {
    unsigned short w;
    unsigned short h;
    int x4;
    float alpha;
    char padc[24];
    unsigned char fmt;
    unsigned char mode;
    char pad26[2];
};

struct nvma_head {
    char pad0[16];
    unsigned char type;
    char pad11[3];
    unsigned int fmts;
    char pad18[4];
    unsigned int modes;
    char pad20[0x198 - 32];
};

struct nvma_disp {
    char pad0[0x414];
    unsigned char nheads;
    unsigned char used;
    unsigned char used_fmts;
    char pad417;
    nvma_head heads[4];
};

struct nvma_layer {
    int type;
    nvma_disp *owner;
    char pad8[8];
    unsigned char head;
    char pad11[3];
    unsigned int fmt;
    unsigned short w;
    unsigned short h;
    float alpha;
    nvma_disp *disp;
    unsigned char head2;
    unsigned char port;
    char pad26[2];
    unsigned short cw;
    unsigned short ch;
    float calpha;
    nvma_layer_cfg *cfg;
    char pad34[116 - 52];
};

struct nvma_ops {
    void *pad0[2];
    int (*layer_open)(nvma_layer *l);
};
extern nvma_ops nvma_ops_obj __asm__("d_082c53f8");

void nvma_object_init(void *o) __asm__("FUN_08151fc0");
void nvma_head_cfg(nvma_disp *d, unsigned char head, nvma_layer_cfg *cfg) __asm__("FUN_081514a0");
int nvma_single_bit(unsigned int mask, unsigned char *bit) __asm__("FUN_0814db60");

nvma_layer *nvma_layer_create(nvma_disp *d, unsigned int head, unsigned int fmt, unsigned int mode, float alpha,
                              unsigned short w, unsigned short h) __asm__("FUN_0814c980");
nvma_layer *nvma_layer_create(nvma_disp *d, unsigned int head, unsigned int fmt, unsigned int mode, float alpha,
                              unsigned short w, unsigned short h)
{
    nvma_layer_cfg cfg;
    if (head >= d->nheads) {
        nvma_error = 0x190;
        return 0;
    }
    if ((d->used >> head) & 1) {
        nvma_error = 0x191;
        return 0;
    }
    nvma_layer *l = (nvma_layer *)calloc(1, sizeof(nvma_layer));
    if (!l) {
        nvma_error = 1;
        return 0;
    }
    nvma_head *hd = &d->heads[head];
    if (hd->type == 2) {
        if ((mode & ~hd->modes) || !nvma_single_bit(mode, &cfg.mode)) {
            nvma_error = 0x19a;
            free(l);
            return 0;
        }
        if (__builtin_expect((fmt & ~hd->fmts) || !nvma_single_bit(fmt, &cfg.fmt), 0)) {
            nvma_error = 0x193;
            free(l);
            return 0;
        }
    }
    cfg.w = w;
    __typeof__(cfg.h) *pbv0_ = &(cfg.h); *pbv0_ = h;
    cfg.alpha = alpha;
    nvma_head_cfg(d, head, &cfg);
    l->disp = d;
    l->head2 = head;
    l->ch = cfg.h;
    l->cw = cfg.w;
    { int z_; __asm__ volatile ("" : "=z" (z_)); }
    __typeof__(l->calpha) *pbv1_ = &(l->calpha); *pbv1_ = cfg.alpha;
    l->cfg = &cfg;
    if (!nvma_ops_obj.layer_open(l)) {
        free(l);
        return 0;
    }
    d->used |= 1 << head;
    d->used_fmts |= 1 << l->port;
    l->type = 1;
    __asm__ volatile ("" : : "r" (l));
    l->owner = d;
    nvma_object_init(l);
    l->fmt = fmt;
    l->w = l->cw;
    l->h = l->ch;
    l->head = head;
    l->alpha = l->calpha;
    return l;
}
