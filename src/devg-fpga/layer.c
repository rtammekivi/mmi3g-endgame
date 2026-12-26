#include "fpga.h"

#define LAYER_CAP_PRIMARY 0x80000000
#define CHROMAKEY_ENABLE 0x1
#define CHROMAKEY_DEST 0x4
#define BLEND_SOURCE 0x10000
#define BLEND_GLOBAL 0x40000
#define BLEND_MULTIPLY 0x80000
#define LAYER_EVENT_UPDATE 6
#define INTERLACED_REFRESH 50

#define CTRL_KEEP_OVERLAY 0x4
#define CTRL_INTERLACED 0x10
#define CTRL_CHROMA 0x20

typedef struct layer_info {
    int size;
    unsigned format;
    unsigned caps;
    unsigned blendCaps;
    unsigned reserved10;
    unsigned chromaCaps;
    int srcMaxHeight;
    int srcMaxWidth;
    int srcMinHeight;
    int srcMinWidth;
    int dstMaxHeight;
    int dstMaxWidth;
    int dstMinHeight;
    int dstMinWidth;
    int maxScaleX;
    int maxScaleY;
    int minScaleX;
    int minScaleY;
    unsigned long long order;
    int reserved50;
    int video;
    int reserved58[8];
} layer_info_t;

int fpga_layer_query(disp_adapter_t *adapter, int display, int layer, int formatIndex, layer_info_t *out)
{
    fpga_t *fpga = adapter->fpga;
    layer_info_t info;
    int requested;
    int size;

    if (!out)
        return -1;
    if (layer >= LAYER_COUNT)
        return -1;
    if (formatIndex > 0)
        return -1;
    requested = sizeof(info);
    memset(&info, 0, requested);
    requested = out->size;
    if (requested > 0)
        size = requested;
    else
        size = sizeof(info);
    info.size = size;
    info.maxScaleX = 1;
    info.minScaleX = 1;
    info.maxScaleY = 1;
    info.minScaleY = 1;
    info.reserved10 = 0;
    info.order = 1ULL << layer;
    switch (layer) {
    case LAYER_MAIN:
        info.format = fpga->mode.layerFormat;
        info.caps = 0x80;
        info.blendCaps = 0x40000;
        info.chromaCaps = 0;
        break;
    case LAYER_VIDEO:
        info.format = 0x10000;
        info.caps = 0x98;
        info.blendCaps = 0x50102;
        info.chromaCaps = 0;
        info.video = 1;
        break;
    case LAYER_OVERLAY:
        info.format = fpga->mode.layerFormat;
        info.caps = 0x80;
        info.blendCaps = 0xd0902;
        info.chromaCaps = 0x801;
        break;
    default:
        return -1;
    }
    info.dstMinWidth = fpga->mode.xres;
    info.dstMaxWidth = fpga->mode.xres;
    info.dstMinHeight = fpga->mode.yres;
    info.dstMaxHeight = fpga->mode.yres;
    info.srcMaxWidth = info.srcMinWidth = info.dstMaxWidth;
    info.srcMaxHeight = info.srcMinHeight = info.dstMaxHeight;
    if (layer == LAYER_OVERLAY)
        info.caps |= LAYER_CAP_PRIMARY;
    memcpy(out, &info, size);
    return 0;
}

int fpga_layer_enable(disp_adapter_t *adapter, int display, int layer)
{
    fpga_t *fpga = adapter->fpga;

    if (layer >= LAYER_COUNT)
        return -1;
    fpga->layers[layer].enabled = 1;
    return 0;
}

int fpga_layer_disable(disp_adapter_t *adapter, int display, int layer)
{
    fpga_t *fpga = adapter->fpga;

    if (layer >= LAYER_COUNT)
        return -1;
    fpga->layers[layer].enabled = 0;
    return 0;
}

int fpga_layer_set_surface(disp_adapter_t *adapter, int display, int layer, int index, disp_surface_t **surfaces)
{
    fpga_t *fpga = adapter->fpga;

    if (!surfaces[0])
        return -1;
    if (layer >= LAYER_COUNT || layer == LAYER_VIDEO)
        return -1;
    fpga->layers[layer].offset = surfaces[0]->offset;
    return 0;
}

int fpga_layer_set_source_viewport(disp_adapter_t *adapter, int display, int layer, int x1, int y1, int x2, int y2)
{
    fpga_t *fpga = adapter->fpga;

    if (layer != LAYER_VIDEO) {
        if (x1 != 0 || y1 != 0 || x2 != fpga->mode.xres - 1 || y2 != fpga->mode.yres - 1)
            return -1;
    }
    return 0;
}

int fpga_layer_set_dest_viewport(disp_adapter_t *adapter, int display, int layer, int x1, int y1, int x2, int y2)
{
    fpga_t *fpga = adapter->fpga;
    int maxX = fpga->mode.xres - 1;
    int maxY = fpga->mode.yres - 1;

    x1 = clamp(x1, 0, maxX);
    y1 = clamp(y1, 0, maxY);
    x2 = clamp(x2, 0, maxX);
    y2 = clamp(y2, 0, maxY);
    if (layer == LAYER_VIDEO) {
        fpga->vcapOffsetX = x1;
        fpga->vcapOffsetY = y1;
        fpga->vcapMaxX = x2 - x1 + 1;
        fpga->vcapMaxY = y2 - y1 + 1;
        fpga->vcapDirty = 1;
    } else if (x1 != 0 || y1 != 0 || x2 != maxX || y2 != maxY) {
        return -1;
    }
    return 0;
}

int fpga_layer_set_blending(disp_adapter_t *adapter, int display, int layer, unsigned mode, unsigned alpha1,
                            unsigned alpha2)
{
    fpga_t *fpga = adapter->fpga;

    if (!mode) {
        fpga->layers[layer].blending = 0;
        fpga->layers[layer].alpha = 0xff;
        return 0;
    }
    if (mode & BLEND_GLOBAL)
        fpga->layers[layer].alpha = alpha1;
    else
        fpga->layers[layer].alpha = 0xff;
    if ((mode & BLEND_MULTIPLY) || (mode & BLEND_SOURCE) || (mode & BLEND_GLOBAL))
        fpga->layers[layer].blending = 1;
    else
        fpga->layers[layer].blending = 0;
    return 0;
}

int fpga_layer_set_chromakey(disp_adapter_t *adapter, int display, int layer, unsigned mode, unsigned color)
{
    fpga_t *fpga = adapter->fpga;

    if (display != 0 || layer >= LAYER_COUNT)
        return -1;
    if (!mode) {
        fpga->layers[layer].chroma = 0;
        return 0;
    }
    if (layer != LAYER_OVERLAY)
        return -1;
    if (!(mode & CHROMAKEY_ENABLE))
        return -1;
    if (mode & CHROMAKEY_DEST)
        return -1;
    fpga->layers[LAYER_OVERLAY].chroma = 1;
    if (fpga->blitter888)
        fpga->layers[layer].chromaColor = (color >> 16 & 0xff) << 16 | (color & 0xff00) | (color & 0xff);
    else
        fpga->layers[layer].chromaColor =
            (color >> 16 & 0xf8) << 7 | (color >> 8 & 0xf8) << 2 | (color & 0xf8) >> 3;
    return 0;
}

int fpga_layer_set_flags(void)
{
    return -1;
}

void fpga_layer_update_begin(void)
{
}

void fpga_layer_program(fpga_t *fpga)
{
    volatile layer_regs_t *regs = fpga->regs.mode;
    unsigned enable = 0;
    int i;
    int bit;

    if (fpga->mode.builtin && fpga->mode.refresh == INTERLACED_REFRESH)
        enable = CTRL_INTERLACED;
    for (i = 0; i < LAYER_COUNT; i++) {
        if (fpga->layers[i].enabled) {
            switch (i) {
            case LAYER_MAIN:
                bit = 1;
                break;
            case LAYER_VIDEO:
                bit = 3;
                break;
            case LAYER_OVERLAY:
                bit = 0;
                break;
            default:
                bit = 0;
                break;
            }
            enable |= 1 << bit;
        }
    }
    if (fpga->layers[LAYER_OVERLAY].blending && (fpga->blitter888 || fpga->alphaMap))
        enable |= CTRL_KEEP_OVERLAY;
    if (fpga->layers[LAYER_OVERLAY].chroma) {
        enable |= CTRL_CHROMA;
        regs->chromaColor = fpga->layers[LAYER_OVERLAY].chromaColor;
    }
    regs->enable = enable;
    if (fpga->layers[LAYER_OVERLAY].enabled)
        regs->overlayAlpha = fpga->layers[LAYER_OVERLAY].alpha;
    else
        regs->overlayAlpha = 0;
    regs->mainAlpha = fpga->layers[LAYER_VIDEO].enabled ? fpga->layers[LAYER_VIDEO].alpha
                                                        : fpga->layers[LAYER_MAIN].alpha;
    regs->overlayOffset = fpga->layers[LAYER_OVERLAY].offset;
    regs->mainOffset = fpga->layers[LAYER_MAIN].offset;
    regs->alphaMapOffset = fpga->alphaMapOffset;
    if (fpga->vcap && fpga->vcapDirty) {
        fpga_vcap_program(fpga);
        fpga->vcapDirty = 0;
    }
}

void fpga_layer_update_end(disp_adapter_t *adapter, int display, int reserved6, int reserved7, int sync)
{
    fpga_layer_program(adapter->fpga);
    if (sync && adapter->callback)
        adapter->callback(adapter->callbackArg, LAYER_EVENT_UPDATE, &display);
}

void fpga_layer_reset(disp_adapter_t *adapter, int display, int layer)
{
    fpga_t *fpga = adapter->fpga;

    if (display == 0 && layer < LAYER_COUNT) {
        memset(&fpga->layers[layer], 0, sizeof(layer_state_t));
        fpga->layers[layer].alpha = 0xff;
    }
}

int fpga_layer_set_order(void)
{
    return -1;
}

int fpga_layer_set_alpha_map(disp_adapter_t *adapter, int display, int layer, disp_surface_t *surface)
{
    fpga_t *fpga = adapter->fpga;

    if (fpga->blitter888 || layer != LAYER_OVERLAY)
        return surface == NULL ? 0 : -1;
    if (!surface) {
        fpga->alphaMap = 0;
        fpga->alphaMapOffset = 0;
        return 0;
    }
    if (surface->width == fpga->mode.xres && surface->height == fpga->mode.yres && (surface->flags & 1)
        && surface->format == FORMAT_PAL8) {
        fpga->alphaMap = 1;
        fpga->alphaMapOffset = surface->offset;
        return 0;
    }
    return -1;
}
