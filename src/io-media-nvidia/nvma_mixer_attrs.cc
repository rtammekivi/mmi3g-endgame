/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: pow=0x08045750 */
extern "C" double pow(double x, double y);

struct nvma_mem {
    unsigned char id;
    char pad1[3];
    unsigned int addr;
    int size;
};

struct nvma_dev {
    char pad0[1044];
    unsigned char max_adjust;
};

extern int nvma_error __asm__("d_0838215c");

struct nvma_mixer {
    char pad0[28];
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
    unsigned char b80;
    unsigned char b81;
    unsigned char b82;
    float f84;
    nvma_dev *dev;
    int fmt;
    unsigned short w;
    unsigned short h;
    unsigned int flags;
    unsigned char b104;
    float f108;
    unsigned char b112;
    float f116;
    float f120;
    float f124;
    unsigned char lut_set;
    unsigned char luts_set;
    unsigned char lut[256];
    unsigned char lut_r[256];
    unsigned char lut_g[256];
    unsigned char lut_b[256];
    unsigned char b1154;
    float f1156;
    float f1160;
    float f1164;
    float f1168;
    unsigned char b1172;
    unsigned char b1173;
    float f1176;
    int x1180;
    char pad4a0[1260 - 1184];
    nvma_mem m1260;
};

void nvma_dev_copy(nvma_dev *dev, unsigned char id, unsigned int dst, int dpitch, unsigned short w, unsigned short h,
                   const void *src, int spitch, unsigned char flag) __asm__("FUN_0814aac0");
void nvma_mixer_csc(nvma_mixer *m) __asm__("FUN_081520c0");

static inline void nvma_gamma_lut(unsigned char *lut, float gamma)
{
    gamma = 1.0 / gamma;
    for (int i = 0; i < 256; i++)
        lut[i] = (int)(pow(i * (1.0 / 255.0), gamma) * 255.0 + 0.5);
}

int nvma_mixer_info(nvma_mixer *m, int *info) __asm__("FUN_081490a0");
int nvma_mixer_info(nvma_mixer *m, int *info)
{
    nvma_dev *dev = m->dev;
    int dirty = 0;
    int csc = 0;
    int gamma = 0;
    int rgb = 0;
    unsigned char lut[256];

    if (m->flags & 2) {
        if (m->b52 != m->b1154)
            dirty |= 1;
        if (m->b52) {
            if (m->f56 > 1.0)
                m->f56 = 1.0f;
            else if (m->f56 < -1.0)
                m->f56 = -1.0f;
            if (m->f56 != m->f1156)
                dirty |= 1;
            if (m->f60 > 10.0)
                m->f60 = 10.0f;
            else if (m->f60 < 0.0)
                m->f60 = 0.0f;
            if (m->f60 != m->f1160)
                dirty |= 1;
            if (m->f64 > 10.0)
                m->f64 = 10.0f;
            else if (m->f64 < 0.0)
                m->f64 = 0.0f;
            if (m->f64 != m->f1164)
                dirty |= 1;
            if (m->f68 > 3.1416)
                m->f68 = 3.1416f;
            else if (m->f68 < -3.1416)
                m->f68 = -3.1416f;
            if (m->f68 != m->f1168)
                dirty |= 1;
        }
    }
    if (m->flags & 4) {
        if (m->b28 != m->b104) {
            if (m->b28 > 2) {
                nvma_error = 601;
                return 0;
            }
            dirty |= 1;
            if (m->b28)
                gamma = 1;
        }
        switch (m->b28) {
        case 1:
            if (m->f32 > 10.0)
                m->f32 = 10.0f;
            else if (m->f32 < 0.1)
                m->f32 = 0.1f;
            if (m->f32 != m->f108)
                gamma = 1;
            break;
        case 2:
            if (m->lut_set) {
                gamma = 1;
                m->lut_set = 0;
            }
            break;
        }
    }
    if (m->b72 != m->b1172) {
        if (m->b72 > 1) {
            nvma_error = 600;
            return 0;
        }
        dirty |= 2;
    }
    if (m->flags & 32) {
        if (m->b73 != m->b1173) {
            dirty |= 2;
            if (m->b73)
                csc = 1;
        }
        if (m->b73) {
            if (m->b80 != m->x1180) {
                if (m->b80 >= dev->max_adjust) {
                    nvma_error = 400;
                    return 0;
                }
                csc = 1;
                dirty |= 2;
            }
            if (m->f76 > 10000.0)
                m->f76 = 10000.0f;
            else if (m->f76 < 4000.0)
                m->f76 = 4000.0f;
            if (m->f76 != m->f1176) {
                dirty |= 2;
                csc = 1;
            }
        }
    }
    if (m->flags & 8) {
        if (m->b36 != m->b112) {
            if (m->b36 > 2) {
                nvma_error = 602;
                return 0;
            }
            dirty |= 2;
            if (m->b36)
                rgb = 1;
        }
        switch (m->b36) {
        case 1:
            if (m->f40 > 10.0)
                m->f40 = 10.0f;
            else if (m->f40 < 0.1)
                m->f40 = 0.1f;
            if (m->f40 != m->f116)
                rgb = 1;
            if (m->f44 > 10.0)
                m->f44 = 10.0f;
            else if (m->f44 < 0.1)
                m->f44 = 0.1f;
            if (m->f44 != m->f120)
                rgb = 1;
            if (m->f48 > 10.0)
                m->f48 = 10.0f;
            else if (m->f48 < 0.1)
                m->f48 = 0.1f;
            if (m->f48 != m->f124)
                rgb = 1;
            break;
        case 2:
            if (m->luts_set) {
                rgb = 1;
                m->luts_set = 0;
            }
            break;
        }
    }
    if (dirty & 1) {
        if (m->flags & 2) {
            m->b1154 = m->b52;
            m->f1156 = m->f56;
            m->f1160 = m->f60;
            m->f1164 = m->f64;
            m->f1168 = m->f68;
        }
        if (m->flags & 4)
            m->b104 = m->b28;
    }
    if (dirty & 2) {
        m->b1172 = m->b72;
        if (m->flags & 32) {
            m->b1173 = m->b73;
            m->f1176 = m->f76;
            m->x1180 = m->b80;
        }
        if (m->flags & 4)
            m->b112 = m->b36;
    }
    if (csc)
        nvma_mixer_csc(m);
    if (gamma) {
        if (m->b104 == 1) {
            m->f108 = m->f32;
            nvma_gamma_lut(lut, m->f108);
            nvma_dev_copy(dev, m->m1260.id, m->m1260.addr + 3, 1024, 256, 1, lut, 256, 4);
        } else
            nvma_dev_copy(dev, m->m1260.id, m->m1260.addr + 3, 1024, 256, 1, m->lut, 256, 4);
    }
    if (rgb) {
        if (m->b112 == 1) {
            m->f116 = m->f40;
            m->f120 = m->f44;
            m->f124 = m->f48;
            nvma_gamma_lut(lut, m->f116);
            nvma_dev_copy(dev, m->m1260.id, m->m1260.addr + 2, 1024, 256, 1, lut, 256, 4);
            nvma_gamma_lut(lut, m->f120);
            nvma_dev_copy(dev, m->m1260.id, m->m1260.addr + 1, 1024, 256, 1, lut, 256, 4);
            nvma_gamma_lut(lut, m->f124);
            nvma_dev_copy(dev, m->m1260.id, m->m1260.addr, 1024, 256, 1, lut, 256, 4);
        } else {
            nvma_dev_copy(dev, m->m1260.id, m->m1260.addr + 2, 1024, 256, 1, m->lut_r, 256, 4);
            nvma_dev_copy(dev, m->m1260.id, m->m1260.addr + 1, 1024, 256, 1, m->lut_g, 256, 4);
            nvma_dev_copy(dev, m->m1260.id, m->m1260.addr, 1024, 256, 1, m->lut_b, 256, 4);
        }
    }
    *info = dirty;
    return 1;
}
