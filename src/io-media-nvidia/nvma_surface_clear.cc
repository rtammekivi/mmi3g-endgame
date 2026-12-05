/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcpy=0x0804524c */
extern "C" void *memcpy(void *d, const void *s, unsigned int n);

struct nvma_rect {
    short x0;
    short y0;
    short x1;
    short y1;
};

struct nvma_surface;
struct nvma_dev {
    char pad0[88];
    void *hw;
    char pad5c[116 - 92];
    void (*clear)(nvma_surface *s, nvma_rect *r, int a, int b, int c, int d);
    char pad78[0x304 - 120];
    void (*wait)(void *hw, void *h, int fence);
    int (*fence)(void *hw, void *h);
    unsigned char use_fence;
};

struct nvma_surface {
    char pad0[32];
    nvma_dev *dev;
    unsigned short width;
    unsigned short height;
    char pad28[124 - 40];
    unsigned char sync;
    char pad7d[3];
    char h[4];
    char pad84[0x94 - 0x84];
    unsigned char no_sync;
};

int nvma_surface_check(nvma_surface *s) __asm__("FUN_0814a260");

int nvma_surface_clear(nvma_surface *s, const nvma_rect *rect, int a, int b, int c, int d) __asm__("FUN_0814a980");
int nvma_surface_clear(nvma_surface *s, const nvma_rect *rect, int a, int b, int c, int d)
{
    nvma_dev *dev = s->dev;
    void *hw = dev->hw;
    int fence = 0;
    nvma_rect r;
    if (rect) {
        memcpy(&r, rect, 8);
    } else {
        r.x0 = 0;
        r.y0 = 0;
        r.x1 = s->width;
        r.y1 = s->height;
    }
    if (!nvma_surface_check(s))
        return 0;
    if (r.x1 > r.x0 && r.y1 > r.y0) {
        int sync = 0;
        if (dev->use_fence)
            sync = 1;
        else if (s->sync)
            sync = 1;
        if (s->no_sync)
            sync = 0;
        if (sync)
            fence = dev->fence(hw, s->h);
        dev->clear(s, &r, a, b, c, d);
        if (sync)
            dev->wait(hw, s->h, fence);
    }
    return 1;
}
