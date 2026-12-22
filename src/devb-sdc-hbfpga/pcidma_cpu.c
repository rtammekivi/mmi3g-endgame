#include <errno.h>
#include <stdint.h>
#include <string.h>
#include <sys/mman.h>
#include <hw/inout.h>
#include "pcidma_priv.h"
#include "pcidma_cpu.h"

typedef struct {
    uint32_t pvr;
    uint32_t pvr_mask;
    uint32_t prr;
    uint32_t prr_mask;
    const pcidma_hw_t *(*setup)(void);
    const char *name;
} pcidma_cpu_t;

static const pcidma_cpu_t cpus[] = {
    { 0x04020600, 0xffffff00, 0x000, 0x00000000, NULL, "SH7750S" },
    { 0x04110000, 0xffffff00, 0x000, 0x00000000, NULL, "SH7751" },
    { 0x04050000, 0xffffff00, 0x100, 0xfffffff0, NULL, "SH7750R" },
    { 0x04050000, 0xffffff00, 0x110, 0xfffffff0, _pcidma_setup_7751, "SH7751R" },
    { 0x04050100, 0xffffff00, 0x500, 0xffffff00, NULL, "SH7760" },
    { 0x10200600, 0xffffff00, 0x900, 0xfffffff0, _pcidma_setup_7780, "SH7780 (1st cut)" },
    { 0x10200a00, 0xffffff00, 0x900, 0xffffff00, _pcidma_setup_7780, "SH7780" },
    { 0x10300000, 0xffffff00, 0x200, 0xfffffff0, _pcidma_setup_7785, "SH7785 (1st cut)" },
    { 0x10300400, 0xffffff00, 0x200, 0xffffff00, _pcidma_setup_7785, "SH7785 (2nd cut)" },
    { 0x10300000, 0xffff0000, 0x200, 0xffffff00, _pcidma_setup_7785, "SH7785" },
    { 0 },
};

const pcidma_hw_t *_pcidma_setup_cpu(void)
{
    uintptr_t base;
    uint32_t pvr;
    uint32_t prr;
    const pcidma_hw_t *hw;
    int i;

    base = mmap_device_io(24, 0xff000030ULL);
    if (base == MAP_DEVICE_FAILED) {
        PCIDMA_LOG(_SLOG_CRITICAL, "[pcidma] mmap(PVR) failed: %s", strerror(errno));
        return NULL;
    }
    pvr = in32(base);
    prr = in32(base + 20);
    munmap_device_io(base, 20);
    for (i = 0; cpus[i].name; i++) {
        if (cpus[i].pvr == (pvr & cpus[i].pvr_mask) && cpus[i].prr == (prr & cpus[i].prr_mask))
            break;
    }
    if (cpus[i].setup) {
        hw = cpus[i].setup();
        if (hw == NULL)
            PCIDMA_LOG(_SLOG_ERROR, "[pcidma] hardware (%s) initialization FAILED: %s", cpus[i].name,
                       strerror(errno));
        else
            PCIDMA_LOG(_SLOG_NOTICE, "[pcidma] hardware initialized: %s", cpus[i].name);
        return hw;
    }
    if (cpus[i].name == NULL)
        PCIDMA_LOG(_SLOG_ERROR, "[pcidma] unknown CPU; PVR.PRR=%08X.%08X", pvr, prr);
    else if (cpus[i].setup == NULL)
        PCIDMA_LOG(_SLOG_ERROR, "[pcidma] unsupported CPU: %s", cpus[i].name);
    errno = ENOTSUP;
    return NULL;
}
