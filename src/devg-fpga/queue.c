#include <time.h>
#include "fpga.h"

#define CMD_INTERRUPT 0x40000000
#define QUEUE_POLL_NS 500

void fpga_queue_send_commands(fpga_ctx_t *ctx, unsigned *cmds, unsigned count)
{
    fpga_t *fpga = ctx->fpga;
    volatile engine_regs_t *engine = ctx->regs.engine;
    volatile unsigned *queue = ctx->regs.queue;
    unsigned *cmd = cmds;
    unsigned *end = cmds + count;

    if (fpga->queueFree < count) {
        fpga->queueFree = engine->queueFree;
        if (fpga->queueFree < count) {
            fpga_wait_idle_internal(ctx);
            fpga->queueFree = engine->queueFree;
        }
    }
    while (cmd != end)
        *queue = *cmd++;
    fpga->queueFree -= count;
    ctx->fpga->busy = 1;
}

void fpga_queue_gen_interrupt(fpga_ctx_t *ctx)
{
    volatile engine_regs_t *engine = ctx->regs.engine;
    volatile unsigned *queue = ctx->regs.queue;

    while (engine->queueFree == 0)
        nanospin_ns(QUEUE_POLL_NS);
    *queue = CMD_INTERRUPT;
}
