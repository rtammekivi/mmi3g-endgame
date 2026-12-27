/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: calloc=0x08045510 free=0x08045e64 */
extern "C" void *calloc(unsigned int n, unsigned int size);
extern "C" void free(void *p);

extern int nvma_error __asm__("d_0838215c");

struct nvma_mem {
    unsigned char id;
    char pad1[3];
    int addr;
    int size;
};

struct nvma_plane {
    nvma_mem mem;
    unsigned short pitch;
    unsigned short w;
    unsigned short h;
};

struct nvma_ctx {
    int d;
    int a;
    int b;
    int c;
};

struct nv_fifo {
    int x0;
    int chid;
};

struct nvma_caps {
    int bits;
    char pad4[20];
    nv_fifo *fifo;
};

struct nvma_dev {
    char pad0[64];
    nvma_caps caps;
};

struct nvma_ctx_ops {
    void *pad0[2];
    int (*alloc)(nvma_dev *dev, int size, int *a, int *b, int *c);
    void (*free)(nvma_dev *dev, int a, int b, int c, int d);
    void *pad10[10];
    int (*bind)(nvma_dev *dev, int chid, int b);
};

struct nvma_ops {
    void *pad0[6];
    int (*alloc)(nvma_dev *dev, int type, unsigned int size, nvma_mem *mem);
    void *pad1c;
    int (*release)(nvma_dev *dev, nvma_mem *mem);
    void *pad24[7];
    nvma_ctx_ops ctx;
};
extern nvma_ops nvma_ops_obj __asm__("d_082c53f8");

struct nvma_obj8 {
    int type;
    nvma_dev *owner;
    char pad8[8];
    unsigned char mode2;
    char pad11[3];
    int fmt2;
    unsigned short w2;
    unsigned short h2;
    nvma_dev *dev;
    unsigned char mode;
    char pad21[3];
    int fmt;
    unsigned short w;
    unsigned short h;
    short x0;
    short y0;
    short x1;
    short y1;
    nvma_plane luma;
    nvma_plane mb;
    nvma_ctx ctx;
    char pad6c[196 - 108];
    int threshold;
    char padc8[300 - 200];
};

void nvma_object_init(void *o) __asm__("FUN_08151fc0");
void nvma_dev_blit(nvma_dev *d, unsigned char a, unsigned char b, int c, int d2, unsigned short e, unsigned short f, unsigned short g, unsigned short h, int i)
    __asm__("FUN_0814bba0");

nvma_obj8 *nvma_obj8_create(nvma_dev *dev, unsigned char mode, int fmt, unsigned short w, unsigned short h)
    __asm__("FUN_0815d020");
nvma_obj8 *nvma_obj8_create(nvma_dev *dev, unsigned char mode, int fmt, unsigned short w, unsigned short h)
{
    if (fmt != 0x3231564e) {
        nvma_error = 300;
        return 0;
    }
    int ok;
    switch (mode) {
    case 0:
        ok = dev->caps.bits & 8;
        break;
    case 1:
        ok = dev->caps.bits & 16;
        break;
    default:
        nvma_error = 900;
        return 0;
    }
    if (!ok) {
        nvma_error = 900;
        return 0;
    }
    nvma_obj8 *s = (nvma_obj8 *)calloc(1, sizeof(nvma_obj8));
    if (!s) {
        nvma_error = 1;
        return 0;
    }
    s->dev = dev;
    s->mode = mode;
    s->fmt = fmt;
    s->w = w;
    s->h = h;
    s->threshold = 1000;
    unsigned int size, mb_size;
    int n;
    if (mode == 0) {
        int cw = (w - 16) & -64;
        int x = (w - cw) >> 1;
        int ch = ((h >> 1) - 8) & -16;
        short l = x;
        s->x0 = l >> 2;
        short r = x + cw;
        s->x1 = r >> 2;
        s->y0 = (((h >> 1) - ch) >> 1);
        s->y1 = (((h >> 1) - ch) >> 1) + ch;
        s->luma.w = cw >> 2;
        s->luma.h = ch >> 4;
        s->luma.pitch = (s->luma.w + 63) & -64;
        mb_size = s->mb.pitch * s->mb.w;
        size = s->luma.pitch * ((s->luma.h + 1) & -2);
        s->mb.w = s->luma.w >> 4;
        s->mb.pitch = (s->mb.w + 63) & -64;
        s->mb.h = (s->luma.h + 1) >> 1;
        n = s->mb.w * s->mb.h * 5;
    } else {
        int cw = (w - 16) & -32;
        int ch = ((h >> 1) - 8) & -8;
        int x = (w - cw) >> 1;
        short r = x + cw;
        short l = x;
        int y = ((h >> 1) - ch) >> 1;
        s->x0 = l >> 2;
        s->x1 = r >> 2;
        s->y0 = y;
        s->y1 = y + ch;
        s->luma.w = cw >> 2;
        s->luma.h = ch;
        s->luma.pitch = (s->luma.w + 63) & -64;
        s->mb.w = s->luma.w >> 3;
        size = s->luma.pitch * s->luma.h;
        s->mb.pitch = (s->mb.w + 63) & -64;
        s->mb.h = s->luma.h >> 2;
        mb_size = s->mb.pitch * s->mb.w;
        n = s->mb.w * s->mb.h * 4;
    }
    if (!nvma_ops_obj.alloc(dev, 4, size, &s->luma.mem)) {
        nvma_error = 2;
        free(s);
        return 0;
    }
    if (!nvma_ops_obj.alloc(dev, 4, mb_size, &s->mb.mem)) {
        nvma_error = 2;
        nvma_ops_obj.release(dev, &s->luma.mem);
        free(s);
        return 0;
    }
    s->ctx.d = nvma_ops_obj.ctx.alloc(dev, n, &s->ctx.a, &s->ctx.b, &s->ctx.c);
    if (!s->ctx.d) {
        nvma_error = 5;
        nvma_ops_obj.release(dev, &s->luma.mem);
        nvma_ops_obj.release(dev, &s->mb.mem);
        free(s);
        return 0;
    }
    if (!nvma_ops_obj.ctx.bind(dev, dev->caps.fifo->chid, s->ctx.b)) {
        nvma_ops_obj.ctx.free(dev, s->ctx.a, s->ctx.b, s->ctx.c, s->ctx.d);
        nvma_ops_obj.release(dev, &s->luma.mem);
        nvma_ops_obj.release(dev, &s->mb.mem);
        free(s);
        return 0;
    }
    nvma_dev_blit(dev, 1, s->luma.mem.id, s->luma.mem.addr, s->luma.pitch, 0, 0, s->luma.pitch,
                  size / s->luma.pitch, 0);
    s->type = 8;
    nvma_object_init(s);
    s->mode2 = mode;
    s->owner = dev;
    s->fmt2 = fmt;
    s->h2 = h;
    s->w2 = w;
    return s;
}
