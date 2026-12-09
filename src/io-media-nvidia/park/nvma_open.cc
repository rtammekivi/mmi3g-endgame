/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: calloc=0x08045510 free=0x08045e64 */
extern "C" void *calloc(unsigned int n, unsigned int size);
extern "C" void free(void *p);

struct nvma_head {
    int a[11];
};

struct nvma_rec {
    nvma_head head;
    char pad2c[0x98 - 44];
    char data[256];
    char pad198[0x198 - 0x98 - 256];
};

struct nvma_dev {
    int x0;
    int x4;
    int x8;
    int xc;
    int x10;
    int x14;
    int x18;
    unsigned char nheads;
    unsigned char b1d;
    char pad1e[2];
    nvma_head *heads;
    char pad24[12];
    int x30;
    int x34;
    int x38;
    int x3c;
    int x40;
    int x44;
    int x48;
    char pad4c[4];
    unsigned char b50;
    char pad51[3];
    int x54;
    char pad58[0x414 - 0x58];
    unsigned char count;
    unsigned char busy;
    char pad416[2];
    nvma_rec recs[1];
    char pad5b0[0x8e4 - 0x418 - 0x198];
};

struct nvma_ops {
    int (*open)(nvma_dev *d);
    void (*close)(nvma_dev *d);
};
extern nvma_ops nvma_ops_obj __asm__("d_082c53f8");
extern int nvma_error __asm__("d_0838215c");

int nvma_dev_init(nvma_dev *d) __asm__("FUN_0814b420");

nvma_dev *nvma_open(void) __asm__("FUN_081519c0");
nvma_dev *nvma_open(void)
{
    nvma_dev *d = (nvma_dev *)calloc(1, sizeof(nvma_dev));
    if (!d) {
        nvma_error = 1;
        return 0;
    }
    d->x54 = 0x100;
    if (!nvma_ops_obj.open(d)) {
        free(d);
        return 0;
    }
    if (!(!nvma_dev_init(d))) {
    if (d->count) {
        nvma_head *h = (nvma_head *)calloc(d->count, sizeof(nvma_head));
        if (!h) {
            nvma_ops_obj.close(d);
            free(d);
            nvma_error = 1;
            return 0;
        }
        d->heads = h;
    }
    d->nheads = d->count;
    d->x0 = d->x30;
    d->x4 = d->x34;
    d->x8 = d->x40;
    d->xc = d->x3c;
    d->x10 = d->x38;
    d->x14 = d->x44;
    d->x18 = d->x48;
    d->b1d = d->b50;
    for (int i = 0; i < d->count; i++)
        d->heads[i] = d->recs[i].head;
    return d;

} 
        nvma_ops_obj.close(d);
        free(d);
        return 0;
    
}
