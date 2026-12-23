#include <errno.h>
#include <hw/pci.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include "log.h"
#include "module.h"
#include "sdc_hw.h"

typedef struct {
    struct pci_dev_info dev;
    uint32_t reserved[8];
} pci_info_t;

int sdc_init(sdc_ext_t *ext)
{
    pci_info_t info;
    const module_known_t *known;
    sdc_regs_t *regs;
    uint64_t base;
    uint64_t offset;
    uint64_t pa;
    void *hdl;
    const options_t *opt = &options;
    int r = 0;

    if (ext != NULL)
        ;
    else {
        LOG_ERROR("%s: NULL pointer argument", __FUNCTION__);
        abort();
    }
    if (opt->vendor == -1 || opt->device == -1 || opt->id == -1 || opt->irq == -1) {
        LOG_ERROR("%s: missing command line parameters", __FUNCTION__);
        return ENODEV;
    }
    if (pci_attach(0) == -1) {
        LOG_ERROR("%s: could not attach to PCI", __FUNCTION__);
        return errno;
    }
    memset(&info, 0, sizeof(info));
    info.dev.VendorId = opt->vendor;
    info.dev.DeviceId = opt->device;
    hdl = pci_attach_device(NULL, 0xfd0023, 0, &info.dev);
    if (hdl == NULL) {
        LOG_ERROR("%s: could not locate adapter %04X:%04X\n", __FUNCTION__, info.dev.VendorId, info.dev.DeviceId);
        return ENODEV;
    }
    base = info.dev.CpuBaseAddress[opt->index];
    offset = opt->id;
    pa = base + offset;
    regs = mmap_device_memory(NULL, sdcRegsSize(), PROT_READ | PROT_WRITE | PROT_NOCACHE, 0, pa);
    if (regs == MAP_FAILED) {
        LOG_ERROR("%s: mmap_device_memory for physical address 0xb8000 failed", __FUNCTION__);
        return errno;
    }
    ext->regs = regs;
    ext->regs_pa = pa;
    ext->dma = NULL;
    if (opt->dma_channel != -1) {
        if (opt->dma_channel <= 255) {
            if (pciDma_init(0x89804e22, opt->level) != 0) {
                LOG_ERROR("%s: libpcidma could not be initialized [%d]", __FUNCTION__, errno);
                return errno;
            }
        } else if (opt->dma_channel <= 511) {
            if (pciDma_init_fpga(0x89804e22, options.level, opt->vendor, opt->device, opt->index, opt->dma_offset) !=
                0) {
                LOG_ERROR("%s: libpcidma could not be initialized [%d]", __FUNCTION__, errno);
                return errno;
            }
        } else {
            LOG_ERROR("%s: DMA channel number invalid", __FUNCTION__);
            return EINVAL;
        }
    }
    LOG(5, _SLOG_DEBUG2, "%s: SDC Controller Address = 0x%08X\n", __FUNCTION__, regs);
    LOG(0, _SLOG_INFO, "%s: FPGA %s", __FUNCTION__, sdcVersion(regs));
    known = module_find((volatile uint32_t *)regs, 2, 1);
    if (known == NULL) {
        LOG_ERROR("%s: !!! FPGA module is unknown", __FUNCTION__);
        return ENOTSUP;
    }
    switch (known->status) {
    case 0:
        break;
    case 1:
        LOG(0, _SLOG_WARNING, "%s: !!! FPGA module is deprecated", __FUNCTION__);
        break;
    case 2:
        LOG(0, _SLOG_WARNING, "%s: !!! FPGA module is problematic", __FUNCTION__);
        break;
    case 3:
        LOG_ERROR("%s: !!! FPGA module is buggy", __FUNCTION__);
        return ENOTSUP;
    default:
        LOG_ERROR("%s: !!! FPGA module information is wrong", __FUNCTION__);
        return ENOTSUP;
    }
    ext->multi_write = known->multi_write;
    if ((r = sdcInitHw(regs)) != 0)
        return r;
    ext->dma_size = sdcGetDmaWindowSize(ext->regs);
    if (ext->dma_size != 0) {
        ext->dma_pa = ext->regs_pa + 0x8000;
        ext->dma_va = mmap_device_memory(NULL, ext->dma_size, PROT_READ | PROT_WRITE | PROT_NOCACHE, 0, ext->dma_pa);
        if (ext->dma_va == MAP_FAILED) {
            LOG_ERROR("%s: mmap_device_memory for physical address 0x%x failed", __FUNCTION__, ext->dma_pa);
            return errno;
        }
    } else {
        ext->dma_pa = ext->regs_pa;
        ext->dma_va = (void *)ext->regs;
    }
    LOG(0, _SLOG_INFO, "%s: CSR: va:0x%p pa:0x%x", __FUNCTION__, ext->regs, ext->regs_pa);
    LOG(0, _SLOG_INFO, "%s: DMA: va:0x%p pa:0x%x size:0x%x", __FUNCTION__, ext->dma_va, ext->dma_pa, ext->dma_size);
    return r;
}
