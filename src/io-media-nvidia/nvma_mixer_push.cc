/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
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

struct nvma_mixer {
    char pad0[88];
    nvma_dev *dev;
    char pad5c[4];
    unsigned short w60;
    unsigned short h62;
    char pad64[0x4ac - 0x64];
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

int nvma_mixer_push(nvma_mixer *m, nvma_surf *s, unsigned int type)
{
    nvma_dev *dev = m->dev;
    void *hw = dev->dev;
    int fence = 0;
    if (m->queued && m->type == type) {
        m->queued = fence;
        return 0;
    }
    m->type = type;
    for (unsigned int i = m->depth - 1; i; i--)
        m->surf[i] = m->surf[i - 1];
    m->surf[0] = s;
    unsigned int n = ++m->queued;
    if (n < m->depth)
        return 0;
    if (n == m->depth)
        nvma_dev_blit(dev, 4, m->b4b8, m->x4bc, m->x4d8, 0, 0, m->w60 >> 2, m->h62, -1);
    if (dev->use_fence)
        fence = dev->fence(hw, m->surf[2]->h);
    dev->flip(m);
    if (dev->use_fence)
        dev->wait(hw, m->surf[2]->h, fence);
    nvma_surf_release(m->surf[0], 1);
    nvma_surf_release(m->surf[2], 1);
    return 1;
}
