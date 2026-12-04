/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x0804524c */
extern "C" void *memcpy(void *d, const void *s, unsigned int n);

extern int nvma_error __asm__("d_0838215c");

struct nvma_rect {
    short x0;
    short y0;
    short x1;
    short y1;
};

struct nvma_mixer;
struct nvma_dev;

struct nvma_surf {
    char pad0[28];
    nvma_dev *dev;
    char pad20[4];
    union {
        struct {
            unsigned short w;
            unsigned short h;
        };
        int size;
    };
    char pad28[88 - 40];
    char h88[124 - 88];
    unsigned char use_fence;
    char pad7d[3];
    char h128[4];
};

struct nvma_sub {
    char pad0[20];
    nvma_dev *dev;
    unsigned short w;
    unsigned short h;
};

struct nvma_dev {
    char pad0[88];
    void *hw;
    char pad5c[124 - 92];
    void (*draw)(nvma_mixer *m, nvma_surf *src, nvma_rect *sr, nvma_surf *dst, nvma_rect *dr, int f);
    void (*clear)(nvma_mixer *m, nvma_surf *dst, nvma_rect *dr, int f);
    void *pad84;
    int (*blend)(nvma_mixer *m, nvma_surf *dst, nvma_rect *dr, nvma_sub *sub, nvma_rect *er, int nodst);
    void *pad8c[5];
    void (*adjust)(nvma_mixer *m, nvma_surf *dst, nvma_rect *dr);
    char pada4[0x304 - 164];
    void (*wait)(void *hw, void *h, int fence);
    int (*fence)(void *hw, void *h);
    unsigned char use_fence;
    unsigned char use_fence2;
};

struct nvma_mixer {
    char pad0[82];
    unsigned char adj;
    char pad53;
    float level;
    nvma_dev *dev;
    char pad5c[4];
    union {
        struct {
            unsigned short w;
            unsigned short h;
        };
        int size;
    };
    unsigned int flags;
    unsigned char b104;
    char pad69[0x482 - 105];
    unsigned char b482;
};

int nvma_mixer_info(nvma_mixer *m, int *info) __asm__("FUN_081490a0");
int nvma_color_fmt_check(nvma_surf *s) __asm__("FUN_0814a260");
void nvma_surf_flush(nvma_surf *s, int mask) __asm__("FUN_0814dde0");
void nvma_surf_release(nvma_surf *s, int f) __asm__("FUN_0814b140");
int nvma_mixer_submit(nvma_mixer *m, nvma_surf *s, nvma_rect *r) __asm__("FUN_08149a20");

int nvma_mixer_render(nvma_mixer *m, nvma_surf *src, const nvma_rect *srect, nvma_surf *dst, const nvma_rect *drect, nvma_sub *sub, const nvma_rect *subrect) __asm__("FUN_08148a40");
int nvma_mixer_render(nvma_mixer *m, nvma_surf *src, const nvma_rect *srect, nvma_surf *dst, const nvma_rect *drect, nvma_sub *sub, const nvma_rect *subrect)
{
    nvma_dev *dev = m->dev;
    void *hw = dev->hw;
    nvma_surf *d = 0;
    nvma_sub *s = 0;
    int ret = 1;
    int fb = 0;
    int fd = 0;
    void *dh = 0;
    int nodst = 0;
    nvma_rect sr, dr, er;
    int info;

    if (!(m->flags & 1))
        sub = 0;
    if (srect)
        memcpy(&sr, srect, 8);
    else {
        sr.x0 = 0;
        sr.y0 = 0;
        sr.x1 = src->w;
        sr.y1 = src->h;
    }
    if (drect)
        memcpy(&dr, drect, 8);
    else {
        dr.x0 = 0;
        dr.y0 = 0;
        dr.x1 = m->w;
        dr.y1 = m->h;
    }
    if (dst) {
        d = dst;
        if (dst->dev != dev) {
            nvma_error = 101;
            return 0;
        }
        if (dst->size != m->size) {
            nvma_error = 402;
            return 0;
        }
    } else {
        if (!sub) {
            nvma_error = 603;
            return 0;
        }
        nodst = 1;
    }
    if (sub) {
        s = sub;
        if (sub->dev != dev) {
            nvma_error = 101;
            return 0;
        }
        if (subrect)
            memcpy(&er, subrect, 8);
        else {
            er.x0 = 0;
            er.y0 = 0;
            er.x1 = sub->w;
            er.y1 = sub->h;
        }
    }
    if (!nvma_color_fmt_check(src))
        return 0;
    if (!(sr.x1 > sr.x0 && sr.y1 > sr.y0))
        return 1;
    if (nvma_mixer_info(m, &info)) {
        if (d) {
            nvma_surf_flush(d, 2);
            if (dev->use_fence2) {
                dh = d->h88;
                fd = dev->fence(hw, dh);
            }
        }
        if (m->flags & 16) {
            if (nvma_mixer_submit(m, d, &dr))
                d = 0;
        }
        if ((m->flags & 64) && m->adj) {
            if (m->level < -1.0)
                m->level = -1.0f;
            else if (m->level > 1.0)
                m->level = 1.0f;
            dev->adjust(m, d, &dr);
            d = 0;
        }
        if (s) {
            dev->blend(m, d, &dr, s, &er, nodst);
            if (d) {
                nvma_surf_release(d, 1);
                d = 0;
            }
        }
        if (m->b104 || m->b482) {
            dev->clear(m, d, &dr, info & 1);
            if (d) {
                nvma_surf_release(d, 1);
                d = 0;
            }
        }
        {
            int bound = 0;
            if (dev->use_fence || src->use_fence) {
                bound = 1;
                fb = dev->fence(hw, src->h128);
            }
            dev->draw(m, src, &sr, d, &dr, info & 2);
            if (bound)
                dev->wait(hw, src->h128, fb);
        }
        if (dh)
            dev->wait(hw, dh, fd);
        if (d)
            nvma_surf_release(d, 1);
    } else
        ret = 0;
    return ret;
}
