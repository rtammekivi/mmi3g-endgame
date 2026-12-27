/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x0804524c memset=0x08045954 */
extern "C" void *memset(void *d, int c, unsigned int n);

struct nvma_rect {
    short x0;
    short y0;
    short x1;
    short y1;
};

struct nvma_point {
    short x;
    short y;
};

struct nvma_surface;
struct nvma_dev {
    char pad0[88];
    void *hw;
    char pad5c[120 - 92];
    void (*blit)(nvma_surface *d, unsigned char id, unsigned char fmt, int addr, int pitch, unsigned short w,
                 unsigned short h, nvma_rect *r, nvma_point *p, int *keys);
    char pad7c[0x304 - 124];
    void (*wait)(void *hw, void *h, int fence);
    int (*fence)(void *hw, void *h);
    unsigned char use_fence;
};

extern int nvma_error __asm__("d_0838215c");

struct nvma_mem {
    unsigned char id;
    char pad1[3];
    int addr;
    int size;
};

struct nvma_surface {
    char pad0[16];
    unsigned short vis_w;
    unsigned short vis_h;
    char pad20[32 - 20];
    nvma_dev *dev;
    unsigned short width;
    unsigned short height;
    int pitch;
    char pad2c[124 - 44];
    unsigned char sync;
    char pad7d[3];
    char h[4];
    char pad84[152 - 132];
    nvma_mem mem;
};

struct nvma_buffer {
    char pad0[28];
    nvma_dev *dev;
    unsigned char id;
    char pad21[3];
    unsigned short width;
    unsigned short height;
    int pitch;
    char pad2c[4];
    nvma_mem mem;
};

int nvma_surface_check(nvma_surface *s) __asm__("FUN_0814a260");

static inline void nvma_rotate(nvma_point *p, int *k, int n)
{
    while (n--) {
        nvma_point t = p[0];
        p[0] = p[3];
        p[3] = p[2];
        p[2] = p[1];
        p[1] = t;
        int tk = k[0];
        k[0] = k[3];
        k[3] = k[2];
        k[2] = k[1];
        k[1] = tk;
    }
}

int nvma_surface_blit(nvma_surface *dst, nvma_buffer *src, const nvma_rect *drect, const nvma_rect *srect,
                      const int *keys, unsigned int flags) __asm__("FUN_0814a2e0");
int nvma_surface_blit(nvma_surface *dst, nvma_buffer *src, const nvma_rect *drect, const nvma_rect *srect,
                      const int *keys, unsigned int flags)
{
    nvma_dev *dev = dst->dev;
    void *hw = dev->hw;
    int fence = 0;
    nvma_rect r;
    nvma_point p[4];
    int k[4];
    if (drect) {
        r = *drect;
    } else {
        r.x0 = 0;
        r.y0 = 0;
        r.x1 = dst->width;
        r.y1 = dst->height;
    }
    if (srect) {
        p[0].x = srect->x0;
        p[0].y = srect->y0;
        p[1].x = srect->x1;
        p[1].y = srect->y0;
        p[2].x = srect->x1;
        p[2].y = srect->y1;
        p[3].x = srect->x0;
        p[3].y = srect->y1;
    } else {
        p[0].x = 0;
        p[0].y = 0;
        p[1].x = src->width;
        p[1].y = 0;
        p[2].x = src->width;
        p[2].y = src->height;
        p[3].x = 0;
        p[3].y = src->height;
    }
    if (keys) {
        k[0] = keys[0];
        if (flags & 4) {
            k[1] = keys[1];
            k[2] = keys[2];
            k[3] = keys[3];
        } else {
            k[1] = keys[0];
            k[2] = keys[0];
            k[3] = keys[0];
        }
    } else {
        memset(k, 0xff, sizeof(k));
    }
    if (flags & 3)
        nvma_rotate(p, k, flags & 3);
    if (src->dev != dev) {
        nvma_error = 101;
        return 0;
    }
    if (!nvma_surface_check(dst))
        return 0;
    if (r.x1 > r.x0 && r.y1 > r.y0) {
        int sync = 0;
        if (dev->use_fence || dst->sync)
            sync = 1;
        if (sync)
            fence = dev->fence(hw, dst->h);
        dev->blit(dst, src->id, src->mem.id, src->mem.addr, src->pitch, src->width, src->height, &r, p, k);
        if (sync)
            dev->wait(hw, dst->h, fence);
    }
    return 1;
}

int nvma_surface_copy(nvma_surface *dst, nvma_surface *src, const nvma_rect *drect, const nvma_rect *srect,
                      const int *keys, unsigned int flags) __asm__("FUN_0814a5e0");
int nvma_surface_copy(nvma_surface *dst, nvma_surface *src, const nvma_rect *drect, const nvma_rect *srect,
                      const int *keys, unsigned int flags)
{
    nvma_dev *dev = dst->dev;
    void *hw = dev->hw;
    int sfence = 0;
    int dfence = 0;
    nvma_point p[4];
    int k[4];
    nvma_rect r;
    if (drect) {
        r = *drect;
    } else {
        r.x0 = 0;
        r.y0 = 0;
        r.x1 = dst->width;
        r.y1 = dst->height;
    }
    if (srect) {
        p[0].x = srect->x0;
        p[0].y = srect->y0;
        p[1].x = srect->x1;
        p[1].y = srect->y0;
        p[2].x = srect->x1;
        p[2].y = srect->y1;
        p[3].x = srect->x0;
        p[3].y = srect->y1;
    } else {
        p[0].x = 0;
        p[0].y = 0;
        p[1].x = src->vis_w;
        p[1].y = 0;
        p[2].x = src->vis_w;
        p[2].y = src->vis_h;
        p[3].x = 0;
        p[3].y = src->vis_h;
    }
    if (keys) {
        k[0] = keys[0];
        if (flags & 4) {
            k[1] = keys[1];
            k[2] = keys[2];
            k[3] = keys[3];
        } else {
            k[1] = keys[0];
            k[2] = keys[0];
            k[3] = keys[0];
        }
    } else {
        memset(k, 0xff, sizeof(k));
    }
    if (flags & 3)
        nvma_rotate(p, k, flags & 3);
    if (src->dev != dev) {
        nvma_error = 101;
        return 0;
    }
    if (!nvma_surface_check(dst))
        return 0;
    if (r.x1 > r.x0 && r.y1 > r.y0) {
        int dsync = 0;
        if (dev->use_fence || dst->sync)
            dsync = 1;
        int ssync = 0;
        if ((dev->use_fence || src->sync) && dst != src)
            ssync = 1;
        if (dsync)
            dfence = dev->fence(hw, dst->h);
        if (ssync)
            sfence = dev->fence(hw, src->h);
        dev->blit(dst, 0, src->mem.id, src->mem.addr, src->pitch, src->width, src->height, &r, p, k);
        if (dsync)
            dev->wait(hw, dst->h, dfence);
        if (ssync)
            dev->wait(hw, src->h, sfence);
    }
    return 1;
}
