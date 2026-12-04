/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing -fforce-addr */
/* asmtree-syms: calloc=0x08045510 free=0x08045e64 */
extern "C" void *calloc(unsigned int n, unsigned int size);
extern "C" void free(void *p);

struct nvma_mem {
    unsigned char id;
    char pad1[3];
    char *addr;
    int size;
};

struct nvma_dev {
    char pad0[88];
    void *fifo;
    char pad5c[0x304 - 92];
    void (*unbind_done)(void *fifo, void *slot, int r);
    int (*unbind)(void *fifo, void *slot);
    unsigned char bound;
    unsigned char yuv_bound;
};

struct nvma_ops {
    void *pad0[6];
    int (*alloc_linear)(nvma_dev *dev, int kind, int size, nvma_mem *mem);
    void *pad7;
    int (*release)(nvma_dev *dev, nvma_mem *mem);
};
extern nvma_ops nvma_ops_obj __asm__("d_082c53f8");
extern int nvma_error __asm__("d_0838215c");

struct nvma_hwobj {
    int id;
    int x4;
    int cls;
    int fmt;
};

struct nvma_yuv_surf {
    int type;
    nvma_dev *owner;
    char pad8[8];
    int fourcc2;
    int x20;
    unsigned short w;
    unsigned short h;
    nvma_dev *dev;
    int fourcc;
    unsigned short width;
    unsigned short height;
    char *uv;
    unsigned pitch;
    char pad48[40];
    nvma_hwobj hw;
    char pad104[8];
    nvma_mem mem;
};

int nvma_dev_id_alloc(nvma_dev *dev) __asm__("FUN_08152040");
void nvma_object_init(void *o) __asm__("FUN_08151fc0");
void nvma_dev_id_free(nvma_dev *dev, int id) __asm__("FUN_081520a0");
void nvma_object_term(void *o) __asm__("FUN_08151fe0");
void nvma_dev_unref(void *d) __asm__("FUN_0814bd40");

static inline int yuv_size(int fourcc, unsigned short *w, unsigned short *h, unsigned *pitch, unsigned *ysize, unsigned *size)
{
    if (fourcc != 0x3231564e) {
        nvma_error = 300;
        return 0;
    }
    *w = (*w + 15) & ~15;
    *h = (*h + 15) & ~15;
    *pitch = (*w + 127) & ~127;
    *ysize = *pitch * *h;
    *size = *ysize + (*ysize >> 1);
    return 1;
}

nvma_yuv_surf *nvma_yuv_surf_create(nvma_dev *dev, int fourcc, unsigned short w, unsigned short h) __asm__("FUN_08147c20");
nvma_yuv_surf *nvma_yuv_surf_create(nvma_dev *dev, int fourcc, unsigned short w, unsigned short h)
{
    unsigned pitch, ysize, size;
    if (!yuv_size(fourcc, &w, &h, &pitch, &ysize, &size))
        return 0;
    nvma_yuv_surf *s = (nvma_yuv_surf *)calloc(1, sizeof(nvma_yuv_surf));
    if (!s) {
        nvma_error = 1;
        return 0;
    }
    int id = nvma_dev_id_alloc(dev);
    if (id < 0) {
        nvma_error = 2;
        free(s);
        return 0;
    }
    s->hw.id = id;
    s->hw.cls = 4;
    s->hw.fmt = 5;
    if (!nvma_ops_obj.alloc_linear(dev, 0, size, &s->mem)) {
        nvma_error = 2;
        nvma_dev_id_free(dev, s->hw.id);
        free(s);
        return 0;
    }
    s->dev = dev;
    s->fourcc = fourcc;
    s->width = w;
    s->height = h;
    s->pitch = pitch;
    s->type = 2;
    s->uv = s->mem.addr + ysize;
    s->owner = dev;
    s->fourcc2 = fourcc;
    nvma_object_init(s);
    s->w = s->width;
    s->x20 = 3;
    s->h = s->height;
    return s;
}
