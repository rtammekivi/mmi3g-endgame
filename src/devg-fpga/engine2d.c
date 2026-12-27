#include "fpga.h"

#define FIXED(value) ((int)((value) * 65536.0f))
#define FIXED_MUL(a, b) ((int)(((long long)(a) * (b)) >> 16))
#define FIXED_ROUND(value) (((value) + 0x7fff) >> 16)

void fpga_2dengine_init(fpga_t *fpga)
{
    real_color_t *color = &fpga->engineColor;
    volatile engine_regs_t *engine = fpga->regs.engine;

    color->red = -1.0f;
    color->green = -1.0f;
    color->blue = -1.0f;
    color->alpha = -1.0f;
    fpga->queueSize = engine->queueFree;
}

void fpga_2dengine_set_dst_surface(fpga_ctx_t *ctx, unsigned addr, int stride, int height)
{
    unsigned cmds[5];
    unsigned *p = cmds;

    *p++ = 0xc0030006;
    *p++ = addr;
    *p++ = stride;
    *p++ = 0xc0020001;
    *p++ = height - 1;
    fpga_queue_send_commands(ctx, cmds, 5);
}

void fpga_2dengine_set_color(fpga_ctx_t *ctx, unsigned color)
{
    unsigned cmds[2];
    unsigned *p = cmds;

    *p++ = 0xc0020000;
    *p++ = color;
    fpga_queue_send_commands(ctx, cmds, 2);
}

void fpga_2dengine_set_clipping(fpga_ctx_t *ctx, int x1, int y1, int x2, int y2)
{
    unsigned cmds[5];
    unsigned *p = cmds;

    *p++ = 0xc0050002;
    *p++ = x1;
    *p++ = x2;
    *p++ = y1;
    *p++ = y2;
    fpga_queue_send_commands(ctx, cmds, 5);
}

void fpga_2dengine_draw_triangle(fpga_ctx_t *ctx, float x1, float y1, float x2, float y2, float x3, float y3)
{
    unsigned cmds[10];
    unsigned *p;
    float x, y;
    float dx12, dy12, dx13, dy13, dx23, dy23;
    float area;
    int fx1, fy1, fx2, fy2, fy3;
    int slopeLeft, slopeRight, slopeBottom;
    int left, right, bottom;
    int middle, flat;
    int startY, firstLine, middleY;

    if (y1 <= y2) {
        if (y2 > y3) {
            if (y1 > y3) {
                x = x1;
                y = y1;
                x1 = x3;
                y1 = y3;
                x3 = x2;
                y3 = y2;
                x2 = x;
                y2 = y;
            } else {
                x = x2;
                y = y2;
                x2 = x3;
                y2 = y3;
                x3 = x;
                y3 = y;
            }
        }
    } else if (y3 <= y2) {
        x = x1;
        y = y1;
        x1 = x3;
        y1 = y3;
        x3 = x;
        y3 = y;
    } else if (y3 <= y1) {
        x = x1;
        y = y1;
        x1 = x2;
        y1 = y2;
        x2 = x3;
        y2 = y3;
        x3 = x;
        y3 = y;
    } else {
        x = x1;
        y = y1;
        x1 = x2;
        y1 = y2;
        x2 = x;
        y2 = y;
    }

    fy1 = FIXED(y1);
    fy2 = FIXED(y2);
    fy3 = FIXED(y3);
    dy13 = y3 - y1;
    if (dy13 == 0.0f)
        return;
    fx1 = FIXED(x1);
    fx2 = FIXED(x2);
    dx13 = x3 - x1;
    dx12 = x2 - x1;
    dy12 = y2 - y1;
    dx23 = x3 - x2;
    dy23 = y3 - y2;
    area = dx13 * dy23 - dy13 * dx23;
    if (area == 0.0f)
        return;
    middle = area > 0.0f;
    if (dy12 == 0.0f)
        dy12 = 1.0f;
    if (middle) {
        slopeLeft = FIXED(dx13 / dy13);
        slopeRight = FIXED(dx12 / dy12);
    } else {
        slopeLeft = FIXED(dx12 / dy12);
        slopeRight = FIXED(dx13 / dy13);
    }
    startY = (FIXED_ROUND(fy1) << 16) + 0x8000;
    firstLine = startY >> 16;
    middleY = FIXED_ROUND(fy2);
    startY -= fy1;
    left = fx1 + FIXED_MUL(startY, slopeLeft);
    right = fx1 + FIXED_MUL(startY, slopeRight);
    if (dy23 == 0.0f) {
        flat = 1;
        slopeBottom = 0;
    } else {
        flat = 0;
        slopeBottom = FIXED(dx23 / dy23);
    }
    startY = (FIXED_ROUND(fy2) << 16) + 0x8000;
    startY -= fy2;
    bottom = fx2 + FIXED_MUL(startY, slopeBottom);
    p = cmds;
    *p++ = 0xc1000000 | middle << 16 | flat << 17;
    *p++ = left;
    *p++ = right;
    *p++ = bottom;
    *p++ = slopeLeft;
    *p++ = slopeRight;
    *p++ = slopeBottom;
    *p++ = fy2;
    *p++ = fy3;
    *p++ = middleY << 16 | (firstLine & 0xffff);
    fpga_queue_send_commands(ctx, cmds, 10);
}

void fpga_2dengine_draw_aa_line(fpga_ctx_t *ctx, float x1, float y1, float x2, float y2)
{
    unsigned cmds[3];
    int fx1, fy1, fx2, fy2;
    int dirX, dirY;
    int dx, dy;
    int slope;
    int start, offset, value, half;
    int count, fraction, steep;

    fx1 = FIXED(x1);
    fx2 = FIXED(x2);
    fy1 = FIXED(y1);
    fy2 = FIXED(y2);
    dx = fx2 - fx1;
    if (dx < 0) {
        dx = -dx;
        dirX = -1;
    } else {
        dirX = 1;
    }
    dy = fy2 - fy1;
    if (dy < 0) {
        dy = -dy;
        dirY = -1;
    } else {
        dirY = 1;
    }
    if (dy >= dx) {
        slope = 0;
        if (dy != 0)
            slope = (float)dx * 65536.0f / (float)dy;
        start = fy1;
        fy1 = (fy1 + 0x7fff) & 0xffff0000;
        fy2 = (fy2 + 0x7fff) & 0xffff0000;
        if (dirY == -1) {
            fy1 -= 0x10000;
            fy2 -= 0x10000;
        }
        value = fy1 - start;
        while (0)
            ;
        half = 0x8000;
        __asm__ ("" : "+r" (half));
        start = value + half;
        __asm__ ("" : "+r" (start) : "r" (half));
        offset = start;
        if (dirY != dirX)
            offset = -start;
        fx1 += FIXED_MUL(offset, slope);
        slope = (unsigned short)slope;
        count = (fy2 - fy1) >> 16;
        if (count < 0)
            count = -count;
        fy1 >>= 16;
        value = fx1 - 0x8000;
        fraction = (unsigned short)value;
        if (dirX == -1)
            fraction = (unsigned short)~fraction;
        fx1 = value >> 16;
        steep = 0;
        if (slope == 0 && dx != dy)
            dirX = 0;
    } else {
        slope = 0;
        if (dx != 0)
            slope = (float)dy * 65536.0f / (float)dx;
        start = fx1;
        fx1 = (fx1 + 0x7fff) & 0xffff0000;
        fx2 = (fx2 + 0x7fff) & 0xffff0000;
        if (dirX == -1) {
            fx1 -= 0x10000;
            fx2 -= 0x10000;
        }
        value = fx1 - start;
        offset = 0x8000;
        offset += value;
        if (dirY != dirX)
            offset = -offset;
        fy1 += FIXED_MUL(offset, slope);
        slope = (unsigned short)slope;
        count = (fx2 - fx1) >> 16;
        if (count < 0)
            count = -count;
        fx1 >>= 16;
        value = fy1 - 0x8000;
        fraction = (unsigned short)value;
        if (dirY == -1)
            fraction = (unsigned short)~fraction;
        fy1 = value >> 16;
        steep = 1;
        if (slope == 0 && dx != dy)
            dirY = 0;
    }
    cmds[0] = 0xc2000000 | (count & 0xffff) | steep << 16 | (dirX & 3) << 17 | (dirY & 3) << 19;
    cmds[1] = slope << 16 | fraction;
    cmds[2] = fy1 << 16 | (fx1 & 0xffff);
    fpga_queue_send_commands(ctx, cmds, 3);
}

void fpga_2dengine_update_color(rend_ctx_t *rend)
{
    fpga_t *fpga = rend->fpga;
    draw3d_ctx_t *draw = rend->draw;
    real_color_t *color = &fpga->engineColor;

    if (draw->color[0] == color->red && draw->color[1] == color->green && draw->color[2] == color->blue
        && draw->color[3] == color->alpha)
        return;
    fpga_2dengine_set_color(rend->ctx, color_real_to_packed(rend->surface->format, draw->color[0], draw->color[1],
                                                            draw->color[2], draw->color[3]));
    color->red = draw->color[0];
    color->green = draw->color[1];
    color->blue = draw->color[2];
    color->alpha = draw->color[3];
}
