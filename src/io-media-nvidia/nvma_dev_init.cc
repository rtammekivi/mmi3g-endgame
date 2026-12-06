/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
#define NV_START(f, subch, method, n)                                                                                  \
    do {                                                                                                               \
        if ((f)->free <= (n))                                                                                          \
            nv_fifo_wait((f), (n));                                                                                    \
        (f)->buf[(f)->put++] = ((n) << 18) | ((subch) << 13) | (method);                                              \
        (f)->free -= (n) + 1;                                                                                          \
    } while (0)
#define NV_OUT(f, v) ((f)->buf[(f)->put++] = (v))

struct nv_fifo {
    void *dev;
    int chid;
    void *ch;
    char padc[20 - 12];
    int put;
    int free;
    unsigned int *buf;
};

struct nvma_dev {
    char pad0[44];
    int arch;
    char pad30[88 - 48];
    nv_fifo *fifo;
    int null_obj;
    int vram_ctx;
    int vram_x64;
    int agp_ctx;
    int agp_x6c;
    char pad70[0xbc - 0x70];
    int vram;
    char padc0[0x2c4 - 0xc0];
    int agp;
    char pad2c8[0x2cc - 0x2c8];
    int ctx_x2cc;
};

struct nv_fifo_ops {
    void *pad0;
    int (*alloc_vram)(nvma_dev *d, int size, int *h, int *ctx, int *x);
    int (*alloc_agp)(nvma_dev *d, int size, int *h, int *ctx, int *x);
    void *padc;
    int (*create_obj)(nvma_dev *d, int chid, int cls, int *handle);
    void *pad14[4];
    int (*create_dma)(nvma_dev *d, int type, int *h, int *ctx, int *x);
    void *pad28[4];
    int (*bind)(nvma_dev *d, int chid, int ctx);
};
extern nv_fifo_ops nv_fifo_ops_obj __asm__("d_082c5438");

void nv_fifo_wait(nv_fifo *f, int n) __asm__("FUN_081518e0");
nv_fifo *nv_fifo_open(nvma_dev *dev, int size) __asm__("FUN_0814b2c0");
int nv_gr_init(nvma_dev *d) __asm__("FUN_08153560");

int nvma_dev_init(nvma_dev *d) __asm__("FUN_0814b420");
int nvma_dev_init(nvma_dev *d)
{
    int h;
    int dma1;
    int dma2;
    nv_fifo *f = nv_fifo_open(d, 0x100000);
    if (!f)
        return 0;
    d->fifo = f;
    int v = nv_fifo_ops_obj.alloc_vram(d, 0x200000, &h, &d->vram_ctx, &d->vram_x64);
    if (__builtin_expect(!v, 0))
        return 0;
    d->vram = v;
    if (!nv_fifo_ops_obj.bind(d, f->chid, d->vram_ctx))
        return 0;
    v = nv_fifo_ops_obj.alloc_agp(d, 0x10000, &h, &d->agp_ctx, &d->agp_x6c);
    if (!v)
        return 0;
    d->agp = v;
    if (!nv_fifo_ops_obj.bind(d, f->chid, d->agp_ctx))
        return 0;
    if (!nv_fifo_ops_obj.create_dma(d, 2, &h, &dma1, 0))
        return 0;
    if (!nv_fifo_ops_obj.bind(d, f->chid, dma1))
        return 0;
    if (!nv_fifo_ops_obj.create_dma(d, 1, &h, &dma2, &d->ctx_x2cc))
        return 0;
    if (!nv_fifo_ops_obj.bind(d, f->chid, dma2))
        return 0;
    if (!nv_fifo_ops_obj.create_obj(d, f->chid, 0x62, &d->null_obj))
        return 0;
    NV_START(f, 0, 0, 1);
    NV_OUT(f, d->null_obj);
    NV_START(f, 0, 0x180, 3);
    NV_OUT(f, dma2);
    NV_OUT(f, 1);
    NV_OUT(f, 1);
    if (!nv_fifo_ops_obj.create_obj(d, f->chid, 0x39, &h))
        return 0;
    NV_START(f, 2, 0, 1);
    NV_OUT(f, h);
    NV_START(f, 2, 0x180, 3);
    NV_OUT(f, dma1);
    NV_OUT(f, 1);
    NV_OUT(f, 1);
    if (!nv_fifo_ops_obj.create_obj(d, f->chid, 0x4a, &h))
        return 0;
    NV_START(f, 5, 0, 1);
    NV_OUT(f, h);
    NV_START(f, 5, 0x198, 1);
    NV_OUT(f, d->null_obj);
    NV_START(f, 5, 0x2fc, 2);
    NV_OUT(f, 3);
    NV_OUT(f, 3);
    if (!nv_fifo_ops_obj.create_obj(d, f->chid, 0x9f, &h))
        return 0;
    NV_START(f, 6, 0, 1);
    NV_OUT(f, h);
    NV_START(f, 6, 0x19c, 1);
    NV_OUT(f, d->null_obj);
    NV_START(f, 6, 0x2fc, 1);
    NV_OUT(f, 3);
    if (d->arch == 23 || d->arch == 24 || d->arch == 31) {
        if (!nv_gr_init(d))
            return 0;
        else
            return 1;
    }
    return 0;
}
