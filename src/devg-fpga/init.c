#include <sys/neutrino.h>
#include "fpga.h"

#define PCI_CLASS_ANY 0xfd0000
#define MAP_PROT 0xb00
#define REG_MASK 0xff
#define IRQ_ENGINE 0x8
#define PULSE_VSYNC 'Z'
#define PULSE_ENGINE '['
#define DMAC_ADDR 0xfc808000
#define DMAC_SIZE 0x11000
#define DMAOR0 0x60
#define DMAOR1 0x10060

void fpga_fini(disp_adapter_t *adapter)
{
    fpga_t *fpga = adapter->fpga;
    fpga_ctx_t *ctx = adapter->ctx;

    if (fpga->regs.irq) {
        fpga->regs.irq->mask = REG_MASK;
        fpga->regs.irq->enable = 0;
    }
    if (fpga->interruptId != NOT_SET)
        InterruptDetach(fpga->interruptId);
    if (fpga->vsyncCoid != NOT_SET)
        ConnectDetach(fpga->vsyncCoid);
    if (fpga->engineCoid != NOT_SET)
        ConnectDetach(fpga->engineCoid);
    if (fpga->vsyncCoid != NOT_SET)
        ChannelDestroy(fpga->vsyncChid);
    if (fpga->engineCoid != NOT_SET)
        ChannelDestroy(fpga->engineChid);
    if (fpga->regs.base)
        disp_munmap_device_memory(fpga->regs.base, fpga->regmap.regsSize);
    if (fpga->regs.vram)
        disp_munmap_device_memory(fpga->regs.vram, fpga->regmap.vramSize);
    if (fpga->pciAttached)
        disp_pci_shutdown(adapter);
    if (ctx)
        free(ctx);
    if (fpga->dmaChannel != NOT_SET && fpga->cacheControl.fd != NOT_SET)
        cache_fini(&fpga->cacheControl);
    if (fpga->dmacRegs)
        disp_munmap_device_memory(fpga->dmacRegs, fpga->dmacSize);
    if (fpga->modes)
        free(fpga->modes);
    if (fpga->allocated)
        free(fpga);
    disp_unregister_adapter(adapter);
}

int fpga_init(disp_adapter_t *adapter, const char *options)
{
    fpga_t *fpga;
    fpga_ctx_t *ctx;
    unsigned long long base;
    char *regs;
    char *vram;
    int i;

    if (!adapter)
        return -1;
    if (!adapter->external) {
        fpga = calloc(1, sizeof(fpga_t));
        fpga->allocated = 1;
    } else {
        fpga = adapter->external;
        memset(fpga, 0, sizeof(fpga_t));
    }
    adapter->fpga = fpga;
    fpga->adapter = adapter;
    adapter->vsyncCount = &fpga->vsyncCount;

    ctx = calloc(1, sizeof(fpga_ctx_t));
    if (!ctx)
        goto fail;
    adapter->ctx = ctx;
    ctx->fpga = fpga;

    if (disp_register_adapter(adapter) == -1)
        goto fail;
    if (fpga_get_config_data(fpga, options) == -1)
        goto fail;
    if (fpga->modeCount == 0)
        fpga_configure_builtin_modes(fpga);
    if (fpga_regmap_init(&fpga->regmap) == -1) {
        fpga_printf(fpga, 0, "unable to initialize register mapping");
        goto fail;
    }
    if (fpga->dmaChannel != NOT_SET) {
        fpga->cacheControl.fd = NOT_SET;
        if (cache_init(0, &fpga->cacheControl, NULL) == -1)
            goto fail;
    }
    if (fpga->pciIndex >= 0)
        adapter->pciIndex = fpga->pciIndex;
    if (disp_pci_init(adapter, PCI_CLASS_ANY) == -1) {
        fpga->pciAttached = 0;
        goto fail;
    }
    fpga->pciAttached = 1;

    base = adapter->baseAddr0 & ~0xfULL;
    if (!base)
        goto fail;
    fpga->regsAddr = base + fpga->regmap.regsOffset;
    fpga->vramAddr = base + fpga->regmap.vramOffset;
    fpga->scratchAddr = fpga->regsAddr + fpga->regmap.scratch;

    regs = disp_mmap_device_memory(fpga->regmap.regsOffset + base, fpga->regmap.regsSize, MAP_PROT, 0);
    if (!regs)
        goto fail;
    if (fpga_read_pnp_config(fpga, regs) == -1) {
        fpga_printf(fpga, 0, "failed to read pnp configuration");
        goto fail;
    }
    adapter->vramSize = fpga->regmap.vramSize;
    vram = disp_mmap_device_memory(fpga->regmap.vramOffset + base, fpga->regmap.vramSize, MAP_PROT, 0);
    if (!vram)
        goto fail;
    fpga_regmap_set_pointers(&fpga->regs, &fpga->regmap, regs, vram);
    fpga_regmap_set_pointers(&ctx->regs, &fpga->regmap, regs, vram);

    fpga->vsyncChid = NOT_SET;
    fpga->engineChid = NOT_SET;
    fpga->vsyncCoid = NOT_SET;
    fpga->engineCoid = NOT_SET;
    fpga->interruptId = NOT_SET;
    if (fpga->irq == NOT_SET) {
        fpga_printf(fpga, 0, "IRQ is unassigned");
        goto fail;
    }
    if ((fpga->vsyncChid = ChannelCreate(0)) == -1)
        goto fail;
    if ((fpga->vsyncCoid = ConnectAttach(0, 0, fpga->vsyncChid, _NTO_SIDE_CHANNEL, 0)) == -1)
        goto fail;
    if ((fpga->engineChid = ChannelCreate(0)) == -1)
        goto fail;
    if ((fpga->engineCoid = ConnectAttach(0, 0, fpga->engineChid, _NTO_SIDE_CHANNEL, 0)) == -1)
        goto fail;
    if ((fpga->interruptId = InterruptAttach(fpga->irq, fpga_isr, fpga, sizeof(fpga_t),
                                             _NTO_INTR_FLAGS_TRK_MSK | _NTO_INTR_FLAGS_PROCESS | 1)) == -1) {
        fpga_printf(fpga, 0, "failed to attach interrupt");
        goto fail;
    }
    SIGEV_PULSE_INIT(&fpga->vsyncEvent, fpga->vsyncCoid, adapter->irqPriority, PULSE_VSYNC, 0);
    SIGEV_PULSE_INIT(&fpga->engineEvent, fpga->engineCoid, adapter->irqPriority, PULSE_ENGINE, 0);

    if (fpga->dmaChannel != NOT_SET) {
        unsigned short *dmaor;
        char *dmac;
        unsigned value;

        fpga->dmacSize = DMAC_SIZE;
        fpga->dmacAddr = DMAC_ADDR;
        dmac = disp_mmap_device_memory(fpga->dmacAddr, fpga->dmacSize, MAP_PROT, 0);
        fpga->dmacRegs = dmac;
        ctx->dmac = (void *)(dmac + fpga_dmac_get_reg_offset(fpga->dmaChannel));
        if (fpga->dmaChannel < 6)
            dmaor = (unsigned short *)(dmac + DMAOR0);
        else
            dmaor = (unsigned short *)(dmac + DMAOR1);
        value = *dmaor;
        if (!(value & 1))
            *dmaor = value | 1;
    }
    adapter->cachelineAlign = 16;
    for (i = 0; i < LAYER_COUNT; i++) {
        memset(&fpga->layers[i], 0, sizeof(layer_state_t));
        fpga->layers[i].alpha = 0xff;
    }
    if (fpga->blitter || fpga->engine2d) {
        volatile irq_regs_t *irq = fpga->regs.irq;
        volatile engine_regs_t *engine = fpga->regs.engine;
        irq->mask &= ~IRQ_ENGINE;
        irq->enable |= IRQ_ENGINE;
        engine->control = 0;
    }
    if (fpga->vcap)
        fpga_vcap_check_version(fpga);
    *fpga->regs.misc = 0;
    if (fpga->engine2d)
        fpga_2dengine_init(fpga);
    return 1;

fail:
    fpga_fini(adapter);
    return -1;
}
