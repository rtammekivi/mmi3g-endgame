/* SPDX-License-Identifier: GPL-2.0-or-later */

#ifndef HW_SH4_MMI3G_NV18_GR_H
#define HW_SH4_MMI3G_NV18_GR_H

#include "hw/sh4/mmi3g_nv18.h"

#define CLASS_M2MF 0x039
#define CLASS_SURF2D_NV04 0x042
#define CLASS_PATTERN 0x044
#define CLASS_GDI 0x04a
#define CLASS_SWZSURF 0x052
#define CLASS_BLIT_NV04 0x05f
#define CLASS_IFC_NV04 0x061
#define CLASS_SURF2D_NV10 0x062
#define CLASS_IIFC 0x064
#define CLASS_IFC_NV05 0x065
#define CLASS_BETA1 0x012
#define CLASS_BETA4 0x072
#define CLASS_SIFM_NV05 0x077
#define CLASS_TEXUPLOAD 0x07b
#define CLASS_SIFM_NV10 0x089
#define CLASS_IFC_NV10 0x08a
#define CLASS_BLIT_NV15 0x09f
#define CLASS_CELSIUS_NV10 0x056
#define CLASS_CELSIUS_NV15 0x096
#define CLASS_CELSIUS_NV17 0x099

enum {
    PF_NONE,
    PF_Y8,
    PF_I8,
    PF_Y16,
    PF_Y32,
    PF_X1R5G5B5,
    PF_A1R5G5B5,
    PF_A4R4G4B4,
    PF_R5G6B5,
    PF_X8R8G8B8,
    PF_A8R8G8B8,
    PF_YUY2,
    PF_UYVY,
    PF_G8B8,
    PF_B8G8,
};

typedef struct {
    uint8_t *base;
    uint64_t vram_off;
    uint32_t pitch, len;
    unsigned bpp, pf, log2w, log2h;
    bool swizzled;
    uint64_t lo, hi;
} Surface;

typedef struct NV18Celsius NV18Celsius;

typedef struct {
    uint32_t surf, format, point, size, clip_h, clip_v;
    unsigned x, y;
} GrTexUpload;

typedef struct {
    uint32_t surf, op, format, point, size_out, size_in;
    unsigned x, y;
} GrIfc;

typedef struct {
    uint32_t dma, surf, op, format, clip_point, clip_size, out_point;
    uint32_t out_size, dudx, dvdy, size, fmt, off;
} GrSifm;

typedef struct {
    uint32_t dma_in, dma_out, off_in, off_out, pitch_in, pitch_out;
    uint32_t len, count, format;
} GrM2mf;

typedef struct {
    uint32_t sem_dma, sem_off;
    uint32_t s2d_dma[2], s2d_format, s2d_pitch[2], s2d_off[2];
    uint32_t swz_dma, swz_format, swz_off;
    uint32_t beta1, beta4;
    uint32_t gdi_op, gdi_format, gdi_color, gdi_point, gdi_clip[2];
    uint32_t gdi_color_b;
    uint32_t blit_op, blit_in, blit_out;
    GrTexUpload tfc;
    GrIfc ifc;
    GrSifm sifm;
    GrM2mf m2mf;
    uint32_t warned;
    NV18Celsius *cel;
} GrCtx;

struct NV18Gr {
    MMI3GNV18 *nv;
    GrCtx ctx[NV18_NR_CHANNELS];
};

bool gr_surface(NV18Gr *g, uint32_t dma, uint32_t off, unsigned pf,
                uint32_t pitch, Surface *sf);
bool gr_swz_surface(NV18Gr *g, uint32_t dma, uint32_t off, unsigned pf,
                    unsigned log2w, unsigned log2h, Surface *sf);
uint8_t *gr_px(Surface *sf, int x, int y, bool write);
void gr_flush(NV18Gr *g, Surface *sf);
unsigned pf_bpp(unsigned pf);
uint32_t pf_load(unsigned pf, const uint8_t *p);
uint32_t pf_load_yuv422(unsigned pf, const uint8_t *pair, bool odd);
void pf_store(unsigned pf, uint8_t *p, uint32_t argb);
unsigned surf2d_pf(uint32_t format);
bool gr_warn_once(GrCtx *c, unsigned bit);

bool nv18_2d_method(NV18Gr *g, unsigned chid, GrCtx *c, uint32_t class,
                    uint32_t mthd, uint32_t val);
void nv18_celsius_method(NV18Gr *g, unsigned chid, GrCtx *c,
                         uint32_t mthd, uint32_t val);

#endif
