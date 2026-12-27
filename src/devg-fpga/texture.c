#include "fpga.h"

#define FORMAT_PAL4 0x0400000f
#define FORMAT_PAL4_ALPHA 0x04000010
#define FORMAT_PAL8_RGB 0x0800000d
#define FORMAT_PAL8_RGBA 0x0800000e
#define FORMAT_TEX_RGB555 0x10000005
#define FORMAT_TEX_RGB888 0x18000002
#define FORMAT_TEX_RGBA8888 0x20000001
#define INTERNAL_RGB 100
#define INTERNAL_RGBA 101
#define FORMAT_BITS(format) ((format) >> 24)

void fpga_3d_create_texture()
{
}

void fpga_3d_destroy_texture(fpga_ctx_t *ctx, texture_t *texture)
{
    int i;

    for (i = 0; i < TEXTURE_LEVELS; i++)
        if (texture->levels[i])
            free(texture->levels[i]);
    if (texture->palette)
        free(texture->palette);
}

void fpga_3d_set_tex_image(fpga_ctx_t *ctx, texture_t *texture, int width, int height, int level, unsigned srcFormat,
                           unsigned format, int srcStride, const char *image, const void *palette)
{
    int paletteSize = 0;
    unsigned bpp;
    int stride;

    switch (srcFormat) {
    case FORMAT_PAL4:
        paletteSize = 16 * 3;
        break;
    case FORMAT_PAL4_ALPHA:
        paletteSize = 16 * 4;
        break;
    case FORMAT_PAL8_RGB:
        paletteSize = 256 * 3;
        break;
    case FORMAT_PAL8_RGBA:
        paletteSize = 256 * 4;
        break;
    }
    switch (format) {
    case INTERNAL_RGBA:
        format = FORMAT_TEX_RGBA8888;
        break;
    case INTERNAL_RGB:
        format = FORMAT_TEX_RGB888;
        break;
    case FORMAT_TEX_RGB555:
        format = FORMAT_TEX_ARGB1555;
        break;
    }
    bpp = FORMAT_BITS(format);
    stride = (int)(width * bpp) / 8;
    if (texture->strides[level] != stride || texture->heights[level] != height) {
        if (texture->levels[level])
            free(texture->levels[level]);
        texture->levels[level] = malloc(stride * height);
    }
    if (palette) {
        if (texture->palette && texture->formats[0] != srcFormat) {
            free(texture->palette);
            texture->palette = NULL;
        }
        if (!texture->palette)
            texture->palette = malloc(paletteSize);
        memcpy(texture->palette, palette, paletteSize);
    }
    texture->widths[level] = width;
    texture->heights[level] = height;
    texture->strides[level] = stride;
    texture->formats[level] = format;
    if (image) {
        char *dst = texture->levels[level];

        if (dst)
            fpga_3d_imagecopy(srcFormat, format, width, height, bpp, srcStride, stride, image, dst);
    }
}

void fpga_3d_set_tex_image_copy(fpga_ctx_t *ctx, texture_t *texture, disp_surface_t *surface, int x, int y, int width,
                                int height, int level, unsigned format)
{
    unsigned bpp;
    unsigned srcFormat;
    int stride;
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
    switch (format) {
    case INTERNAL_RGBA:
        format = FORMAT_TEX_RGBA8888;
        break;
    case INTERNAL_RGB:
        format = FORMAT_TEX_RGB888;
        break;
    case FORMAT_TEX_RGB555:
        format = FORMAT_TEX_ARGB1555;
        break;
    }
    bpp = FORMAT_BITS(format);
    stride = (int)(width * bpp) / 8;
    if (texture->strides[level] != stride || texture->heights[level] != height) {
        if (texture->levels[level])
            free(texture->levels[level]);
        texture->levels[level] = malloc(stride * height);
    }
    texture->widths[level] = width;
    texture->heights[level] = height;
    texture->strides[level] = stride;
    texture->formats[level] = format;
    src = surface->vidptr + (surface->height - y - 1) * surface->stride + x * FORMAT_BPP(surface->format);
    if (texture->levels[level])
        fpga_3d_imagecopy(srcFormat, format, width, height, bpp, -surface->stride, stride, src, texture->levels[level]);
}

void fpga_3d_update_tex_image(fpga_ctx_t *ctx, texture_t *texture, int x, int y, int width, int height, int level,
                              unsigned srcFormat, int srcStride, const char *image)
{
    unsigned format = texture->formats[level];
    unsigned bpp = FORMAT_BITS(format);
    int stride = texture->strides[level];
    char *dst = texture->levels[level] + (int)(x * bpp) / 8 + y * stride;

    fpga_3d_imagecopy(srcFormat, format, width, height, bpp, srcStride, stride, image, dst);
}

void fpga_3d_update_tex_image_copy(fpga_ctx_t *ctx, texture_t *texture, disp_surface_t *surface, int sx, int sy, int dx,
                                   int dy, int width, int height, int level)
{
    unsigned format = texture->formats[level];
    unsigned bpp = FORMAT_BITS(format);
    int stride = texture->strides[level];
    unsigned srcFormat;
    char *src, *dst;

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
    dst = texture->levels[level] + (int)(dx * bpp) / 8 + dy * stride;
    src = surface->vidptr + (surface->height - sy - 1) * surface->stride + sx * FORMAT_BPP(surface->format);
    fpga_3d_imagecopy(srcFormat, format, width, height, bpp, -surface->stride, stride, src, dst);
}
