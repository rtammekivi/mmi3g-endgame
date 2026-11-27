/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x0804524c */
extern "C" void *memcpy(void *d, const void *s, unsigned int n);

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

struct nvma_rect {
    short x0;
    short y0;
    short x1;
    short y1;
};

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

void nvma_surf_flush(void *s, int mask) __asm__("FUN_0814dde0");
void nvma_surf_release(void *s, int f) __asm__("FUN_0814b140");
void nvma_dev_blit(nvma_dev *d, unsigned char a, unsigned char b, char *c, int d2, unsigned short e, unsigned short f, unsigned short g, unsigned short h, int i) __asm__("FUN_0814bba0");

int nvma_yuv_surf_fill(nvma_yuv_surf *s, const nvma_rect *rect, unsigned color) __asm__("FUN_081482e0");
int nvma_yuv_surf_fill(nvma_yuv_surf *s, const nvma_rect *rect, unsigned color)
{
    nvma_dev *dev = s->dev;
    void *fifo = dev->fifo;
    int lock = 0;
    nvma_rect r;
    if (rect) {
        memcpy(&r, rect, 8);
        if (r.x0 < 0)
            r.x0 = 0;
        if (r.x1 > s->width)
            r.x1 = s->width;
        if (r.y0 < 0)
            r.y0 = 0;
        if (r.y1 > s->height)
            r.y1 = s->height;
        if (r.x0 >= r.x1 || r.y0 >= r.y1)
            return 1;
    } else {
        r.x0 = 0;
        r.y0 = 0;
        r.x1 = s->width;
        r.y1 = s->height;
    }
    nvma_surf_flush(s, 3);
    if (dev->yuv_bound)
        lock = dev->unbind(fifo, &s->hw);
    if (s->fourcc == 0x3231564e) {
        nvma_dev_blit(dev, 1, s->mem.id, s->mem.addr, s->pitch, r.x0, r.y0, r.x1 - r.x0, r.y1 - r.y0, color >> 16);
        r.x1 >>= 1;
        r.x0 >>= 1;
        r.y0 >>= 1;
        r.y1 >>= 1;
        nvma_dev_blit(dev, 2, s->mem.id, s->uv, s->pitch, r.x0, r.y0, r.x1 - r.x0, r.y1 - r.y0, color);
    }
    if (dev->yuv_bound)
        dev->unbind_done(fifo, &s->hw, lock);
    nvma_surf_release(s, 2);
    return 1;
}
