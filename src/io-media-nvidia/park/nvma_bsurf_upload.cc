/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
static inline bool NV_FAILED(int r) { return r < 0; }
/* asmtree-syms: memcpy=0x0804524c */
extern "C" void *memcpy(void *d, const void *s, unsigned int n);

struct nvma_rect {
    short x0;
    short y0;
    short x1;
    short y1;
};

struct nvma_dev {
    char pad0[76];
    unsigned int caps;
};

struct nvma_bsurf {
    char pad0[28];
    nvma_dev *dev;
    char pad20[4];
    unsigned short width;
    unsigned short height;
    int pitch;
    unsigned char bpp;
    char pad2d[3];
    unsigned char id;
    char pad31[3];
    int base;
};

void nvma_dev_copy(nvma_dev *d, unsigned char id, char *dst, int dpitch, unsigned short w, unsigned short h, const char *src, int spitch, int flag) __asm__("FUN_0814aac0");
void nv_gr_blit(nvma_dev *g, unsigned char fmt, unsigned char c, unsigned char d, int x, int y, int w, int h, unsigned short sx, unsigned short sy, unsigned short dx, unsigned short dy, unsigned short cw, unsigned short ch) __asm__("FUN_0814bc60");

int nvma_bsurf_upload(nvma_bsurf *s, const nvma_rect *r, const char *src, int spitch) __asm__("FUN_08156da0");
int nvma_bsurf_upload(nvma_bsurf *s, const nvma_rect *r, const char *src, int spitch)
{
    nvma_dev *d = s->dev;
    nvma_rect rc;
    if (r) {
        memcpy(&rc, r, sizeof rc);
        if (NV_FAILED(rc.x0))
            rc.x0 = 0;
        if (rc.x1 > s->width)
            rc.x1 = s->width;
        if (NV_FAILED(rc.y0))
            rc.y0 = 0;
        if (rc.y1 > s->height)
            rc.y1 = s->height;
    } else {
        rc.x0 = 0;
        rc.y0 = 0;
        rc.x1 = s->width;
        rc.y1 = s->height;
        r = &rc;
    }
    if (__builtin_expect(rc.x0 >= rc.x1 || rc.y0 >= rc.y1, 0))
        return 1;
    src += (rc.y0 - r->y0) * spitch + (rc.x0 - r->x0) * s->bpp;
    int edge = 0;
    if (__builtin_expect((d->caps & 1) && (s->width & 1) && rc.x1 == s->width, 1))
        edge = 1;
    nvma_dev_copy(d, s->id, (char *)s->base + rc.y0 * s->pitch + rc.x0 * s->bpp, s->pitch, (rc.x1 - rc.x0) * s->bpp, rc.y1 - rc.y0, src, spitch, 1);
    if (edge) {
        if (s->id == 1)
            nv_gr_blit(d, s->bpp, 1, 1, s->base, s->base, s->pitch, s->pitch, s->width - 1, rc.y0, s->width, rc.y0, 1, rc.y1 - rc.y0);
        else
            nvma_dev_copy(d, 2, (char *)s->base + rc.y0 * s->pitch + (s->width - 1) * s->bpp, s->pitch, s->bpp, rc.y1 - rc.y0, src + (rc.x1 - rc.x0 - 1) * s->bpp, spitch, 1);
    }
    return 1;
}
