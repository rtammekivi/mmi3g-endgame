#include "fpga.h"

#define ALLOC_ALIGN 32
#define ALLOC_ALIGN_1555 64
#define ALLOC_FLAGS_SUPPORTED 0x8406
#define ALLOC_FLAGS_MASK 0xffffff
#define SURFACE_DISPLAYABLE 0x1
#define SURFACE_2D_TARGET 0x20000
#define ALLOC_LAYER 0x1
#define ALLOC_3D 0x4

typedef struct surface_info {
    int aperture;
    unsigned offset;
} surface_info_t;

typedef struct alloc_info {
    int strideAlign;
    int heightAlign;
    int stride;
    int maxStride;
    int offsetAlign;
    int flags14;
    unsigned unsupported;
    unsigned flags;
} alloc_info_t;

typedef struct mem_funcs {
    void *init;
    void *fini;
    void *module_info;
    void *reset;
    void *alloc_surface;
    void *free_surface;
    void *mem_avail;
    void *alloc_layer_surface;
    void *reserved20;
    void *query_apertures;
    void *query_surface;
    void *get_alloc_info;
    void *get_alloc_layer_info;
} mem_funcs_t;

void *disp_vm_create_pool(disp_adapter_t *adapter, disp_surface_t *surface, int align);
int disp_vm_destroy_pool(disp_adapter_t *adapter, void *pool);
disp_surface_t *disp_vm_alloc_surface(void *pool, int width, int height, int stride, unsigned format,
                                      unsigned flags);
int disp_vm_free_surface(disp_adapter_t *adapter, disp_surface_t *surface);
unsigned long disp_vm_mem_avail(void *pool);

int fpga_mem_init(disp_adapter_t *adapter);
void fpga_mem_fini(disp_adapter_t *adapter);
int fpga_mem_reset(disp_adapter_t *adapter);
disp_surface_t *fpga_alloc_surface(disp_adapter_t *adapter, int width, int height, unsigned format, unsigned flags,
                                   unsigned sflags);
disp_surface_t *fpga_alloc_layer_surface(disp_adapter_t *adapter, int *displays, int *layers, int count,
                                         unsigned layerFormat, int surfaceIndex, int width, int height,
                                         unsigned flags, unsigned sflags);
int fpga_free_surface(disp_adapter_t *adapter, disp_surface_t *surface);
unsigned long fpga_mem_avail(disp_adapter_t *adapter);
int fpga_query_apertures(disp_adapter_t *adapter, aperture_t *apertures);
int fpga_query_surface(disp_adapter_t *adapter, disp_surface_t *surface, surface_info_t *info);
int fpga_get_alloc_info(disp_adapter_t *adapter, int width, int height, unsigned format, unsigned flags,
                        unsigned sflags, alloc_info_t *info);
int fpga_get_alloc_layer_info(void);

int devg_get_memfuncs(disp_adapter_t *adapter, mem_funcs_t *funcs, unsigned tabsize)
{
    DISP_ADD_FUNC(funcs, mem_funcs_t, init, fpga_mem_init, tabsize);
    DISP_ADD_FUNC(funcs, mem_funcs_t, fini, fpga_mem_fini, tabsize);
    DISP_ADD_FUNC(funcs, mem_funcs_t, module_info, fpga_module_info, tabsize);
    DISP_ADD_FUNC(funcs, mem_funcs_t, reset, fpga_mem_reset, tabsize);
    DISP_ADD_FUNC(funcs, mem_funcs_t, alloc_surface, fpga_alloc_surface, tabsize);
    DISP_ADD_FUNC(funcs, mem_funcs_t, alloc_layer_surface, fpga_alloc_layer_surface, tabsize);
    DISP_ADD_FUNC(funcs, mem_funcs_t, free_surface, fpga_free_surface, tabsize);
    DISP_ADD_FUNC(funcs, mem_funcs_t, mem_avail, fpga_mem_avail, tabsize);
    DISP_ADD_FUNC(funcs, mem_funcs_t, query_apertures, fpga_query_apertures, tabsize);
    DISP_ADD_FUNC(funcs, mem_funcs_t, query_surface, fpga_query_surface, tabsize);
    DISP_ADD_FUNC(funcs, mem_funcs_t, get_alloc_info, fpga_get_alloc_info, tabsize);
    DISP_ADD_FUNC(funcs, mem_funcs_t, get_alloc_layer_info, fpga_get_alloc_layer_info, tabsize);
    return 0;
}

int fpga_mem_init(disp_adapter_t *adapter)
{
    adapter->pool = NULL;
    return 0;
}

void fpga_mem_fini(disp_adapter_t *adapter)
{
    if (adapter->pool)
        disp_vm_destroy_pool(adapter, adapter->pool);
    adapter->pool = NULL;
}

int fpga_mem_reset(disp_adapter_t *adapter)
{
    fpga_t *fpga = adapter->fpga;
    disp_surface_t surface;

    if (adapter->pool)
        disp_vm_destroy_pool(adapter, adapter->pool);
    surface.width = surface.stride = adapter->vramSize - fpga->captureSize;
    surface.height = 1;
    surface.format = FORMAT_PAL8;
    surface.offset = fpga->captureSize;
    surface.vidptr = fpga->regs.vram + surface.offset;
    surface.paddr = fpga->vramAddr + surface.offset;
    surface.flags = 0x8000807f;
    if (!fpga->blitter888)
        surface.flags |= SURFACE_2D_TARGET;
    adapter->pool = disp_vm_create_pool(adapter, &surface, ALLOC_ALIGN);
    return 0;
}

disp_surface_t *fpga_alloc_surface(disp_adapter_t *adapter, int width, int height, unsigned format, unsigned flags,
                                   unsigned sflags)
{
    fpga_t *fpga = adapter->fpga;
    int stride = FORMAT_BPP(format) * width;
    unsigned unsupported;
    disp_surface_t *surface;

    if (!adapter->pool)
        return NULL;
    if (sflags & ALLOC_LAYER)
        return NULL;
    if (!fpga->engine2d && (sflags & ALLOC_3D))
        return NULL;
    if ((flags & SURFACE_DISPLAYABLE) != SURFACE_DISPLAYABLE) {
        if (format == FORMAT_ARGB1555)
            stride = (stride + ALLOC_ALIGN_1555 - 1) & ~(ALLOC_ALIGN_1555 - 1);
        else
            stride = (stride + ALLOC_ALIGN - 1) & ~(ALLOC_ALIGN - 1);
    }
    unsupported = 0;
    if (fpga->mode.format != format) {
        unsupported = 0x78;
        if (format == FORMAT_PAL8)
            unsupported = !fpga->blitter888 ? 0x50 : 0x79;
    }
    if (flags & unsupported)
        return NULL;
    if ((flags & SURFACE_2D_TARGET) && format >> 24 != 8)
        return NULL;
    if (!(flags & SURFACE_DISPLAYABLE) && !fpga->blitter && !fpga->engine2d)
        return NULL;
    if ((flags & SURFACE_2D_TARGET) && format >> 24 != 8)
        return NULL;
    surface = disp_vm_alloc_surface(adapter->pool, width, height, stride, format, flags);
    if (surface)
        surface->flags &= ~unsupported;
    return surface;
}

disp_surface_t *fpga_alloc_layer_surface(disp_adapter_t *adapter, int *displays, int *layers, int count,
                                         unsigned layerFormat, int surfaceIndex, int width, int height,
                                         unsigned flags, unsigned sflags)
{
    fpga_t *fpga = adapter->fpga;
    unsigned format;
    int xres, yres;
    int i;

    if (surfaceIndex > 0)
        return NULL;
    switch (layerFormat) {
    case 1:
        format = FORMAT_ARGB1555;
        break;
    case 4:
        format = FORMAT_ARGB8888;
        break;
    case 6:
        format = FORMAT_PAL8;
        break;
    default:
        return NULL;
    }
    xres = fpga->mode.xres;
    yres = fpga->mode.yres;
    for (i = 0; i < count; i++) {
        if ((unsigned)layers[i] >= LAYER_COUNT || displays[i] > 0)
            return NULL;
        if (layers[i] == LAYER_VIDEO)
            return NULL;
        if (fpga->mode.format != format) {
            if (fpga->blitter888 || format != FORMAT_PAL8)
                return NULL;
            if (layers[i] != LAYER_OVERLAY)
                return NULL;
        }
        if (width != xres || height < yres)
            return NULL;
    }
    flags |= SURFACE_DISPLAYABLE;
    return fpga_alloc_surface(adapter, width, height, format, flags, sflags);
}

int fpga_free_surface(disp_adapter_t *adapter, disp_surface_t *surface)
{
    return disp_vm_free_surface(adapter, surface);
}

unsigned long fpga_mem_avail(disp_adapter_t *adapter)
{
    if (!adapter->pool)
        return 0;
    return disp_vm_mem_avail(adapter->pool);
}

int fpga_query_apertures(disp_adapter_t *adapter, aperture_t *apertures)
{
    fpga_t *fpga = adapter->fpga;
    int count = 0;

    apertures->base = fpga->vramAddr;
    apertures->size = fpga->regmap.vramSize;
    apertures->flags = 1;
    apertures++;
    count++;
    apertures->base = fpga->regsAddr;
    apertures->size = fpga->regmap.regsSize;
    apertures->flags = 1;
    apertures++;
    count++;
    if (fpga->dmaChannel != NOT_SET) {
        apertures->base = fpga->dmacAddr;
        apertures->size = fpga->dmacSize;
        apertures->flags = 1;
        apertures++;
        count++;
        apertures->base = fpga->dmaBufferAddr;
        apertures->size = 0x8000;
        apertures->flags = 1;
        apertures++;
        count++;
    }
    return count;
}

int fpga_query_surface(disp_adapter_t *adapter, disp_surface_t *surface, surface_info_t *info)
{
    info->aperture = 0;
    info->offset = surface->offset;
    return 0;
}

int fpga_get_alloc_info(disp_adapter_t *adapter, int width, int height, unsigned format, unsigned flags,
                        unsigned sflags, alloc_info_t *info)
{
    unsigned stride;
    unsigned unsupported;

    flags &= ALLOC_FLAGS_MASK;
    unsupported = flags & ~ALLOC_FLAGS_SUPPORTED;
    if (unsupported)
        return -1;
    info->strideAlign = ALLOC_ALIGN;
    info->heightAlign = 1;
    stride = FORMAT_BPP(format) * width;
    if (stride & (ALLOC_ALIGN - 1))
        stride = (stride & ~(ALLOC_ALIGN - 1)) + ALLOC_ALIGN;
    info->stride = stride;
    info->maxStride = -1;
    info->offsetAlign = ALLOC_ALIGN;
    info->flags14 = 0x300;
    info->unsupported = unsupported;
    info->flags = flags | 0x10006;
    return 0;
}

int fpga_get_alloc_layer_info(void)
{
    return -1;
}
