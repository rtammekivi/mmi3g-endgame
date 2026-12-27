#include "fpga.h"

#define SURFACE_2D 0x20
#define SURFACE_ALPHA_MAP 0x20000
#define DRAW_ALPHA 0x8
#define DRAW_CHROMA 0x10
#define DRAW_ROP3 0x600
#define DRAW_PLANEMASK 0x2000
#define DRAW_COMPLEX 0xffff07ff
#define ALPHA_OP_MASK 0xffff
#define ALPHA_OP_BLEND 0x102
#define ALPHA_M1_MASK 0xff0000
#define ALPHA_M1_PIXEL 0x10000
#define ALPHA_M1_GLOBAL 0x40000
#define ALPHA_M1_MAP 0x80000
#define FALLBACK_NO_BLITTER 0x1
#define FALLBACK_ALPHA 0x2
#define FALLBACK_ROP3 0x4
#define FALLBACK_CHROMA 0x10
#define FALLBACK_PLANEMASK 0x20
#define PLANE_KEEP_ALPHA 0x200
#define PLANE_KEEP_COLOR 0x400
#define BLEND_FACTOR 0x10

typedef struct context_funcs {
    void *reserved0[2];
    void *draw_rect;
    void *blit;
    void *update_general;
    void *reserved14;
    void *update_rop3;
    void *update_chroma;
    void *update_alpha;
    void *reserved24;
    void *update_planemask;
} context_funcs_t;

int devg_get_contextfuncs(disp_adapter_t *adapter, context_funcs_t *funcs, unsigned tabsize)
{
    if (ffb_get_contextfuncs(adapter, funcs, tabsize) == -1)
        return -1;
    DISP_ADD_FUNC(funcs, context_funcs_t, draw_rect, fpga_ctx_draw_rect, tabsize);
    DISP_ADD_FUNC(funcs, context_funcs_t, blit, fpga_ctx_blit, tabsize);
    DISP_ADD_FUNC(funcs, context_funcs_t, update_rop3, fpga_update_rop3, tabsize);
    DISP_ADD_FUNC(funcs, context_funcs_t, update_chroma, fpga_update_chroma, tabsize);
    DISP_ADD_FUNC(funcs, context_funcs_t, update_alpha, fpga_update_alpha, tabsize);
    DISP_ADD_FUNC(funcs, context_funcs_t, update_planemask, fpga_update_planemask, tabsize);
    DISP_ADD_FUNC(funcs, context_funcs_t, update_general, fpga_update_general, tabsize);
    return 0;
}

void fpga_ctx_draw_rect(draw_ctx_t *draw, int x1, int y1, int x2, int y2)
{
    fpga_ctx_t *ctx = draw->ctx;
    int width, height;
    unsigned color;
    unsigned mode;
    unsigned flags;

    if (ctx->fallback)
        goto software;
    if (!(draw->flags & DRAW_COMPLEX)) {
        fpga_core_draw_solid_rect(draw, draw->fgColor, x1, y1, x2, y2);
        return;
    }
    if (!(draw->flags & DRAW_ALPHA)) {
    software:
        ffb_ctx_draw_rect(draw, x1, y1, x2, y2);
        return;
    }
    width = x2 - x1 + 1;
    height = y2 - y1 + 1;
    color = draw->fgColor;
    mode = draw->alphaMode & ALPHA_M1_MASK;
    if (mode & ALPHA_M1_MAP) {
        disp_surface_t *map = draw->alphaMap;

        if (map->width < draw->alphaMapX + width || map->height < draw->alphaMapY + height)
            goto software;
        fpga_blitter_set_src_alpha_surface(ctx, map->offset + draw->alphaMapY * map->stride + draw->alphaMapX, map->stride);
        if (!(int)draw->dstAlpha) {
            fpga_blitter_set_color(ctx, color, 0xff000000);
            flags = ctx->planeFlags | ctx->alphaFlags | 0x209;
        } else {
            disp_surface_t *dst = draw->dstAlpha;
            unsigned offset = dst->offset + draw->dstAlphaY * dst->stride + draw->dstAlphaX;

            fpga_blitter_set_color(ctx, color, 0);
            fpga_blitter_set_dst_alpha_surface(ctx, offset, dst->stride);
            flags = ctx->planeFlags | ctx->alphaFlags | 0x1;
        }
        fpga_blitter_blend(ctx, 0, 0, width, height, x1, y1, flags);
    } else if (mode & ALPHA_M1_PIXEL) {
        fpga_blitter_set_color(ctx, color, 0);
        flags = ctx->planeFlags | ctx->alphaFlags | 0x3;
        fpga_blitter_blend(ctx, 0, 0, width, height, x1, y1, flags);
    } else if (mode & ALPHA_M1_GLOBAL) {
        fpga_blitter_set_color(ctx, (color & 0xffffff) | 0xff000000, 0xff000000);
        if (draw->surface->format == FORMAT_ARGB1555)
            flags = ctx->planeFlags | ctx->alphaFlags | 0x20b;
        else
            flags = ctx->planeFlags | ctx->alphaFlags | 0x3;
        fpga_blitter_blend(ctx, 0, 0, width, height, x1, y1, flags);
    } else {
        goto software;
    }
}

void fpga_ctx_blit(draw_ctx_t *draw, disp_surface_t *src, disp_surface_t *dst, int sx, int sy, int dx, int dy, int width,
                   int height)
{
    fpga_ctx_t *ctx = draw->ctx;
    unsigned mode;
    int changed;

    if (ctx->fallback)
        goto software;
    if (!(src->flags & dst->flags & SURFACE_2D))
        goto software;
    if (src->format != dst->format)
        goto software;
    if (src->offset == dst->offset)
        goto software;
    if (!(draw->flags & DRAW_COMPLEX)) {
        fpga_core_blit2(draw, src, dst, sx, sy, dx, dy, width, height);
        return;
    }
    if (draw->flags & DRAW_ALPHA) {
        mode = draw->alphaMode & ALPHA_M1_MASK;
        changed = 0;
        if (dst->offset != draw->surface->offset)
            changed = 1;
        if (mode & ALPHA_M1_MAP) {
            disp_surface_t *map = draw->alphaMap;
            int stride;
            unsigned flags;

            if (draw->alphaMapX != sx || draw->alphaMapY != sy)
                goto software;
            if (map->width < sx + width || map->height < sy + height)
                goto software;
            if (map->stride != (int)(src->stride / FORMAT_BPP(src->format)))
                goto software;
            stride = map->stride;
            fpga_blitter_set_src_alpha_surface(ctx, map->offset, stride);
            fpga_blitter_set_src_surface(ctx, src->offset, src->stride / FORMAT_BPP(src->format));
            if (changed)
                fpga_blitter_set_dst_surface(ctx, dst->offset, stride);
            if (!(int)draw->dstAlpha) {
                fpga_blitter_set_color(ctx, 0, 0xff000000);
                flags = ctx->planeFlags | ctx->alphaFlags | 0x208;
            } else {
                disp_surface_t *alpha = draw->dstAlpha;

                fpga_blitter_set_dst_alpha_surface(ctx, alpha->offset + draw->dstAlphaY * alpha->stride + draw->dstAlphaX,
                                                   alpha->stride);
                flags = ctx->planeFlags | ctx->alphaFlags;
            }
            fpga_blitter_blend(ctx, sx, sy, width, height, dx, dy, flags);
            if (changed)
                fpga_update_draw_surface(draw);
            return;
        }
        if (mode & ALPHA_M1_PIXEL) {
            unsigned flags;

            fpga_blitter_set_src_surface(ctx, src->offset, src->stride / FORMAT_BPP(src->format));
            if (changed)
                fpga_blitter_set_dst_surface(ctx, dst->offset, dst->stride / FORMAT_BPP(dst->format));
            flags = ctx->planeFlags | ctx->alphaFlags;
            fpga_blitter_blend(ctx, sx, sy, width, height, dx, dy, flags);
            if (changed)
                fpga_update_draw_surface(draw);
            return;
        }
        if (mode & ALPHA_M1_GLOBAL) {
            unsigned flags;

            fpga_blitter_set_src_surface(ctx, src->offset, src->stride / FORMAT_BPP(src->format));
            if (changed)
                fpga_blitter_set_dst_surface(ctx, dst->offset, dst->stride / FORMAT_BPP(dst->format));
            fpga_blitter_set_color(ctx, 0xff000000, 0xff000000);
            if (dst->format == FORMAT_ARGB1555)
                flags = ctx->planeFlags | ctx->alphaFlags | 0x20a;
            else
                flags = ctx->planeFlags | ctx->alphaFlags | 0x2;
            fpga_blitter_blend(ctx, sx, sy, width, height, dx, dy, flags);
            if (changed)
                fpga_update_draw_surface(draw);
            return;
        }
    }
software:
    ffb_ctx_blit(draw, src, dst, sx, sy, dx, dy, width, height);
}

void fpga_update_rop3(draw_ctx_t *draw)
{
    fpga_ctx_t *ctx = draw->ctx;

    if (draw->flags & DRAW_ROP3)
        ctx->fallback |= FALLBACK_ROP3;
    else
        ctx->fallback &= ~FALLBACK_ROP3;
}

void fpga_update_chroma(draw_ctx_t *draw)
{
    fpga_ctx_t *ctx = draw->ctx;

    if (draw->flags & DRAW_CHROMA)
        ctx->fallback |= FALLBACK_CHROMA;
    else
        ctx->fallback &= ~FALLBACK_CHROMA;
}

void fpga_update_alpha(draw_ctx_t *draw)
{
    fpga_ctx_t *ctx = draw->ctx;
    unsigned mode = draw->alphaMode;
    unsigned m1;

    ctx->fallback &= ~FALLBACK_ALPHA;
    ctx->alphaFlags &= ~BLEND_FACTOR;
    if (!(draw->flags & DRAW_ALPHA))
        return;
    m1 = mode & ALPHA_M1_MASK;
    if ((mode & ALPHA_OP_MASK) != ALPHA_OP_BLEND) {
        ctx->fallback |= FALLBACK_ALPHA;
        return;
    }
    switch (draw->surface->format) {
    case FORMAT_ARGB1555:
        if (m1 == ALPHA_M1_MAP || m1 == (ALPHA_M1_MAP | ALPHA_M1_GLOBAL)) {
            if (draw->alphaMap->flags & SURFACE_ALPHA_MAP) {
                if (m1 & ALPHA_M1_GLOBAL) {
                    ctx->alphaFlags |= BLEND_FACTOR;
                    fpga_blitter_set_factor(ctx, draw->alphaM1);
                }
            } else {
                ctx->fallback |= FALLBACK_ALPHA;
            }
        } else if (m1 & ALPHA_M1_GLOBAL) {
            ctx->alphaFlags |= BLEND_FACTOR;
            fpga_blitter_set_factor(ctx, draw->alphaM1);
        } else {
            ctx->fallback |= FALLBACK_ALPHA;
        }
        break;
    case FORMAT_ARGB8888:
        if (m1 == ALPHA_M1_PIXEL || m1 == ALPHA_M1_GLOBAL || m1 == (ALPHA_M1_PIXEL | ALPHA_M1_GLOBAL)) {
            if (m1 & ALPHA_M1_GLOBAL) {
                ctx->alphaFlags |= BLEND_FACTOR;
                fpga_blitter_set_factor(ctx, draw->alphaM1);
            }
        } else {
            ctx->fallback |= FALLBACK_ALPHA;
        }
        break;
    case FORMAT_PAL8:
        ctx->fallback |= FALLBACK_ALPHA;
        break;
    }
}

void fpga_update_planemask(draw_ctx_t *draw)
{
    fpga_ctx_t *ctx = draw->ctx;
    unsigned planemask = draw->planemask;

    if (ctx->fpga->invertPlanemask)
        planemask = ~planemask;
    ctx->fallback &= ~FALLBACK_PLANEMASK;
    if (draw->flags & DRAW_PLANEMASK) {
        switch (draw->surface->format) {
        case FORMAT_ARGB1555:
            planemask &= 0xffff;
            if (planemask)
                ctx->fallback |= FALLBACK_PLANEMASK;
            break;
        case FORMAT_ARGB8888:
            if (planemask == 0)
                ctx->planeFlags = 0;
            else if (planemask == 0xff000000)
                ctx->planeFlags = PLANE_KEEP_ALPHA;
            else if (planemask == 0xffffff)
                ctx->planeFlags = PLANE_KEEP_COLOR;
            else if (planemask == 0xffffffff)
                ctx->planeFlags = PLANE_KEEP_ALPHA | PLANE_KEEP_COLOR;
            else
                ctx->fallback |= FALLBACK_PLANEMASK;
            break;
        case FORMAT_PAL8:
            planemask &= 0xff;
            if (planemask)
                ctx->fallback |= FALLBACK_PLANEMASK;
            break;
        }
    } else {
        ctx->planeFlags = 0;
    }
}

void fpga_update_general(draw_ctx_t *draw)
{
    fpga_ctx_t *ctx = draw->ctx;

    if (ctx->fpga->blitter)
        ctx->fallback &= ~FALLBACK_NO_BLITTER;
    else
        ctx->fallback |= FALLBACK_NO_BLITTER;
    fpga_update_draw_surface(draw);
    fpga_update_rop3(draw);
    fpga_update_chroma(draw);
    fpga_update_alpha(draw);
    fpga_update_planemask(draw);
}
