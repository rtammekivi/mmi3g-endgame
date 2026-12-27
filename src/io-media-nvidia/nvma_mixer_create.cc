/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x0804524c calloc=0x08045510 free=0x08045e64 pow=0x08045750 */
extern "C" void *memcpy(void *d, const void *s, unsigned int n);
extern "C" void *calloc(unsigned int n, unsigned int size);
extern "C" void free(void *p);
extern "C" double pow(double x, double y);

struct nvma_mixer;

struct nvma_mem {
    unsigned char id;
    char pad1[3];
    char *addr;
    int size;
};

struct nvma_dev {
    char pad0[60];
    unsigned int caps;
    char pad40[132 - 64];
    int (*mixer_init)(nvma_mixer *m);
};

struct nvma_ops {
    void *pad0[6];
    int (*alloc)(nvma_dev *dev, int type, unsigned int size, nvma_mem *mem);
};
extern nvma_ops nvma_ops_obj __asm__("d_082c53f8");
extern int nvma_error __asm__("d_0838215c");

struct nvma_mixer {
    int type;
    nvma_dev *owner;
    char pad8[8];
    int fmt2;
    unsigned short w2;
    unsigned short h2;
    unsigned int flags2;
    unsigned char b28;
    float f32;
    unsigned char b36;
    float f40;
    float f44;
    float f48;
    unsigned char b52;
    float f56;
    float f60;
    float f64;
    float f68;
    unsigned char b72;
    unsigned char b73;
    float f76;
    char pad50;
    unsigned char b81;
    unsigned char b82;
    float f84;
    nvma_dev *dev;
    int fmt;
    unsigned short w;
    unsigned short h;
    unsigned int flags;
    unsigned char b104;
    char pad69[112 - 105];
    unsigned char b112;
    char pad71[128 - 113];
    unsigned char lut_set;
    unsigned char luts_set;
    unsigned char lut[256];
    unsigned char lut_r[256];
    unsigned char lut_g[256];
    unsigned char lut_b[256];
    unsigned char b1154;
    char pad483[1172 - 1155];
    signed char b1172;
    unsigned char b1173;
    char pad496[1180 - 1174];
    int x1180;
    char pad4a0[1208 - 1184];
    nvma_mem m1208;
    char pad4c4[1228 - 1220];
    nvma_mem m1228;
    int pitch;
    char pad4dc[1260 - 1244];
    nvma_mem m1260;
    nvma_mem m1272;
    char *a1284;
    nvma_mem m1288;
    char *a1300;
    char pad518[4];
};

int nvma_yuv_surf_size(int fmt, unsigned short *w, unsigned short *h, int *a, int *b, int *c) __asm__("FUN_08148520");
void nvma_mixer_free(nvma_mixer *m) __asm__("FUN_08148f60");
void nvma_object_init(void *o) __asm__("FUN_08151fc0");

static inline void nvma_gamma_lut(unsigned char *lut, float gamma)
{
    for (int i = 0; i < 256; i++)
        lut[i] = (int)(pow(i * (1.0 / 255.0), gamma) * 255.0 + 0.5);
}
nvma_mixer *nvma_mixer_create(nvma_dev *dev, int fmt, unsigned short w, unsigned short h, unsigned int flags) __asm__("FUN_08148640");
nvma_mixer *nvma_mixer_create(nvma_dev *dev, int fmt, unsigned short w, unsigned short h, unsigned int flags)
{
    int ysize, usize, pitch;
    if (!nvma_yuv_surf_size(fmt, &w, &h, &pitch, &ysize, &usize))
        return 0;
    nvma_mixer *m = (nvma_mixer *)calloc(1, sizeof(nvma_mixer));
    if (!m) {
        nvma_error = 1;
        return 0;
    }
    m->flags = flags & dev->caps;
    m->dev = dev;
    if (m->flags & 12) {
        if (!nvma_ops_obj.alloc(dev, 3, 1024, &m->m1260)) {
            nvma_error = 2;
            free(m);
            return 0;
        }
    }
    m->pitch = pitch;
    if (m->flags & 22) {
        if (!nvma_ops_obj.alloc(dev, 4, usize, &m->m1272)) {
            nvma_error = 2;
            nvma_mixer_free(m);
            return 0;
        }
        m->a1284 = m->m1272.addr + ysize;
    }
    if (m->flags & 1) {
        if (!nvma_ops_obj.alloc(dev, 4, ysize * 3, &m->m1288)) {
            nvma_error = 2;
            nvma_mixer_free(m);
            return 0;
        }
        m->a1300 = m->m1288.addr + ysize;
    }
    if (m->flags & 16) {
        if (!nvma_ops_obj.alloc(dev, 4, ysize, &m->m1208)) {
            nvma_error = 2;
            nvma_mixer_free(m);
            return 0;
        }
    }
    if (m->flags & 64) {
        if (!nvma_ops_obj.alloc(dev, 4, ysize, &m->m1228)) {
            nvma_error = 2;
            nvma_mixer_free(m);
            return 0;
        }
    }
    m->fmt = fmt;
    m->w = w;
    m->h = h;
    m->b104 = 0;
    m->b1154 = 0;
    m->b112 = 0;
    m->b1173 = 0;
    m->x1180 = 0;
    m->b1172 = -1;
    nvma_gamma_lut(m->lut, 1.0f);
    memcpy(m->lut_r, m->lut, 256);
    memcpy(m->lut_g, m->lut, 256);
    memcpy(m->lut_b, m->lut, 256);
    if (!dev->mixer_init(m)) {
        nvma_mixer_free(m);
        return 0;
    }
    m->owner = dev;
    m->type = 5;
    nvma_object_init(m);
    m->fmt2 = m->fmt;
    m->w2 = m->w;
    m->h2 = m->h;
    m->b28 = 0;
    m->f32 = 1.0;
    m->b36 = 0;
    m->f40 = 1.0;
    m->f44 = 1.0;
    m->f48 = 1.0;
    m->b52 = 0;
    m->f56 = 0.0;
    m->f60 = 1.0;
    m->f64 = 1.0;
    m->f68 = 0.0;
    m->b72 = 0;
    m->b73 = 0;
    m->f76 = 6500.0;
    m->b81 = 0;
    m->b82 = 0;
    m->f84 = 0.0;
    m->flags2 = m->flags;
    return m;
}
