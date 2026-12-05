/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcpy=0x0804524c calloc=0x08045510 free=0x08045e64 */
extern "C" void *calloc(unsigned int n, unsigned int size);
extern "C" void free(void *p);

struct nvma_mem {
    unsigned char id;
    char pad1[3];
    char *addr;
    int size;
};

struct nvma_subpic;
struct nvma_dev {
    char pad0[88];
    void *dev;
    char pad5c[140 - 92];
    int (*upload8)(nvma_subpic *s, unsigned int fourcc, unsigned short x, unsigned short y, unsigned short w, unsigned short h, const char *src, int pitch);
    int (*upload32)(nvma_subpic *s, unsigned int fourcc, unsigned short x, unsigned short y, unsigned short w, unsigned short h, const char *src, int pitch);
};

struct nvma_ops {
    void *pad0[6];
    int (*alloc)(nvma_dev *dev, int kind, int size, nvma_mem *mem);
    void *pad28;
    int (*release)(nvma_dev *dev, nvma_mem *mem);
};
extern nvma_ops nvma_ops_obj __asm__("d_082c53f8");
extern int nvma_error __asm__("d_0838215c");

struct nvma_subpic {
    int type;
    nvma_dev *owner;
    char pad8[8];
    unsigned short w;
    unsigned short h;
    nvma_dev *dev;
    unsigned short width;
    unsigned short height;
    int pitch;
    char *palette;
    nvma_mem mem;
};

void nvma_object_init(void *o) __asm__("FUN_08151fc0");

nvma_subpic *nvma_subpic_create(nvma_dev *dev, unsigned short w, unsigned short h) __asm__("FUN_08149c60");
nvma_subpic *nvma_subpic_create(nvma_dev *dev, unsigned short w, unsigned short h)
{
    int pitch = (w * 4 + 63) & ~63;
    int size = (pitch * h + 127) & ~127;
    int total = size + 0x400;
    nvma_subpic *s = (nvma_subpic *)calloc(1, sizeof(nvma_subpic));
    if (!s) {
        nvma_error = 1;
        return 0;
    }
    if (!nvma_ops_obj.alloc(dev, 1, total, &s->mem)) {
        nvma_error = 2;
        free(s);
        return 0;
    }
    s->pitch = pitch;
    s->palette = s->mem.addr + size;
    s->dev = dev;
    s->width = w;
    s->height = h;
    s->type = 3;
    s->owner = dev;
    nvma_object_init(s);
    s->w = w;
    s->h = h;
    return s;
}
