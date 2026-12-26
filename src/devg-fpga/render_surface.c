#include "fpga.h"

#define FORMAT_TEX_ARGB1555 0x10000012
#define FORMAT_TEX_ARGB8888 0x20000017

void fpga_3d_set_draw_surface(rend_ctx_t *rend, disp_surface_t *surface)
{
    rend->surface = surface;
    if (rend->fpga->engine2d)
        fpga_2dengine_set_dst_surface(rend->ctx, surface->offset, surface->stride, surface->height);
}

void fpga_3d_read_image(fpga_ctx_t *ctx, int x, int y, int width, int height, unsigned format, int stride,
                        disp_surface_t *surface, char *image, int flip)
{
    fpga_t *fpga = ctx->fpga;
    int srcStride = surface->stride;
    int bpp = format >> 24;
    unsigned srcFormat;
    char *src;

    switch (surface->format) {
    case FORMAT_ARGB8888:
        srcFormat = FORMAT_TEX_ARGB8888;
        break;
    case FORMAT_ARGB1555:
        srcFormat = FORMAT_TEX_ARGB1555;
        break;
    default:
        return;
    }
    if (flip) {
        src = surface->vidptr + (surface->height - y - 1) * srcStride + x * FORMAT_BPP(surface->format);
        srcStride = -srcStride;
    } else {
        src = surface->vidptr + y * srcStride + x * FORMAT_BPP(surface->format);
    }
    if (fpga->busy)
        fpga_wait_idle_internal(ctx);
    fpga_3d_imagecopy(srcFormat, format, width, height, bpp, srcStride, stride, src, image);
}

void fpga_3d_flush(rend_ctx_t *rend)
{
}

void fpga_3d_wait_idle(rend_ctx_t *rend)
{
    if (rend->fpga->busy)
        fpga_wait_idle_internal(rend->ctx);
}
