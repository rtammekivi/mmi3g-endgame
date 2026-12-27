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
#define FORMAT_TEX_ARGB1555 0x10000012
#define FORMAT_TEX_ARGB8888 0x20000017
#define FORMAT_BPP(format) (((format) + 0x7000000) >> 27)

#define NOT_SET (-1)

#define DISP_ADD_FUNC(functable, functype, member, func, tablesize) \
    if (tablesize >= offsetof(functype, member) + sizeof(void *)) \
        (functable)->member = (void *)func

typedef struct disp_adapter disp_adapter_t;
typedef struct fpga_ctx fpga_ctx_t;
typedef struct fpga fpga_t;
typedef struct draw_ctx draw_ctx_t;
typedef struct draw3d_ctx draw3d_ctx_t;
typedef struct rend_ctx rend_ctx_t;
typedef struct vertex_queue vertex_queue_t;

typedef struct disp_surface {
    int size;
    unsigned format;
    unsigned offset;
    char *vidptr;
    unsigned long long paddr;
    int stride;
    unsigned flags;
    int width;
    int height;
    int reserved28[2];
    disp_adapter_t *adapter;
    int reserved34[9];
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
    void *vaddr;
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
    void *ctx;
    void *fpga;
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
    void *dmac;
    void *dmaBuffer;
    unsigned fallback;
    unsigned planeFlags;
    unsigned alphaFlags;
};

struct draw_ctx {
    int size;
    disp_adapter_t *adapter;
    void *ctx;
    void *funcs;
    unsigned flags;
    unsigned fgColor;
    char pad018[0x4];
    void *pattern;
    char pad020[0xe];
    unsigned short rop;
    char pad030[0x10];
    unsigned alphaMode;
    unsigned alphaM1;
    char pad048[0x4];
    int alphaMapX;
    int alphaMapY;
    disp_surface_t *alphaMap;
    disp_surface_t *surface;
    char pad05c[0x8];
    unsigned planemask;
    int clipX1;
    int clipY1;
    int clipX2;
    int clipY2;
    char pad078[0x50];
    disp_surface_t *dstAlpha;
    int dstAlphaX;
    int dstAlphaY;
    char pad0d4[0x10];
    int reservede4;
};

#define TEXTURE_LEVELS 12

typedef struct texture {
    int reserved0;
    unsigned formats[TEXTURE_LEVELS];
    int reserved34[2];
    char *levels[TEXTURE_LEVELS];
    int widths[TEXTURE_LEVELS];
    int heights[TEXTURE_LEVELS];
    int strides[TEXTURE_LEVELS];
    void *palette;
} texture_t;

typedef struct vertex {
    int reserved0[28];
    union {
        struct {
            float x;
            float y;
            float z;
        };
        float position[3];
    };
    int clip;
} vertex_t;

typedef struct span {
    int reserved0;
    int red;
    int redStep;
    int green;
    int greenStep;
    int blue;
    int blueStep;
    int alpha;
    int alphaStep;
    int fog;
    int fogStep;
    int z;
    int zStep;
    int colors;
    int coverage;
    int reserved3c[7];
} span_t;

typedef void (*span_func_t)(rend_ctx_t *rend, int x, int y, int width, span_t *span);

typedef struct target {
    int width;
    int height;
    unsigned short *depth;
    int depthStride;
    unsigned short *stencil;
    int stencilStride;
} target_t;

struct vertex_queue {
    float *vertices[4];
    char pad010[0x50];
    int components[4];
    char pad070[0x7c];
    int reservedec;
};

typedef struct draw_ops {
    long triangleMode;
    int positionType;
    int reserved8[4];
    long lineMode;
    int colorType;
    int reserved20[4];
    long pointMode;
    int texCoordType;
    int reserved38[4];
    void (*primBegin)();
    void (*primEnd)();
    void (*sendVertices)();
    int reserved54;
    void (*drawTriangle)();
    void (*drawLine)();
    void (*drawPoints)();
    span_func_t span;
    vertex_queue_t *vertexQueue;
    int vertexQueueSize;
} draw_ops_t;

struct draw3d_ctx {
    unsigned dirty;
    char pad004[0xc];
    unsigned cullFlags;
    char pad014[0x4];
    unsigned char alphaTest;
    unsigned char blend;
    unsigned char logicOp;
    char pad01b[0x1];
    unsigned char cullFace;
    unsigned char depthTest;
    unsigned char fog;
    unsigned char lighting;
    unsigned char lineSmooth;
    char pad021[0x2];
    unsigned char polygonSmooth;
    char pad024[0x2];
    unsigned char stencilTest;
    char pad027[0x465];
    float clearColor[4];
    float clearDepth;
    unsigned clearStencil;
    int clearX1;
    int clearX2;
    int clearY1;
    int clearY2;
    char pad4b4[0x8];
    unsigned depthFunc;
    unsigned char depthMask;
    char pad4c1[0x3];
    unsigned stencilFunc;
    unsigned stencilFail;
    unsigned stencilZFail;
    unsigned stencilZPass;
    int stencilMask;
    int stencilWriteMask;
    int stencilRef;
    int viewportX;
    int viewportY;
    int viewportWidth;
    int viewportHeight;
    float color[4];
    unsigned char colorMask[4];
    unsigned alphaFunc;
    float alphaRef;
    unsigned blendSrc;
    unsigned blendDst;
    char pad514[0x10];
    float fogColor[4];
    unsigned logicOpMode;
    unsigned shadeModel;
    char pad53c[0xc];
    float modelview[16][16];
    float projection[3][16];
    char pada08[0x8];
    int modelviewDepth;
    int projectionDepth;
    char pada18[0x304];
    int textureCount;
    char padd20[0x10];
    draw_ops_t ops;
};

struct rend_ctx {
    fpga_ctx_t *ctx;
    fpga_t *fpga;
    struct draw3d_ctx *draw;
    struct target *target;
    disp_surface_t *surface;
    int smooth;
    int alphaTest;
    int logicOp;
    unsigned logicOpMode;
    int blend;
    int depthTest;
    int depthLess;
    int depthWrite;
    unsigned depthFunc;
    int stencilTest;
    unsigned stencilFunc;
    int stencilRef;
    int stencilMask;
    int stencilWriteMask;
    unsigned stencilFail;
    unsigned stencilZFail;
    unsigned stencilZPass;
    unsigned alphaFunc;
    int alphaRef;
    unsigned blendSrc;
    unsigned blendDst;
    int fog;
    int fogRed;
    int fogGreen;
    int fogBlue;
    int texture;
    int colorMasked;
    unsigned colorMask;
    int smoothLines;
    unsigned state;
    int colorDirty;
    float matrix[16];
    int affine;
    vertex_queue_t *queue;
    float viewport[4];
    int prim;
    int vertexCount;
    unsigned vertexFlags;
    int flat;
    vertex_t first;
    vertex_t ring[4];
    int current;
    int last;
    int beforeLast;
    span_func_t spanFlat;
    span_func_t spanBasic;
    span_func_t spanTexFog;
    span_func_t spanAa;
    span_func_t spanComplex;
    int discard;
};

typedef struct buffer_config {
    int bytesPerPixel;
    unsigned format;
    int redBits;
    int greenBits;
    int blueBits;
    int alphaBits;
    int depthBits;
    int stencilBits;
    int maxWidth;
    int maxHeight;
    int slow;
} buffer_config_t;

typedef struct real_color {
    float red;
    float green;
    float blue;
    float alpha;
} real_color_t;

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
    real_color_t engineColor;
    unsigned queueSize;
    int busy;
    unsigned queueFree;
    int debug;
    int invertPlanemask;
    int verbose;
};

int clamp(int value, int min, int max);
int fpga_snapshot(disp_adapter_t *adapter, int display, int layer, int x1, int y1, int x2, int y2, disp_surface_t *dst);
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
void fpga_2dengine_set_clipping(fpga_ctx_t *ctx, int x1, int y1, int x2, int y2);
void fpga_2dengine_draw_triangle(fpga_ctx_t *ctx, float x1, float y1, float x2, float y2, float x3, float y3);
void fpga_2dengine_draw_aa_line(fpga_ctx_t *ctx, float x1, float y1, float x2, float y2);
void fpga_2dengine_update_color(rend_ctx_t *rend);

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

int fpga_3d_query_caps(fpga_ctx_t *ctx, int *caps);
int fpga_3d_query_buffer_config(fpga_ctx_t *ctx, int index, buffer_config_t *config);
target_t *fpga_3d_create_target(fpga_ctx_t *ctx, int type, int width, int height);
void fpga_3d_destroy_target(fpga_ctx_t *ctx, target_t *target);
rend_ctx_t *fpga_3d_create_context(fpga_ctx_t *ctx, draw3d_ctx_t *draw);
void fpga_3d_destroy_context(rend_ctx_t *rend);
void fpga_3d_make_current(rend_ctx_t *rend, target_t *target);
int fpga_3d_span_prepare(rend_ctx_t *rend);
unsigned fpga_3d_clear(rend_ctx_t *rend, unsigned mask);
void fpga_3d_set_draw_surface(rend_ctx_t *rend, disp_surface_t *surface);
void fpga_3d_read_image(fpga_ctx_t *ctx, int x, int y, int width, int height, unsigned format, int stride,
                        disp_surface_t *surface, char *image, int flip);
void fpga_3d_flush(rend_ctx_t *rend);
void fpga_3d_wait_idle(rend_ctx_t *rend);
int fpga_3d_init(disp_adapter_t *adapter);
void fpga_3d_fini(disp_adapter_t *adapter);
void fpga_3d_draw_triangle_preclipped(rend_ctx_t *rend, vertex_t *a, vertex_t *b, vertex_t *c);
void fpga_3d_draw_triangle(rend_ctx_t *rend, vertex_t *a, vertex_t *b, vertex_t *c);
void fpga_3d_draw_aa_line(rend_ctx_t *rend, vertex_t *a, vertex_t *b);
void fpga_3d_draw_aa_line_preclipped(rend_ctx_t *rend, vertex_t *a, vertex_t *b);
void fpga_3d_draw_line(rend_ctx_t *rend, vertex_t *a, vertex_t *b);
void fpga_3d_draw_points(rend_ctx_t *rend, vertex_t *vertex, int count);
void fpga_3d_prim_begin(rend_ctx_t *rend, int prim, int count, unsigned flags);
void fpga_3d_prim_end(rend_ctx_t *rend);
void fpga_3d_send_vertices(rend_ctx_t *rend, int count);
void fpga_3d_span_flat_x555(rend_ctx_t *rend, int x, int y, int width, span_t *span);
void fpga_3d_span_basic_x555(rend_ctx_t *rend, int x, int y, int width, span_t *span);
void fpga_3d_span_aa_x555(rend_ctx_t *rend, int x, int y, int width, span_t *span);
void fpga_3d_span_tex_fog_x555(rend_ctx_t *rend, int x, int y, int width, span_t *span);
void fpga_3d_span_complex_x555(rend_ctx_t *rend, int x, int y, int width, span_t *span);
void fpga_3d_span_flat_x888(rend_ctx_t *rend, int x, int y, int width, span_t *span);
void fpga_3d_span_basic_x888(rend_ctx_t *rend, int x, int y, int width, span_t *span);
void fpga_3d_span_aa_x888(rend_ctx_t *rend, int x, int y, int width, span_t *span);
void fpga_3d_span_tex_fog_x888(rend_ctx_t *rend, int x, int y, int width, span_t *span);
void fpga_3d_span_complex_x888(rend_ctx_t *rend, int x, int y, int width, span_t *span);
int fpga_3d_update_state(rend_ctx_t *rend);
void matmul();
void fpga_3d_create_texture();
void fpga_3d_destroy_texture(fpga_ctx_t *ctx, texture_t *texture);
void fpga_3d_set_tex_image(fpga_ctx_t *ctx, texture_t *texture, int width, int height, int level, unsigned srcFormat,
                           unsigned format, int srcStride, const char *image, const void *palette);
void fpga_3d_set_tex_image_copy(fpga_ctx_t *ctx, texture_t *texture, disp_surface_t *surface, int x, int y, int width,
                                int height, int level, unsigned format);
void fpga_3d_update_tex_image(fpga_ctx_t *ctx, texture_t *texture, int x, int y, int width, int height, int level,
                              unsigned srcFormat, int srcStride, const char *image);
void fpga_3d_update_tex_image_copy(fpga_ctx_t *ctx, texture_t *texture, disp_surface_t *surface, int sx, int sy, int dx,
                                   int dy, int width, int height, int level);
int fpga_3d_imagecopy(unsigned srcFormat, unsigned dstFormat, int width, int height, int bpp, int srcStride, int dstStride,
                       const char *src, char *dst);

#endif
