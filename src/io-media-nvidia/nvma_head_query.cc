/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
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
    char pad18[0x198 - 24];
};

struct nvma_disp {
    char pad0[0x414];
    unsigned char nheads;
    char pad415[3];
    nvma_head heads[4];
};

void nvma_head_cfg(nvma_disp *d, unsigned char head, nvma_layer_cfg *cfg) __asm__("FUN_081514a0");
int nvma_single_bit(unsigned int mask, unsigned char *bit) __asm__("FUN_0814db60");

int nvma_head_query(nvma_disp *d, unsigned int head, unsigned int fmt, unsigned short *w, unsigned short *h,
                    float *alpha) __asm__("FUN_0814d6e0");
int nvma_head_query(nvma_disp *d, unsigned int head, unsigned int fmt, unsigned short *w, unsigned short *h,
                    float *alpha)
{
    nvma_layer_cfg cfg;
    if (head >= d->nheads) {
        nvma_error = 0x190;
        return 0;
    }
    nvma_head *hd = &d->heads[head];
    if (hd->type == 2) {
        if ((fmt & ~hd->fmts) || !nvma_single_bit(fmt, &cfg.fmt)) {
            nvma_error = 0x193;
            return 0;
        }
    }
    cfg.w = *w;
    cfg.h = *h;
    cfg.alpha = *alpha;
    nvma_head_cfg(d, head, &cfg);
    *w = cfg.w;
    *h = cfg.h;
    *alpha = cfg.alpha;
    return 1;
}
