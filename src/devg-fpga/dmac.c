#include "fpga.h"

#define CACHE_FLUSH_INLINE 0x80000000
#define CACHE_FLUSH_SNOOPED 0x20000000
#define SURFACE_DMA_SAFE 0x8000
#define DMA_LINE 32
#define DMA_BUFFER_SIZE 0x4000
#define DMA_SETUP 0x40505400
#define DMA_START 0x40505401
#define DMA_STATE_MASK 0x3
#define DMA_STATE_DONE 0x3
#define DMA_POLL_NS 500
#define MISC_DMA_DEST 2
#define MISC_DMA_COUNT 3
#define DMA_CHANNEL_COUNT 12

static const int channelOffsets[DMA_CHANNEL_COUNT] = {
    0x20,    0x30,    0x40,    0x50,    0x70,    0x80,
    0x10020, 0x10030, 0x10040, 0x10050, 0x10070, 0x10080,
};

static inline void cache_flush(struct cache_ctrl *cinfo, void *vaddr, unsigned long long paddr, size_t len)
{
    unsigned line, p;
    unsigned n;

    if (cinfo->cache_flags & CACHE_FLUSH_SNOOPED)
        return;
    if (cinfo->cache_flags & CACHE_FLUSH_INLINE) {
        line = cinfo->cache_line_size;
        p = (unsigned)vaddr & -line;
        for (n = ((unsigned)vaddr + len + line - p - 1) / line; n != 0; n--) {
            __asm__ __volatile__("ocbwb @%0" : : "r"(p) : "memory");
            p += line;
        }
    } else
        cinfo->cache_flush_rtn(cinfo, vaddr, paddr, len);
}

static inline int dmac_idle(volatile dmac_regs_t *dmac)
{
    unsigned state = dmac->control & DMA_STATE_MASK;

    return state == 0 || state == DMA_STATE_DONE;
}

static inline void dmac_copy(fpga_ctx_t *ctx, volatile dmac_regs_t *dmac, char *vaddr, unsigned paddr, unsigned offset,
                             char *buffer, int bytes, int height, int srcStride, int dstStride)
{
    volatile unsigned *misc;
    fpga_t *fpga;
    int blocks, size;
    unsigned total;

    fpga_wait_idle_internal(ctx);
    fpga = ctx->fpga;
    misc = ctx->regs.misc;
    blocks = bytes / DMA_LINE;
    size = bytes & ~(DMA_LINE - 1);
    total = size * height;
    if (blocks > 0 && size > 0 && vaddr) {
        if (!buffer && srcStride == dstStride && size == srcStride && fpga->regmap.scratchSize > total) {
            cache_flush(&fpga->cacheControl, vaddr, paddr, total);
            misc[MISC_DMA_DEST] = offset >> 2;
            misc[MISC_DMA_COUNT] = (total >> 2) - 1;
            dmac->source = paddr;
            dmac->dest = fpga->scratchAddr;
            dmac->count = total / DMA_LINE;
            dmac->control = DMA_SETUP;
            dmac->control = DMA_START;
        } else {
            char *buffers[2];
            unsigned addresses[2];
            int index = 0;

            buffers[0] = buffer;
            buffers[1] = buffer + DMA_BUFFER_SIZE;
            addresses[0] = fpga->dmaBufferAddr;
            addresses[1] = fpga->dmaBufferAddr + DMA_BUFFER_SIZE;
            while (height--) {
                if (buffer) {
                    memcpy(buffers[index], vaddr, size);
                    paddr = addresses[index];
                } else {
                    cache_flush(&fpga->cacheControl, vaddr, paddr, size);
                }
                while (!dmac_idle(dmac))
                    nanospin_ns(DMA_POLL_NS);
                while (misc[MISC_DMA_COUNT] & 1)
                    nanospin_ns(DMA_POLL_NS);
                misc[MISC_DMA_DEST] = offset >> 2;
                misc[MISC_DMA_COUNT] = size / 4 - 1;
                dmac->source = paddr;
                dmac->dest = fpga->scratchAddr;
                dmac->count = blocks;
                dmac->control = DMA_SETUP;
                dmac->control = DMA_START;
                vaddr += srcStride;
                paddr += srcStride;
                offset += dstStride;
                index = 1 - index;
            }
        }
        while (!dmac_idle(dmac))
            nanospin_ns(DMA_POLL_NS);
        while (misc[MISC_DMA_COUNT] & 1)
            nanospin_ns(DMA_POLL_NS);
    }
}

void fpga_dmac_transfer(draw_ctx_t *draw, disp_surface_t *src, disp_surface_t *dst, int sx, int sy, int dx, int dy,
                        int width, int height)
{
    fpga_ctx_t *ctx = draw->ctx;
    int bpp = FORMAT_BPP(src->format);
    int bytes = width * bpp;
    int srcStride = src->stride;
    int dstStride = dst->stride;
    volatile dmac_regs_t *dmac = ctx->dmac;

    if (bytes >= DMA_LINE) {
        unsigned offset = sy * srcStride + sx * bpp;
        unsigned paddr = (unsigned)src->paddr + offset;
        char *vaddr = src->vidptr + offset;
        unsigned dest = dy * dstStride + dx * bpp + dst->offset;
        int misalign = dest & (DMA_LINE - 1);
        char *buffer;

        if (src->flags & SURFACE_DMA_SAFE && misalign == (paddr & (DMA_LINE - 1)))
            buffer = NULL;
        else
            buffer = ctx->dmaBuffer;
        if (misalign) {
            int count = DMA_LINE - misalign;

            ffb_core_blit2(draw, src, dst, sx, sy, dx, dy, count / bpp, height);
            vaddr += count;
            paddr += count;
            dest += count;
            bytes -= count;
        }
        if (bytes >= DMA_LINE) {
            if (bytes)
                dmac_copy(ctx, dmac, vaddr, paddr, dest, buffer, bytes, height, srcStride, dstStride);
            bytes &= DMA_LINE - 1;
            if (!bytes)
                return;
            bytes /= bpp;
            sx += width - bytes;
            dx += width - bytes;
            width = bytes;
        }
    }
    ffb_core_blit2(draw, src, dst, sx, sy, dx, dy, width, height);
}

int fpga_dmac_get_reg_offset(int channel)
{
    if ((unsigned)channel < DMA_CHANNEL_COUNT)
        return channelOffsets[channel];
    return 0;
}
