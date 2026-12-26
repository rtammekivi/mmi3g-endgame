#ifndef FPGA_H
#define FPGA_H

#include <signal.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#define LAYER_COUNT 3
#define LAYER_MAIN 0
#define LAYER_VIDEO 1
#define LAYER_OVERLAY 2

#define FORMAT_PAL8 0x08000000
#define FORMAT_ARGB1555 0x10000002
#define FORMAT_ARGB8888 0x20000005
#define FORMAT_BPP(format) (((format) + 0x7000000) >> 27)

#define NOT_SET (-1)

#define DISP_ADD_FUNC(functable, functype, member, func, tablesize) \
    if (tablesize >= offsetof(functype, member) + sizeof(void *)) \
        (functable)->member = (void *)func

typedef struct disp_adapter disp_adapter_t;
typedef struct fpga_ctx fpga_ctx_t;
typedef struct fpga fpga_t;
typedef struct draw_ctx draw_ctx_t;

typedef struct disp_surface {
    disp_adapter_t *adapter;
    unsigned format;
    unsigned offset;
    char *vidptr;
    unsigned long long paddr;
    int stride;
    unsigned flags;
    int width;
    int height;
    int reserved28[12];
} disp_surface_t;

typedef struct module_info {
    unsigned char major;
    unsigned char minor;
    unsigned char revision;
    unsigned char reserved3;
    const char *description;
} module_info_t;

typedef struct aperture {
    unsigned long long base;
    unsigned size;
    char *vaddr;
    int flags;
    int reserved14[5];
} aperture_t;

typedef struct video_mode {
    int xres;
    int yres;
    int refresh;
    unsigned format;
    int layerFormat;
    int builtin;
    int timing[14];
    int control;
    int pll;
} video_mode_t;

typedef struct regmap {
    int type;
    unsigned regsOffset;
    unsigned regsSize;
    unsigned vramOffset;
    int vramSize;
    int pnp;
    unsigned mode;
    unsigned engine;
    unsigned queue;
    unsigned vcap;
    unsigned irq;
    unsigned misc;
    unsigned scratch;
    unsigned scratchSize;
} regmap_t;

typedef struct layer_regs {
    unsigned reserved0;
    unsigned control;
    unsigned enable;
    unsigned overlayAlpha;
    unsigned mainAlpha;
    unsigned chromaColor;
    unsigned overlayOffset;
    unsigned alphaMapOffset;
    unsigned mainOffset;
    unsigned reserved24[23];
    unsigned timing[14];
    unsigned reservedb8[4];
    unsigned pll;
} layer_regs_t;

typedef struct engine_regs {
    unsigned control;
    unsigned status;
    unsigned reserved8;
    unsigned queueFree;
    unsigned debug[4];
} engine_regs_t;

typedef struct vcap_regs {
    unsigned control;
    unsigned reserved4[3];
    unsigned source;
    unsigned reserved14[3];
    unsigned start;
    unsigned size;
    unsigned end;
    unsigned max;
} vcap_regs_t;

typedef struct irq_regs {
    unsigned mask;
    unsigned enable;
    unsigned status;
} irq_regs_t;

typedef struct regptrs {
    char *base;
    char *pnp;
    volatile layer_regs_t *mode;
    volatile engine_regs_t *engine;
    volatile unsigned *queue;
    volatile vcap_regs_t *vcap;
    volatile irq_regs_t *irq;
    volatile unsigned *misc;
    char *scratch;
    char *vram;
} regptrs_t;

typedef struct layer_state {
    int enabled;
    unsigned offset;
    int blending;
    unsigned alpha;
    int chroma;
    unsigned chromaColor;
} layer_state_t;

typedef struct vcap_props {
    int flags;
    int field;
    int srcWidth;
    int srcHeight;
    int x1;
    int y1;
    int x2;
    int y2;
    int width;
    int height;
    int reserved[10];
} vcap_props_t;

struct cache_ctrl {
    int cache_line_size;
    int reserved4[2];
    int cache_flags;
    int fd;
    int reserved14;
    void (*cache_flush_rtn)(struct cache_ctrl *cinfo, void *vaddr, unsigned long long paddr, size_t len);
    void (*cache_invalidate_rtn)(struct cache_ctrl *cinfo, void *vaddr, unsigned long long paddr, size_t len);
    int reserved20[10];
};

typedef struct dmac_regs {
    unsigned source;
    unsigned dest;
    unsigned count;
    unsigned control;
} dmac_regs_t;

struct disp_adapter {
    int reserved0;
    struct fpga_ctx *ctx;
    struct fpga *fpga;
    void *pool;
    char pad010[0x4];
    struct fpga *vcapExt;
    int (*callback)(void *arg, int event, void *data);
    void *callbackArg;
    volatile unsigned *vsyncCount;
    char pad024[0x30];
    short pciIndex;
    char pad056[0xa];
    unsigned long long baseAddr0;
    char pad068[0x58];
    int cachelineAlign;
    char pad0c4[0xc];
    struct fpga *external;
    char pad0d4[0xc];
    unsigned vramSize;
    char pad0e4[0x8];
    int irqPriority;
};

struct fpga_ctx {
    struct disp_adapter *adapter;
    struct fpga *fpga;
    int external;
    regptrs_t regs;
    volatile struct dmac_regs *dmac;
    void *dmaBuffer;
    unsigned fallback;
    unsigned planeFlags;
    unsigned alphaFlags;
};

struct draw_ctx {
    int size;
    disp_adapter_t *adapter;
    fpga_ctx_t *ctx;
    char pad00c[0x4];
    unsigned flags;
    unsigned fgColor;
    char pad018[0x28];
    unsigned alphaMode;
    unsigned alphaM1;
    char pad048[0x4];
    int alphaMapX;
    int alphaMapY;
    disp_surface_t *alphaMap;
    disp_surface_t *surface;
    char pad05c[0x8];
    unsigned planemask;
    char pad068[0x60];
    disp_surface_t *dstAlpha;
    int dstAlphaX;
    int dstAlphaY;
};

struct fpga {
    struct disp_adapter *adapter;
    int allocated;
    int pciAttached;
    short pciIndex;
    char pad00e[0x2];
    regmap_t regmap;
    regptrs_t regs;
    unsigned regsAddr;
    unsigned vramAddr;
    unsigned scratchAddr;
    video_mode_t *modes;
    int modeCapacity;
    int modeCount;
    video_mode_t mode;
    int blitter888;
    int engine2d;
    int blitter;
    int vcap;
    int dctrl;
    int dmaChannel;
    unsigned dmaBufferAddr;
    struct cache_ctrl cacheControl;
    unsigned dmacAddr;
    unsigned dmacSize;
    void *dmacRegs;
    layer_state_t layers[3];
    int alphaMap;
    unsigned alphaMapOffset;
    char pad1a0[0x10];
    int irq;
    int interruptId;
    int vsyncChid;
    int engineChid;
    int vsyncCoid;
    int engineCoid;
    struct sigevent vsyncEvent;
    struct sigevent engineEvent;
    volatile unsigned vsyncCount;
    int vcapEnabled;
    vcap_props_t vcapProps;
    int vcapOffsetX;
    int vcapOffsetY;
    int vcapMaxX;
    int vcapMaxY;
    int vcapDirty;
    int vcapStartX;
    int vcapStartY;
    unsigned captureSize;
    float engineColor[4];
    unsigned queueSize;
    int busy;
    unsigned queueFree;
    int debug;
    int invertPlanemask;
    int verbose;
};

int clamp(int value, int min, int max);
void fpga_printf(fpga_t *fpga, int level, const char *format, ...);
void fpga_module_info(disp_adapter_t *adapter, module_info_t *info);
int fpga_dmac_get_reg_offset(int channel);
const struct sigevent *fpga_isr(void *area, int id);

int fpga_init(disp_adapter_t *adapter, const char *options);
void fpga_fini(disp_adapter_t *adapter);
int fpga_get_config_data(fpga_t *fpga, const char *options);
int fpga_read_pnp_config(fpga_t *fpga, char *regs);
void fpga_configure_builtin_modes(fpga_t *fpga);
int fpga_parse_mode_file(fpga_t *fpga, const char *path);
void fpga_vcap_check_version(fpga_t *fpga);
void fpga_2dengine_init(fpga_t *fpga);

void disp_perror(disp_adapter_t *adapter, const char *what);
int disp_register_adapter(disp_adapter_t *adapter);
void disp_unregister_adapter(disp_adapter_t *adapter);
int disp_pci_init(disp_adapter_t *adapter, unsigned flags);
void disp_pci_shutdown(disp_adapter_t *adapter);
void *disp_mmap_device_memory(unsigned long long paddr, int size, int prot, int flags);
void disp_munmap_device_memory(void *addr, int size);
void *disp_getmem(int size, int prot, int flags);
void disp_freemem(void *addr, int size);
unsigned long long disp_phys_addr(void *addr);
int cache_init(int flags, struct cache_ctrl *cinfo, const char *dllname);
int cache_fini(struct cache_ctrl *cinfo);

void fpga_queue_send_commands(fpga_ctx_t *ctx, unsigned *cmds, unsigned count);
void fpga_wait_idle_internal(fpga_ctx_t *ctx);

void fpga_blitter_set_dst_surface(fpga_ctx_t *ctx, unsigned addr, unsigned stride);
void fpga_blitter_set_dst_alpha_surface(fpga_ctx_t *ctx, unsigned addr, unsigned stride);
void fpga_blitter_set_src_surface(fpga_ctx_t *ctx, unsigned addr, unsigned stride);
void fpga_blitter_set_src_alpha_surface(fpga_ctx_t *ctx, unsigned addr, unsigned stride);
void fpga_blitter_set_color(fpga_ctx_t *ctx, unsigned color, unsigned alpha);
void fpga_blitter_set_factor(fpga_ctx_t *ctx, unsigned factor);
void fpga_blitter_fill(fpga_ctx_t *ctx, unsigned color, unsigned x, unsigned y, unsigned width, unsigned height, unsigned flags);
void fpga_blitter_copy(fpga_ctx_t *ctx, unsigned sx, unsigned sy, unsigned width, unsigned height, unsigned dx, unsigned dy,
                       unsigned flags);
void fpga_blitter_blend(fpga_ctx_t *ctx, unsigned sx, unsigned sy, unsigned width, unsigned height, unsigned dx, unsigned dy,
                        unsigned flags);
void fpga_2dengine_set_dst_surface(fpga_ctx_t *ctx, unsigned addr, int stride, int height);
void fpga_2dengine_set_color(fpga_ctx_t *ctx, unsigned color);

void fpga_queue_gen_interrupt(fpga_ctx_t *ctx);
void fpga_update_draw_surface(draw_ctx_t *draw);
void fpga_core_blit1(draw_ctx_t *draw, int sx, int sy, int dx, int dy, int width, int height);
void fpga_core_blit2(draw_ctx_t *draw, disp_surface_t *src, disp_surface_t *dst, int sx, int sy, int dx, int dy, int width,
                     int height);
void fpga_core_draw_solid_rect(draw_ctx_t *draw, unsigned color, int x1, int y1, int x2, int y2);
void fpga_core_wait_idle(draw_ctx_t *draw);
void fpga_dmac_transfer(draw_ctx_t *draw, disp_surface_t *src, disp_surface_t *dst, int sx, int sy, int dx, int dy,
                        int width, int height);
void fpga_ctx_blit(draw_ctx_t *draw, disp_surface_t *src, disp_surface_t *dst, int sx, int sy, int dx, int dy, int width,
                   int height);
void fpga_ctx_draw_rect(draw_ctx_t *draw, int x1, int y1, int x2, int y2);
void fpga_update_alpha(draw_ctx_t *draw);
void fpga_update_chroma(draw_ctx_t *draw);
void fpga_update_general(draw_ctx_t *draw);
void fpga_update_planemask(draw_ctx_t *draw);
void fpga_update_rop3(draw_ctx_t *draw);

int ffb_get_corefuncs(disp_adapter_t *adapter, unsigned format, void *funcs, int tabsize);
int ffb_get_contextfuncs(disp_adapter_t *adapter, void *funcs, int tabsize);
void ffb_core_blit1(draw_ctx_t *draw, int sx, int sy, int dx, int dy, int width, int height);
void ffb_core_blit2(draw_ctx_t *draw, disp_surface_t *src, disp_surface_t *dst, int sx, int sy, int dx, int dy, int width,
                    int height);
void ffb_ctx_blit(draw_ctx_t *draw, disp_surface_t *src, disp_surface_t *dst, int sx, int sy, int dx, int dy, int width,
                  int height);
void ffb_ctx_draw_rect(draw_ctx_t *draw, int x1, int y1, int x2, int y2);
void disp_printf(disp_adapter_t *adapter, const char *format, ...);
unsigned color_real_to_packed(unsigned format, float red, float green, float blue, float alpha);

int fpga_regmap_init(regmap_t *map);
void fpga_regmap_set_pointers(regptrs_t *regs, regmap_t *map, char *base, char *vram);
void fpga_layer_program(fpga_t *fpga);
void fpga_vcap_program(fpga_t *fpga);

#endif
