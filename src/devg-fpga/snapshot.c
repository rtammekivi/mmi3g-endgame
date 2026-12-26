#include "fpga.h"

#define ROP_COPY 0xcc
#define DRAW_ALPHA 0x8
#define ALPHA_OP_BLEND 0x102
#define ALPHA_M1_PIXEL 0x10000
#define ALPHA_M1_GLOBAL 0x40000
#define ALPHA_M1_MAP 0x80000
#define SURFACE_FLAGS 0x80008007
#define SURFACE_ALPHA_FLAGS 0x80028007
#define OPAQUE 0xff000000

int fpga_snapshot(disp_adapter_t *adapter, int display, int layer, int x1, int y1, int x2, int y2, disp_surface_t *dst)
{
    fpga_t *fpga = adapter->fpga;
    draw_ctx_t draw;
    char funcs[120];
    disp_surface_t surface;
    disp_surface_t alpha;
    int x, y;
    int i;

    if (display || layer)
        return -1;
    x1 = clamp(x1, 0, fpga->mode.xres - 1);
    x1 = clamp(x1, 0, dst->width - 1);
    y1 = clamp(y1, 0, fpga->mode.yres - 1);
    y1 = clamp(y1, 0, dst->height - 1);
    x2 = clamp(x2, 0, fpga->mode.xres - 1);
    x2 = clamp(x2, 0, dst->width - 1);
    y2 = clamp(y2, 0, fpga->mode.yres - 1);
    y2 = clamp(y2, 0, dst->height - 1);
    if (x1 >= x2 || y1 >= y2)
        return 0;
    memset(funcs, 0, sizeof(funcs));
    if (ffb_get_corefuncs(adapter, dst->format, funcs, sizeof(funcs)) < 0)
        return -1;
    memset(&draw, 0, sizeof(draw));
    draw.rop = ROP_COPY;
    draw.funcs = funcs;
    draw.pattern = funcs;
    draw.adapter = adapter;
    draw.ctx = adapter->ctx;
    draw.clipX1 = 0;
    draw.clipY1 = 0;
    draw.clipX2 = dst->width - 1;
    draw.clipY2 = dst->height - 1;
    draw.surface = dst;
    draw.fgColor = 0;
    ffb_ctx_draw_rect(&draw, x1, y1, x2, y2);
    for (i = 0; i < LAYER_COUNT; i++) {
        if (!fpga->layers[i].enabled)
            continue;
        if (i == LAYER_VIDEO)
            continue;
        memset(&surface, 0, sizeof(surface));
        surface.size = sizeof(surface);
        if (fpga->blitter888)
            surface.format = FORMAT_ARGB8888;
        else
            surface.format = FORMAT_ARGB1555;
        surface.offset = fpga->layers[i].offset;
        surface.vidptr = fpga->regs.vram + fpga->layers[i].offset;
        surface.paddr = fpga->vramAddr + fpga->layers[i].offset;
        surface.stride = fpga->mode.xres * FORMAT_BPP(surface.format);
        surface.flags = SURFACE_FLAGS;
        surface.width = fpga->mode.xres;
        surface.height = fpga->mode.yres;
        surface.adapter = adapter;
        if (fpga->layers[i].blending) {
            draw.flags = DRAW_ALPHA;
            draw.alphaMode = ALPHA_M1_GLOBAL | ALPHA_OP_BLEND;
            draw.alphaM1 = fpga->layers[i].alpha;
            if (i == LAYER_OVERLAY) {
                if (!fpga->blitter888) {
                    if (fpga->alphaMap) {
                        memset(&alpha, 0, sizeof(alpha));
                        alpha.size = sizeof(alpha);
                        alpha.format = FORMAT_PAL8;
                        alpha.offset = fpga->alphaMapOffset;
                        alpha.vidptr = fpga->regs.vram + fpga->alphaMapOffset;
                        alpha.paddr = fpga->vramAddr + fpga->alphaMapOffset;
                        alpha.stride = fpga->mode.xres;
                        alpha.flags = SURFACE_ALPHA_FLAGS;
                        alpha.width = fpga->mode.xres;
                        alpha.height = fpga->mode.yres;
                        alpha.adapter = adapter;
                        draw.alphaMap = &alpha;
                        draw.alphaMapX = x1;
                        draw.alphaMapY = y1;
                        draw.alphaMode |= ALPHA_M1_MAP;
                    }
                } else {
                    draw.alphaMode |= ALPHA_M1_PIXEL;
                }
            }
        } else {
            draw.flags = 0;
            draw.alphaMode = 0;
        }
        ffb_ctx_blit(&draw, &surface, dst, x1, y1, x1, y1, x2 - x1 + 1, y2 - y1 + 1);
    }
    if (dst->format == FORMAT_ARGB8888) {
        for (y = y1; y <= y2; y++) {
            unsigned *pixel = (unsigned *)(dst->vidptr + y * dst->stride + x1 * FORMAT_BPP(dst->format));

            for (x = x1; x <= x2; x++) {
                *pixel |= OPAQUE;
                pixel++;
            }
        }
    }
    return 0;
}
