#include "fpga.h"

#define CMD(op, words) (0x80000000 | (words) << 16 | (op))
#define CMD_SRC_SURFACE CMD(0x10, 2)
#define CMD_SRC_ALPHA_SURFACE CMD(0x11, 2)
#define CMD_DST_SURFACE CMD(0x12, 2)
#define CMD_DST_ALPHA_SURFACE CMD(0x13, 2)
#define CMD_SRC_STRIDE CMD(0x14, 2)
#define CMD_DST_STRIDE CMD(0x15, 2)
#define CMD_COPY CMD(0x16, 4)
#define CMD_FILL CMD(0x17, 4)
#define CMD_COLOR CMD(0x19, 3)
#define CMD_FACTOR CMD(0x1b, 2)

#define ROP_FILL 0x810000ef
#define ROP_COPY 0x810000ec
#define ROP_BLEND 0x81000000

#define PACK(lo, hi) ((lo) | (hi) << 16)

void fpga_blitter_set_dst_surface(fpga_ctx_t *ctx, unsigned addr, unsigned stride)
{
    unsigned cmd[4];
    unsigned *p = cmd;

    *p++ = CMD_DST_SURFACE;
    *p++ = addr;
    *p++ = CMD_DST_STRIDE;
    *p++ = stride;
    fpga_queue_send_commands(ctx, cmd, 4);
}

void fpga_blitter_set_dst_alpha_surface(fpga_ctx_t *ctx, unsigned addr, unsigned stride)
{
    unsigned cmd[4];
    unsigned *p = cmd;

    *p++ = CMD_DST_ALPHA_SURFACE;
    *p++ = addr;
    *p++ = CMD_DST_STRIDE;
    *p++ = stride;
    fpga_queue_send_commands(ctx, cmd, 4);
}

void fpga_blitter_set_src_surface(fpga_ctx_t *ctx, unsigned addr, unsigned stride)
{
    unsigned cmd[4];
    unsigned *p = cmd;

    *p++ = CMD_SRC_SURFACE;
    *p++ = addr;
    *p++ = CMD_SRC_STRIDE;
    *p++ = stride;
    fpga_queue_send_commands(ctx, cmd, 4);
}

void fpga_blitter_set_src_alpha_surface(fpga_ctx_t *ctx, unsigned addr, unsigned stride)
{
    unsigned cmd[4];
    unsigned *p = cmd;

    *p++ = CMD_SRC_ALPHA_SURFACE;
    *p++ = addr;
    *p++ = CMD_SRC_STRIDE;
    *p++ = stride;
    fpga_queue_send_commands(ctx, cmd, 4);
}

void fpga_blitter_set_color(fpga_ctx_t *ctx, unsigned color, unsigned alpha)
{
    unsigned cmd[3];
    unsigned *p = cmd;

    *p++ = CMD_COLOR;
    *p++ = color;
    *p++ = alpha;
    fpga_queue_send_commands(ctx, cmd, 3);
}

void fpga_blitter_set_factor(fpga_ctx_t *ctx, unsigned factor)
{
    unsigned cmd[2];
    unsigned *p = cmd;

    *p++ = CMD_FACTOR;
    *p++ = factor;
    fpga_queue_send_commands(ctx, cmd, 2);
}

void fpga_blitter_fill(fpga_ctx_t *ctx, unsigned color, unsigned x, unsigned y, unsigned width, unsigned height, unsigned flags)
{
    unsigned cmd[5];
    unsigned *p = cmd;

    *p++ = CMD_FILL;
    *p++ = PACK(x, y);
    *p++ = PACK(width, height);
    *p++ = color;
    *p++ = ROP_FILL | flags;
    fpga_queue_send_commands(ctx, cmd, 5);
}

void fpga_blitter_copy(fpga_ctx_t *ctx, unsigned sx, unsigned sy, unsigned width, unsigned height, unsigned dx, unsigned dy,
                       unsigned flags)
{
    unsigned cmd[5];
    unsigned *p = cmd;

    *p++ = CMD_COPY;
    *p++ = PACK(sx, sy);
    *p++ = PACK(dx, dy);
    *p++ = PACK(width, height);
    *p++ = ROP_COPY | flags;
    fpga_queue_send_commands(ctx, cmd, 5);
}

void fpga_blitter_blend(fpga_ctx_t *ctx, unsigned sx, unsigned sy, unsigned width, unsigned height, unsigned dx, unsigned dy,
                        unsigned flags)
{
    unsigned cmd[5];
    unsigned *p = cmd;

    *p++ = CMD_COPY;
    *p++ = PACK(sx, sy);
    *p++ = PACK(dx, dy);
    *p++ = PACK(width, height);
    *p++ = ROP_BLEND | flags;
    fpga_queue_send_commands(ctx, cmd, 5);
}
