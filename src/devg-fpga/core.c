#include <sys/neutrino.h>
#include <sys/uio.h>
#include "fpga.h"

#define SURFACE_DISPLAYABLE 0x1
#define SURFACE_2D 0x20
#define SURFACE_DMA_SAFE 0x8000
#define DRAW_PLANEMASK 0x2000
#define FALLBACK_FORMAT 0x8
#define BLIT_1555 0x202
#define BLIT_ALPHA8 0x401
#define FILL_1555 0x200
#define FILL_ALPHA8 0x400
#define EVENT_WAIT_IDLE 3
#define PULSE_ENGINE '['
#define IDLE_TIMEOUT_NS 10000000000ULL

typedef struct core_funcs {
    void *wait_idle;
    void *reserved4[3];
    void *draw_solid_rect;
    void *reserved14[4];
    void *blit1;
    void *blit2;
    void *reserved2c;
    void *update_draw_surface;
} core_funcs_t;

int devg_get_corefuncs(disp_adapter_t *adapter, unsigned format, core_funcs_t *funcs, unsigned tabsize)
{
    fpga_t *fpga = adapter->fpga;

    if (ffb_get_corefuncs(adapter, format, funcs, tabsize) == -1)
        return -1;
    DISP_ADD_FUNC(funcs, core_funcs_t, wait_idle, fpga_core_wait_idle, tabsize);
    DISP_ADD_FUNC(funcs, core_funcs_t, blit2, fpga_core_blit2, tabsize);
    DISP_ADD_FUNC(funcs, core_funcs_t, update_draw_surface, fpga_update_draw_surface, tabsize);
    if (fpga->blitter) {
        DISP_ADD_FUNC(funcs, core_funcs_t, draw_solid_rect, fpga_core_draw_solid_rect, tabsize);
        DISP_ADD_FUNC(funcs, core_funcs_t, blit1, fpga_core_blit1, tabsize);
    }
    return 0;
}

void fpga_update_draw_surface(draw_ctx_t *draw)
{
    fpga_ctx_t *ctx = draw->ctx;
    fpga_t *fpga = ctx->fpga;
    disp_surface_t *surface = draw->surface;

    ctx->fallback &= ~FALLBACK_FORMAT;
    if (!fpga->blitter)
        return;
    switch (surface->format) {
    case FORMAT_ARGB1555:
    case FORMAT_ARGB8888:
        fpga_blitter_set_dst_surface(ctx, surface->offset, surface->stride / FORMAT_BPP(surface->format));
        break;
    case FORMAT_PAL8:
        fpga_blitter_set_dst_alpha_surface(ctx, surface->offset, surface->stride);
        break;
    default:
        ctx->fallback |= FALLBACK_FORMAT;
        break;
    }
}

void fpga_core_blit2(draw_ctx_t *draw, disp_surface_t *src, disp_surface_t *dst, int sx, int sy, int dx, int dy, int width,
                     int height)
{
    fpga_ctx_t *ctx = draw->ctx;
    fpga_t *fpga = ctx->fpga;
    disp_surface_t *surface;
    unsigned flags;
    int changed;

    if (!(dst->flags & SURFACE_2D))
        goto software;
    if (!(src->flags & SURFACE_DISPLAYABLE)) {
        if (fpga->dmaChannel == NOT_SET)
            goto software;
        if ((src->stride | dst->stride) & 31)
            goto software;
        if (!(dst->flags & SURFACE_DMA_SAFE))
            goto software;
        fpga_dmac_transfer(draw, src, dst, sx, sy, dx, dy, width, height);
        return;
    }
    if (!fpga->blitter) {
    software:
        ffb_core_blit2(draw, src, dst, sx, sy, dx, dy, width, height);
        return;
    }
    surface = draw->surface;
    flags = 0;
    changed = 0;
    if (dst->offset != surface->offset)
        changed = 1;
    switch (src->format) {
    case FORMAT_ARGB1555:
    case FORMAT_ARGB8888:
        fpga_blitter_set_src_surface(ctx, src->offset, src->stride / FORMAT_BPP(src->format));
        if (changed)
            fpga_blitter_set_dst_surface(ctx, dst->offset, dst->stride / FORMAT_BPP(dst->format));
        if (src->format == FORMAT_ARGB1555)
            flags = BLIT_1555;
        break;
    case FORMAT_PAL8:
        fpga_blitter_set_src_alpha_surface(ctx, src->offset, src->stride);
        if (changed)
            fpga_blitter_set_dst_alpha_surface(ctx, dst->offset, dst->stride);
        flags = BLIT_ALPHA8;
        break;
    default:
        goto software;
    }
    flags |= ctx->planeFlags;
    fpga_blitter_copy(ctx, sx, sy, width, height, dx, dy, flags);
    if (changed)
        fpga_update_draw_surface(draw);
}

void fpga_core_blit1(draw_ctx_t *draw, int sx, int sy, int dx, int dy, int width, int height)
{
    disp_surface_t *surface = draw->surface;
    fpga_ctx_t *ctx = draw->ctx;
    int distX = abs(sx - dx);
    int distY = abs(sy - dy);
    int overlapX = width - distX;
    int overlapY = height - distY;
    unsigned flags = 0;
    int rest;
    int pos;

    if (sx == dx && sy == dy)
        return;
    switch (surface->format) {
    case FORMAT_ARGB1555:
    case FORMAT_ARGB8888:
        fpga_blitter_set_src_surface(ctx, surface->offset, surface->stride / FORMAT_BPP(surface->format));
        if (surface->format == FORMAT_ARGB1555)
            flags = BLIT_1555;
        break;
    case FORMAT_PAL8:
        fpga_blitter_set_src_alpha_surface(ctx, surface->offset, surface->stride);
        flags = BLIT_ALPHA8;
        break;
    default:
        ffb_core_blit1(draw, sx, sy, dx, dy, width, height);
        return;
    }
    if (draw->flags & DRAW_PLANEMASK)
        flags |= ctx->planeFlags;
    if (overlapX > 0 && overlapY > 0 && sy <= dy) {
        if (distX > distY) {
            rest = width;
            if (sx > dx) {
                for (pos = sx; rest > distX; rest -= distX, pos += distX)
                    fpga_blitter_copy(ctx, pos, sy, distX, height, pos - distX, dy, flags);
                fpga_blitter_copy(ctx, sx + width - rest, sy, rest, height, dx + width - rest, dy, flags);
            } else {
                for (pos = sx + width - distX; rest > distX; rest -= distX, pos -= distX)
                    fpga_blitter_copy(ctx, pos, sy, distX, height, pos + distX, dy, flags);
                fpga_blitter_copy(ctx, sx, sy, rest, height, dx, dy, flags);
            }
        } else {
for (rest = height, pos = sy + height - distY; rest > distY; rest -= distY, pos -= distY)
                fpga_blitter_copy(ctx, sx, pos, width, distY, dx, pos + distY, flags);
            fpga_blitter_copy(ctx, sx, sy, width, rest, dx, dy, flags);
        }
    } else {
        fpga_blitter_copy(ctx, sx, sy, width, height, dx, dy, flags);
    }
}

void fpga_wait_idle_internal(fpga_ctx_t *ctx)
{
    fpga_t *fpga = ctx->fpga;
    unsigned long long timeout = IDLE_TIMEOUT_NS;
    struct _pulse pulse;
    iov_t iov;

    if (!fpga->busy)
        return;
    if (ctx->external) {
        ctx->adapter->callback(ctx->adapter->callbackArg, EVENT_WAIT_IDLE, 0);
        return;
    }
    fpga_queue_gen_interrupt(ctx);
    while (fpga->busy) {
        iov.iov_base = &pulse;
        iov.iov_len = sizeof(pulse);
        TimerTimeout(CLOCK_REALTIME, _NTO_TIMEOUT_RECEIVE, NULL, &timeout, NULL);
        if (MsgReceivev(fpga->engineChid, &iov, 1, NULL) == -1) {
            volatile engine_regs_t *engine = ctx->regs.engine;
            volatile irq_regs_t *irq = fpga->regs.irq;

            disp_perror(ctx->adapter, "devg-fpga: Waiting for blitter");
            disp_printf(ctx->adapter, "devg-fpga: queue level=%d, status=0x%08x, int_mask=0x%02x, int_enable=0x%08x",
                        engine->queueFree, engine->reserved8, irq->mask, irq->enable);
            disp_printf(ctx->adapter, "devg-fpga: debug=0x%08x, 0x%08x, 0x%08x, 0x%08x", engine->debug[0],
                        engine->debug[1], engine->debug[2], engine->debug[3]);
        } else if (pulse.code == PULSE_ENGINE) {
            ctx->fpga->busy = 0;
        }
    }
}

void fpga_core_wait_idle(draw_ctx_t *draw)
{
    fpga_ctx_t *ctx = draw->ctx;

    if (ctx->fpga->busy)
        fpga_wait_idle_internal(ctx);
}

void fpga_core_draw_solid_rect(draw_ctx_t *draw, unsigned color, int x1, int y1, int x2, int y2)
{
    fpga_ctx_t *ctx = draw->ctx;
    disp_surface_t *surface = draw->surface;
    int width = x2 - x1 + 1;
    int height = y2 - y1 + 1;
    unsigned flags = 0;

    switch (surface->format) {
    case FORMAT_ARGB1555:
        flags = FILL_1555;
        break;
    case FORMAT_ARGB8888:
        flags = 0;
        break;
    case FORMAT_PAL8:
        flags = FILL_ALPHA8;
        color <<= 24;
        break;
    }
    if (draw->flags & DRAW_PLANEMASK)
        flags |= ctx->planeFlags;
    fpga_blitter_fill(ctx, color, x1, y1, width, height, flags);
}
