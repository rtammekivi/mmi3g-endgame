#include "fpga.h"

#define CLEAR_DEPTH 0x100
#define CLEAR_STENCIL 0x400
#define CLEAR_COLOR 0x4000
#define SURFACE_2D 0x20
#define TARGET_DEPTH 1
#define TARGET_STENCIL 2
#define TARGET_BOTH 3
#define QUEUE_SIZE 512

typedef struct rend_funcs {
    void *init;
    void *fini;
    void *module_info;
    void *query_caps;
    void *query_buffer_config;
    void *create_context;
    void *destroy_context;
    void *create_target;
    void *destroy_target;
    void *create_texture;
    void *destroy_texture;
    void *set_tex_image;
    void *set_tex_image_copy;
    void *update_tex_image;
    void *update_tex_image_copy;
    void *read_image;
    void *flush;
    void *wait_idle;
    void *make_current;
    void *set_draw_surface;
    void *span_prepare;
    void *clear;
    void *update_state;
} rend_funcs_t;

int devg_get_rendfuncs(disp_adapter_t *adapter, rend_funcs_t *funcs, unsigned tabsize)
{
    DISP_ADD_FUNC(funcs, rend_funcs_t, init, fpga_3d_init, tabsize);
    DISP_ADD_FUNC(funcs, rend_funcs_t, fini, fpga_3d_fini, tabsize);
    DISP_ADD_FUNC(funcs, rend_funcs_t, module_info, fpga_module_info, tabsize);
    DISP_ADD_FUNC(funcs, rend_funcs_t, query_caps, fpga_3d_query_caps, tabsize);
    DISP_ADD_FUNC(funcs, rend_funcs_t, query_buffer_config, fpga_3d_query_buffer_config, tabsize);
    DISP_ADD_FUNC(funcs, rend_funcs_t, span_prepare, fpga_3d_span_prepare, tabsize);
    DISP_ADD_FUNC(funcs, rend_funcs_t, create_target, fpga_3d_create_target, tabsize);
    DISP_ADD_FUNC(funcs, rend_funcs_t, destroy_target, fpga_3d_destroy_target, tabsize);
    DISP_ADD_FUNC(funcs, rend_funcs_t, create_texture, fpga_3d_create_texture, tabsize);
    DISP_ADD_FUNC(funcs, rend_funcs_t, destroy_texture, fpga_3d_destroy_texture, tabsize);
    DISP_ADD_FUNC(funcs, rend_funcs_t, set_tex_image, fpga_3d_set_tex_image, tabsize);
    DISP_ADD_FUNC(funcs, rend_funcs_t, set_tex_image_copy, fpga_3d_set_tex_image_copy, tabsize);
    DISP_ADD_FUNC(funcs, rend_funcs_t, update_tex_image, fpga_3d_update_tex_image, tabsize);
    DISP_ADD_FUNC(funcs, rend_funcs_t, update_tex_image_copy, fpga_3d_update_tex_image_copy, tabsize);
    DISP_ADD_FUNC(funcs, rend_funcs_t, read_image, fpga_3d_read_image, tabsize);
    DISP_ADD_FUNC(funcs, rend_funcs_t, create_context, fpga_3d_create_context, tabsize);
    DISP_ADD_FUNC(funcs, rend_funcs_t, destroy_context, fpga_3d_destroy_context, tabsize);
    DISP_ADD_FUNC(funcs, rend_funcs_t, make_current, fpga_3d_make_current, tabsize);
    DISP_ADD_FUNC(funcs, rend_funcs_t, set_draw_surface, fpga_3d_set_draw_surface, tabsize);
    DISP_ADD_FUNC(funcs, rend_funcs_t, clear, fpga_3d_clear, tabsize);
    DISP_ADD_FUNC(funcs, rend_funcs_t, update_state, fpga_3d_update_state, tabsize);
    DISP_ADD_FUNC(funcs, rend_funcs_t, flush, fpga_3d_flush, tabsize);
    DISP_ADD_FUNC(funcs, rend_funcs_t, wait_idle, fpga_3d_wait_idle, tabsize);
    return 0;
}

int fpga_3d_init(disp_adapter_t *adapter)
{
    return (int)adapter->ctx;
}

void fpga_3d_fini(disp_adapter_t *adapter)
{
}

int fpga_3d_query_caps(fpga_ctx_t *ctx, int *caps)
{
    if (ctx->fpga->engine2d)
        *caps = 1;
    else
        *caps = 0;
    return 0;
}

int fpga_3d_query_buffer_config(fpga_ctx_t *ctx, int index, buffer_config_t *config)
{
    fpga_t *fpga = ctx->fpga;

    if (index > 3)
        return -1;
    if (fpga->blitter888) {
        config->bytesPerPixel = 4;
        config->format = 0x20000001;
        config->alphaBits = 0;
        config->redBits = 8;
        config->greenBits = 8;
        config->blueBits = 8;
    } else {
        config->bytesPerPixel = 1;
        config->format = 0x10000005;
        config->alphaBits = 0;
        config->redBits = 5;
        config->greenBits = 5;
        config->blueBits = 5;
    }
    config->slow = 1;
    switch (index) {
    case 0:
        config->depthBits = 0;
        config->stencilBits = 0;
        if (fpga->engine2d)
            config->slow = 0;
        break;
    case 1:
        config->depthBits = 16;
        config->stencilBits = 0;
        break;
    case 2:
        config->depthBits = 0;
        config->stencilBits = 16;
        break;
    case 3:
        config->depthBits = 16;
        config->stencilBits = 16;
        break;
    }
    config->maxWidth = 2048;
    config->maxHeight = 2048;
    return 0;
}

target_t *fpga_3d_create_target(fpga_ctx_t *ctx, int type, int width, int height)
{
    target_t *target;
    int depthBytes = 0;
    int stencilBytes = 0;

    if ((unsigned)type > TARGET_BOTH)
        return NULL;
    target = calloc(1, sizeof(*target));
    if (!target)
        return NULL;
    target->width = width;
    target->height = height;
    switch (type) {
    case TARGET_DEPTH:
        depthBytes = 2;
        break;
    case TARGET_STENCIL:
        stencilBytes = 2;
        break;
    case TARGET_BOTH:
        depthBytes = 2;
        stencilBytes = 2;
        break;
    }
    if (depthBytes) {
        target->depthStride = depthBytes * width;
        target->depth = malloc(target->depthStride * height);
        if (!target->depth) {
            free(target);
            return NULL;
        }
    }
    if (stencilBytes) {
        target->stencilStride = stencilBytes * width;
        target->stencil = malloc(target->stencilStride * height);
        if (!target->stencil) {
            if (target->depth)
                free(target->depth);
            free(target);
            return NULL;
        }
    }
    return target;
}

void fpga_3d_destroy_target(fpga_ctx_t *ctx, target_t *target)
{
    if (target->depth)
        free(target->depth);
    if (target->stencil)
        free(target->stencil);
    free(target);
}

rend_ctx_t *fpga_3d_create_context(fpga_ctx_t *ctx, draw3d_ctx_t *draw)
{
    draw_ops_t *ops = &draw->ops;
    rend_ctx_t *rend = calloc(1, sizeof(*rend));

    if (!rend)
        return NULL;
    ops->texCoordType = 7;
    ops->colorType = 7;
    ops->positionType = 7;
    ops->drawTriangle = fpga_3d_draw_triangle_preclipped;
    ops->drawLine = fpga_3d_draw_line;
    ops->drawPoints = fpga_3d_draw_points;
    ops->primBegin = fpga_3d_prim_begin;
    ops->primEnd = fpga_3d_prim_end;
    ops->sendVertices = fpga_3d_send_vertices;
    rend->draw = draw;
    rend->ctx = ctx;
    rend->fpga = ctx->fpga;
    if (rend->fpga->blitter888) {
        rend->spanFlat = fpga_3d_span_flat_x888;
        rend->spanBasic = fpga_3d_span_basic_x888;
        rend->spanTexFog = fpga_3d_span_tex_fog_x888;
        rend->spanAa = fpga_3d_span_aa_x888;
        rend->spanComplex = fpga_3d_span_complex_x888;
    } else {
        rend->spanFlat = fpga_3d_span_flat_x555;
        rend->spanBasic = fpga_3d_span_basic_x555;
        rend->spanTexFog = fpga_3d_span_tex_fog_x555;
        rend->spanAa = fpga_3d_span_aa_x555;
        rend->spanComplex = fpga_3d_span_complex_x555;
    }
    if (rend->fpga->engine2d) {
        ops->vertexQueueSize = QUEUE_SIZE;
        rend->queue = calloc(1, sizeof(*rend->queue));
        ops->vertexQueue = rend->queue;
        rend->queue->vertices[0] = calloc(4, QUEUE_SIZE);
        rend->queue->vertices[1] = calloc(4, QUEUE_SIZE);
        rend->queue->vertices[2] = calloc(4, QUEUE_SIZE);
        rend->queue->vertices[3] = calloc(4, QUEUE_SIZE);
        rend->queue->components[0] = 4;
        rend->queue->components[1] = 4;
        rend->queue->components[2] = 4;
        rend->queue->components[3] = 4;
    }
    return rend;
}

void fpga_3d_destroy_context(rend_ctx_t *rend)
{
    if (rend->fpga->engine2d) {
        free(rend->queue->vertices[0]);
        free(rend->queue->vertices[1]);
        free(rend->queue->vertices[2]);
        free(rend->queue->vertices[3]);
        free(rend->queue);
    }
    free(rend);
}

void fpga_3d_make_current(rend_ctx_t *rend, target_t *target)
{
    rend->target = target;
}

int fpga_3d_span_prepare(rend_ctx_t *rend)
{
    if (rend->fpga->busy)
        fpga_wait_idle_internal(rend->ctx);
    return 1;
}

static void fill16(unsigned short *dst, unsigned short color, int width, int height, unsigned stride)
{
    unsigned pair;

    if (!dst)
        return;
    pair = color | color << 16;
    for (; height; height--) {
        unsigned short *p = dst;
        unsigned count = width;
        unsigned *q, *end;

        if ((unsigned)p & 3) {
            *p++ = color;
            count--;
        }
        q = (unsigned *)p;
        end = q + count / 2;
        while (q != end)
            *q++ = pair;
        if (count & 1)
            p[count - 1] = color;
        dst += stride / 2;
    }
}

static void fill32(unsigned *dst, unsigned color, int width, int height, unsigned stride)
{
    if (!dst)
        return;
    for (; height; height--) {
        unsigned *p = dst;
        unsigned *end = dst + width;

        while (p != end)
            *p++ = color;
        dst += stride / 4;
    }
}

unsigned fpga_3d_clear(rend_ctx_t *rend, unsigned mask)
{
    draw3d_ctx_t *draw = rend->draw;
    disp_surface_t *surface = rend->surface;
    target_t *target = rend->target;
    int x, y, width, height;

    x = draw->clearX1;
    width = draw->clearX2 - x + 1;
    y = surface->height - draw->clearY2 - 1;
    height = draw->clearY2 - draw->clearY1 + 1;
    if (mask & CLEAR_COLOR) {
        unsigned color = color_real_to_packed(surface->format, draw->clearColor[0], draw->clearColor[1],
                                              draw->clearColor[2], 1.0f);

        if (surface->flags & SURFACE_2D && rend->fpga->engine2d) {
            float x1, y1, x2, y2;

            fpga_2dengine_set_color(rend->ctx, color);
            x1 = x;
            y1 = y;
            y2 = y + height;
            x2 = x + width;
            fpga_2dengine_draw_triangle(rend->ctx, x1, y1, x1, y2, x2, y2);
            fpga_2dengine_draw_triangle(rend->ctx, x1, y1, x2, y2, x2, y1);
            fpga_2dengine_set_color(rend->ctx, color_real_to_packed(surface->format, draw->color[0], draw->color[1],
                                                                    draw->color[2], draw->color[3]));
        } else if (surface->flags & SURFACE_2D && rend->fpga->blitter) {
            draw_ctx_t rect;

            memset(&rect, 0, sizeof(rect));
            rect.ctx = rend->ctx;
            rect.surface = surface;
            fpga_update_draw_surface(&rect);
            fpga_core_draw_solid_rect(&rect, color, x, y, x + width - 1, y + height - 1);
        } else if (surface->format == FORMAT_ARGB1555) {
            fill16((unsigned short *)(surface->vidptr + (y * surface->stride + x)), color, width, height, surface->stride);
        } else if (surface->format == FORMAT_ARGB8888) {
            fill32((unsigned *)(surface->vidptr + (y * surface->stride + x)), color, width, height, surface->stride);
        }
    }
    if (mask & CLEAR_STENCIL && target->stencil)
        fill16((unsigned short *)((char *)target->stencil + (y * target->stencilStride + x)), draw->clearStencil, width,
               height, target->stencilStride);
    if (mask & CLEAR_DEPTH && target->depth) {
        int depth = draw->clearDepth * 65536.0f;

        fill16((unsigned short *)((char *)target->depth + (y * target->depthStride + x)), depth ? depth - 1 : 0, width,
               height, target->depthStride);
    }
    return mask & ~(CLEAR_COLOR | CLEAR_STENCIL | CLEAR_DEPTH);
}
