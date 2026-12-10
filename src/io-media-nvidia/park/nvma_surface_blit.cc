/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-builtin */
/* asmtree-syms: memcpy=0x0804524c */
extern "C" void *memcpy(void *d, const void *s, unsigned int n);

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
struct nvma_buffer;
struct nvma_dev {
    char pad0[88];
    void *hw;
    char pad5c[120 - 92];
    void (*blit)(nvma_surface *d, unsigned char id, unsigned char fmt, int pitch, int addr, unsigned short w, unsigned short h, nvma_rect *r, nvma_point *p, int *keys);
    char pad7c[0x304 - 124];
    void (*wait)(void *hw, void *h, int fence);
    int (*fence)(void *hw, void *h);
    unsigned char use_fence;
};

extern int nvma_error __asm__("d_0838215c");

struct nvma_surface {
    char pad0[32];
    nvma_dev *dev;
    unsigned short width;
    unsigned short height;
    char pad28[124 - 40];
    unsigned char sync;
    char pad7d[3];
    char h[4];
};

struct nvma_buffer {
    char pad0[28];
    nvma_dev *dev;
    unsigned char id;
    char pad21[3];
    unsigned short width;
    unsigned short height;
    int addr;
    char pad2c[4];
    unsigned char fmt;
    char pad31[3];
    int pitch;
};

int nvma_surface_check(nvma_surface *s) __asm__("FUN_0814a260");

int nvma_surface_blit(nvma_surface *dst, nvma_buffer *src, const nvma_rect *drect, const nvma_point *spts, const int *keys, unsigned int flags) __asm__("FUN_0814a2e0");
int nvma_surface_blit(nvma_surface *dst, nvma_buffer *src, const nvma_rect *drect, const nvma_point *spts, const int *keys, const unsigned int flags)
{
    __asm__ ("" : "+r" (drect));
    nvma_dev *dev = dst->dev;
    __asm__ ("" : "+r" (dev));
    void *hw = dev->hw;
    int fence = 0;
    nvma_rect r;
    nvma_point p[4];
    int k[4];
    if (drect) {
        memcpy(&r, drect, 8);
    } else {
        r.x0 = 0;
        r.y0 = 0;
        r.x1 = dst->width;
        r.y1 = dst->height;
    }
    if (spts) {
        p[0].x = spts[0].x;
        p[0].y = spts[0].y;
        *(volatile __typeof__(p[1].y) *)&p[1].y = spts[0].y;
        p[1].x = spts[1].x;
        { __typeof__(p[2].x) *pbv0_ = &(p[2].x); *pbv0_ = spts[1].x; }
        p[2].y = spts[1].y;
        p[3].x = spts[0].x;
        p[3].y = spts[1].y;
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
        } else {
            k[1] = keys[0];
            k[2] = keys[0];
        }
        k[3] = keys[3];
    } else {
        k[0] = -1;
        k[1] = -1;
        k[2] = -1;
        k[3] = -1;
    }
    int rot = flags & 3;
    if (rot) {
        while (rot--) {
            nvma_point t;
            memcpy(&t, &p[0], 4);
            memcpy(&p[0], &p[3], 4);
            memcpy(&p[3], &p[2], 4);
            memcpy(&p[2], &p[1], 4);
            memcpy(&p[1], &t, 4);
            int tk = k[0];
            k[0] = k[3];
            k[3] = k[2];
            k[2] = k[1];
            k[1] = tk;
        }
    }
    if (src->dev != dev) {
        nvma_error = 101;
        return 0;
    }
    if (!nvma_surface_check(dst))
        { return 0; }
    if (__builtin_expect(r.x1 > r.x0 && r.y1 > r.y0, 1)) {
        int sync = 0;
        if (__builtin_expect(dev->use_fence || dst->sync, 1)) {
            sync = 1;
            fence = dev->fence(hw, dst->h);
        }
        dev->blit(dst, src->id, src->fmt, src->pitch, src->addr, src->width, src->height, &r, p, k);
        if (sync)
            { dev->wait(hw, dst->h, fence); }
    }
    return 1;
}
