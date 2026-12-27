#include "fpga.h"

#define DMA_BUFFER_SIZE 0x8000
#define DMA_BUFFER_PROT 0xb00
#define DMA_BUFFER_FLAGS 0x10000

typedef struct misc_funcs {
    void *init;
    void *fini;
    void *module_info;
    void *reservedc[7];
    void *get_2d_caps;
    void *get_corefuncs;
    void *get_contextfuncs;
    void *reserved34[2];
    void *attach_external;
    void *detach_external;
    void *recover;
    void *wait_idle;
} misc_funcs_t;

int ffb_get_2d_caps();
int ffb_get_corefuncs();
int ffb_get_contextfuncs();

int fpga_draw_init(disp_adapter_t *adapter);
void fpga_draw_fini(disp_adapter_t *adapter);
int fpga_misc_wait_idle(disp_adapter_t *adapter);
int fpga_attach_external(disp_adapter_t *adapter, aperture_t *apertures);
int fpga_detach_external(disp_adapter_t *adapter);
int fpga_recover(void);

int devg_get_miscfuncs(disp_adapter_t *adapter, misc_funcs_t *funcs, unsigned tabsize)
{
    DISP_ADD_FUNC(funcs, misc_funcs_t, init, fpga_draw_init, tabsize);
    DISP_ADD_FUNC(funcs, misc_funcs_t, fini, fpga_draw_fini, tabsize);
    DISP_ADD_FUNC(funcs, misc_funcs_t, module_info, fpga_module_info, tabsize);
    DISP_ADD_FUNC(funcs, misc_funcs_t, get_2d_caps, ffb_get_2d_caps, tabsize);
    DISP_ADD_FUNC(funcs, misc_funcs_t, get_corefuncs, ffb_get_corefuncs, tabsize);
    DISP_ADD_FUNC(funcs, misc_funcs_t, get_contextfuncs, ffb_get_contextfuncs, tabsize);
    DISP_ADD_FUNC(funcs, misc_funcs_t, attach_external, fpga_attach_external, tabsize);
    DISP_ADD_FUNC(funcs, misc_funcs_t, detach_external, fpga_detach_external, tabsize);
    DISP_ADD_FUNC(funcs, misc_funcs_t, recover, fpga_recover, tabsize);
    DISP_ADD_FUNC(funcs, misc_funcs_t, wait_idle, fpga_misc_wait_idle, tabsize);
    return 0;
}

int fpga_draw_init(disp_adapter_t *adapter)
{
    fpga_t *fpga = adapter->fpga;
    fpga_ctx_t *ctx = adapter->ctx;

    if (fpga->dmaChannel != NOT_SET) {
        ctx->dmaBuffer = disp_getmem(DMA_BUFFER_SIZE, DMA_BUFFER_PROT, DMA_BUFFER_FLAGS);
        if (!ctx->dmaBuffer)
            return -1;
        fpga->dmaBufferAddr = disp_phys_addr(ctx->dmaBuffer);
    }
    return 0;
}

void fpga_draw_fini(disp_adapter_t *adapter)
{
    fpga_t *fpga = adapter->fpga;
    fpga_ctx_t *ctx = adapter->ctx;

    if (fpga->dmaChannel != NOT_SET)
        disp_freemem(ctx->dmaBuffer, DMA_BUFFER_SIZE);
}

int fpga_misc_wait_idle(disp_adapter_t *adapter)
{
    fpga_t *fpga = adapter->fpga;

    if (fpga->busy)
        fpga_wait_idle_internal(adapter->ctx);
    return 0;
}

void fpga_module_info(disp_adapter_t *adapter, module_info_t *info)
{
    info->description = "fpga - Harman/Becker FPGA";
    info->major = 1;
    info->minor = 2;
    info->revision = 0;
    info->reserved3 = 0;
}

int fpga_attach_external(disp_adapter_t *adapter, aperture_t *apertures)
{
    fpga_t *fpga = adapter->external;
    fpga_ctx_t *ctx = calloc(1, sizeof(fpga_ctx_t));

    if (!ctx)
        return -1;
    ctx->external = 1;
    adapter->cachelineAlign = 16;
    adapter->ctx = ctx;
    adapter->fpga = fpga;
    ctx->adapter = adapter;
    ctx->fpga = fpga;
    fpga_regmap_set_pointers(&ctx->regs, &fpga->regmap, apertures[1].vaddr, apertures[0].vaddr);
    if (fpga->dmaChannel != NOT_SET) {
        char *base = apertures[2].vaddr;

        ctx->dmac = (void *)(base + fpga_dmac_get_reg_offset(fpga->dmaChannel));
        ctx->dmaBuffer = apertures[3].vaddr;
    }
    return 0;
}

int fpga_detach_external(disp_adapter_t *adapter)
{
    free(adapter->ctx);
    return 0;
}

int fpga_recover(void)
{
    return 0;
}
