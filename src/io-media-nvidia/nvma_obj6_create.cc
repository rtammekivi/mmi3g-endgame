/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing -fno-regmove */
/* asmtree-syms: calloc=0x08045510 free=0x08045e64 */
extern "C" void *calloc(unsigned int n, unsigned int size);
extern "C" void free(void *p);

extern int nvma_error __asm__("d_0838215c");

struct nvma_mem {
    unsigned char id;
    char pad1[3];
    char *addr;
    int size;
};

struct nvma_dev;

struct nvma_ops {
    void *pad0[6];
    int (*alloc)(nvma_dev *dev, int type, unsigned int size, nvma_mem *mem);
};
extern nvma_ops nvma_ops_obj __asm__("d_082c53f8");

struct nvma_obj6 {
    int type;
    nvma_dev *owner;
    char pad8[8];
    int fmt2;
    unsigned char id2;
    char pad15;
    unsigned short w2;
    unsigned short h2;
    char pad1a[2];
    nvma_dev *dev;
    int fmt;
    unsigned short w;
    unsigned short h;
    unsigned int pitch;
    unsigned char bpp;
    char pad2d[3];
    nvma_mem mem;
};

void nvma_object_init(void *o) __asm__("FUN_08151fc0");

nvma_obj6 *nvma_obj6_create(nvma_dev *dev, int fmt, unsigned char heap, unsigned short w, unsigned short h)
    __asm__("FUN_08156c60");
nvma_obj6 *nvma_obj6_create(nvma_dev *dev, int fmt, unsigned char heap, unsigned short w, unsigned short h)
{
    int bpp;
    bpp = 4;
    if (fmt != 0) {
        bpp = 1;
        if (fmt != 1) {
            nvma_error = 500;
            return 0;
        }
    }
    if (heap > 2) {
        nvma_error = 503;
        return 0;
    }
    nvma_obj6 *s = (nvma_obj6 *)calloc(1, sizeof(nvma_obj6));
    if (!s) {
        nvma_error = 1;
        return 0;
    }
    s->dev = dev;
    s->bpp = bpp;
    s->w = w;
    s->h = h;
    s->fmt = fmt;
    s->pitch = (w * bpp + 63) & -64;
    unsigned int sz = s->pitch * h;
    s->mem.id = heap;
    if (!nvma_ops_obj.alloc(dev, 3, sz, &s->mem)) {
        nvma_error = 2;
        free(s);
        return 0;
    }
    s->owner = dev;
    s->type = 6;
    nvma_object_init(s);
    s->fmt2 = s->fmt;
    s->w2 = s->w;
    s->h2 = s->h;
    s->id2 = s->mem.id;
    return s;
}
