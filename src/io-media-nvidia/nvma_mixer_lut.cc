/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcpy=0x0804524c free=0x08045e64 */
extern "C" void *memcpy(void *d, const void *s, unsigned int n);
extern "C" void free(void *p);

struct nvma_dev;
struct nvma_ops {
    void *pad0[8];
    int (*release)(nvma_dev *dev, void *h);
};
extern nvma_ops nvma_ops_obj __asm__("d_082c53f8");

struct nvma_dev {
    char pad0[88];
    nvma_dev *dev;
};

struct nvma_mixer {
    char pad0[88];
    nvma_dev *dev;
    char pad5c[0x80 - 0x5c];
    unsigned char lut_set;
    unsigned char luts_set;
    unsigned char lut[0x100];
    unsigned char lut_r[0x100];
    unsigned char lut_g[0x100];
    unsigned char lut_b[0x100];
    char pad482[0x4b8 - 0x482];
    char h4b8[0x4cc - 0x4b8];
    char h4cc[0x4e0 - 0x4cc];
    char h4e0[0x4ec - 0x4e0];
    char h4ec[0x4f8 - 0x4ec];
    char h4f8[0x508 - 0x4f8];
    char h508[4];
};

void nvma_dev_unref(nvma_dev *d) __asm__("FUN_0814bd40");
void nvma_object_term(nvma_mixer *m) __asm__("FUN_08151fe0");
void nvma_mixer_free(nvma_mixer *m) __asm__("FUN_08148f60");

int nvma_mixer_set_luts(nvma_mixer *m, const void *r, const void *g, const void *b) __asm__("FUN_08148e80");
int nvma_mixer_set_luts(nvma_mixer *m, const void *r, const void *g, const void *b)
{
    memcpy(m->lut_r, r, 0x100);
    memcpy(m->lut_g, g, 0x100);
    memcpy(m->lut_b, b, 0x100);
    m->luts_set = 1;
    return 1;
}

int nvma_mixer_set_lut(nvma_mixer *m, const void *lut) __asm__("FUN_08148ee0");
int nvma_mixer_set_lut(nvma_mixer *m, const void *lut)
{
    memcpy(m->lut, lut, 0x100);
    m->lut_set = 1;
    return 1;
}

int nvma_mixer_destroy(nvma_mixer *m) __asm__("FUN_08148f20");
int nvma_mixer_destroy(nvma_mixer *m)
{
    nvma_dev_unref(m->dev->dev);
    nvma_object_term(m);
    nvma_mixer_free(m);
    return 1;
}

void nvma_mixer_free(nvma_mixer *m)
{
    nvma_dev *dev = m->dev;
    if (m->h4ec[0])
        nvma_ops_obj.release(dev, m->h4ec);
    if (m->h4f8[0])
        nvma_ops_obj.release(dev, m->h4f8);
    if (m->h508[0])
        nvma_ops_obj.release(dev, m->h508);
    if (m->h4b8[0])
        nvma_ops_obj.release(dev, m->h4b8);
    if (m->h4e0[0])
        nvma_ops_obj.release(dev, m->h4e0);
    if (m->h4cc[0])
        nvma_ops_obj.release(dev, m->h4cc);
    free(m);
}
