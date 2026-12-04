/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-if-conversion */
struct nvma_mixer;
struct nvma_surf {
    char pad0[88];
    char h[4];
};

struct nvma_dev {
    char pad0[88];
    void *dev;
    char pad5c[152 - 92];
    void (*flip)(nvma_mixer *m);
    void (*present)(nvma_mixer *m, void *arg);
    char pada0[0x304 - 160];
    void (*wait)(void *dev, void *h, int fence);
    int (*fence)(void *dev, void *h);
    unsigned char use_fence;
};

struct nvma_src {
    char pad0[20];
    unsigned int type;
};

struct nvma_mixer {
    char pad0[88];
    nvma_dev *dev;
    char pad5c[4];
    unsigned short w60;
    unsigned short h62;
    char pad64[0x81 - 0x64];
    char luts_set;
    char pad82[0x4ac - 0x82];
    nvma_surf *surf[3];
    unsigned char b4b8;
    char pad4b9[3];
    int x4bc;
    char pad4c0[4];
    unsigned char depth;
    unsigned char type;
    char pad4c6[2];
    unsigned int queued;
    char pad4cc[0x4d8 - 0x4cc];
    int x4d8;
};

void nvma_surf_release(nvma_surf *s, int f) __asm__("FUN_0814b140");
void nvma_dev_blit(nvma_dev *d, unsigned char a, unsigned char b, int c, int d2, unsigned short e, unsigned short f, unsigned short g, unsigned short h, int i) __asm__("FUN_0814bba0");
int nvma_mixer_push(nvma_mixer *m, nvma_surf *s, unsigned int type) __asm__("FUN_08149ae0");

int nvma_mixer_submit(nvma_mixer *m, nvma_src *s, void *arg) __asm__("FUN_08149a20");
int nvma_mixer_submit(nvma_mixer *m, nvma_src *s, void *arg)
{
    nvma_dev *dev = m->dev;
    if (!m->luts_set || !s) {
        m->queued = 0;
        return 0;
    }
    if (s->type - 1 > 1) {
        m->queued = 0;
        return 0;
    }
    if (!nvma_mixer_push(m, (nvma_surf *)s, s->type))
        return 0;
    dev->present(m, arg);
    nvma_surf_release(m->surf[0], 1);
    if (m->surf[0] != m->surf[1])
        nvma_surf_release(m->surf[1], 1);
    return 1;
}

