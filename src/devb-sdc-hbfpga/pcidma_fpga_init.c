#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <hw/pci.h>
#include "pcidma_priv.h"
#include "pcidma_fpga.h"
#include "fmod.h"

typedef struct __attribute__((packed)) {
    struct pci_dev_info dev;
    uint32_t rsvd[8];
} fpga_info_t;

static int pci_handle = -1;

static char hwname[128];

static pcidma_hw_t hw = { hwname, 0, _pcidma_fpga_alloc, NULL };

static void *map_bar(unsigned flags, int vendor, int device, unsigned bar, uint32_t offset, uint32_t len,
                     fpga_info_t *info)
{
    void *hdl;
    void *p;

    if (pci_handle < 0 && (pci_handle = pci_attach(0)) < 0) {
        PCIDMA_LOG(_SLOG_ERROR, "[pcidma] pci_attach failed: %s", strerror(errno));
        return NULL;
    }
    memset(info, 0, sizeof(*info));
    info->dev.VendorId = vendor;
    info->dev.DeviceId = device;
    hdl = pci_attach_device(NULL, flags | PCI_INIT_ALL | PCI_INIT_ROM, 0, &info->dev);
    if (hdl == NULL) {
        PCIDMA_LOG(_SLOG_ERROR, "[pcidma] could not attach PCI device %04X:%04X: %s", info->dev.VendorId,
                   info->dev.DeviceId, strerror(errno));
        return NULL;
    }
    if (bar > 5 || info->dev.BaseAddressSize[bar] == 0) {
        PCIDMA_LOG(_SLOG_ERROR, "[pcidma] bar #%d %s", bar, bar > 5 ? "invalid" : "unmapped");
        errno = EINVAL;
        return NULL;
    }
    p = mmap_device_memory(0, len, PROT_READ | PROT_WRITE | PROT_NOCACHE, 0, info->dev.CpuBaseAddress[bar] + offset);
    if (p == MAP_FAILED) {
        PCIDMA_LOG(_SLOG_ERROR, "[pcidma] mmap failed: %s", strerror(errno));
        pci_detach_device(hdl);
        return NULL;
    }
    return p;
}

static int init(int vendor, int device, int bar, uint32_t offset)
{
    char modver[80];
    fpga_info_t info;
    uint32_t rst;
    int n;
    int i;

    if (_pcidma_fpga_regs != NULL)
        return EBUSY;
    _pcidma_fpga_regs =
        map_bar(PCI_MASTER_ENABLE | PCI_SEARCH_VENDEV | PCI_SHARE, vendor, device, bar, offset, 0x800, &info);
    if (_pcidma_fpga_regs == NULL)
        return errno;
    if (bar != 0 || info.dev.BaseAddressSize[1] != 0) {
        PCIDMA_LOG(_SLOG_ERROR, "[pcidma] unsupported configuration/FPGA");
        return EINVAL;
    }
    if (fmod_check(&_pcidma_fpga_regs[3], fmod_KNOWN_VERSIONS, "PCIDMA_TEST_MODVER", modver, sizeof(modver)) == NULL)
        return ENOTSUP;
    n = _pcidma_fpga_regs[2] & 31;
    if (n == 0 || n > 16) {
        PCIDMA_LOG(_SLOG_ERROR, "[pcidma] unexpected #of channels (%d, FPGA %s)", n, modver);
        return ENOTSUP;
    }
    for (i = 0; i < n; i++) {
        _pcidma_fpga_chans[i].regs = (volatile chan_regs_t *)(_pcidma_fpga_regs + 0x100) + i;
        _pcidma_fpga_chans[i].hdr.irq = _pcidma_fpga_chans[i].regs->irq;
        _pcidma_fpga_chans[i].wboff = -info.dev.CpuBaseAddress[0];
        _pcidma_fpga_chans[i].pcioff = -info.dev.CpuBmstrTranslation;
    }
    hw.nchan = n;
    snprintf(hwname, sizeof(hwname), "H/B FPGA DMA Controller, %s", modver);
    rst = _pcidma_fpga_regs[0];
    if (rst & 1) {
        _pcidma_fpga_regs[0] = rst & ~1;
        if (_pcidma_fpga_regs[0] & 1) {
            PCIDMA_LOG(_SLOG_ERROR, "[pcidma] RESET bit stuck");
            return EIO;
        }
    }
    PCIDMA_LOG(_SLOG_NOTICE, "[pcidma] FPGA (%d channels, %s) initialized; reset was %#x", n, modver, rst);
    return 0;
}

const pcidma_hw_t *_pcidma_setup_fpga(int vendor, int device, int bar, uint32_t offset)
{
    int err;

    if ((err = init(vendor, device, bar, offset)) == 0)
        return &hw;
    errno = err;
    return NULL;
}
