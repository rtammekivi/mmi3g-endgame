#include <errno.h>
#include <pthread.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/neutrino.h>
#include <sys/siginfo.h>
#include "device.h"
#include "hblog.h"
#include "sysregs.h"

#define CORE_BASE 0xff000000ULL
#define DMAC0_BASE 0xfc808000ULL
#define DMAC1_BASE_7780 0xfc818000ULL
#define DMAC1_BASE_7785 0xfcc08000ULL
#define BSC_BASE 0xff801000ULL
#define PCIECR_BASE 0xfe000000ULL
#define MIM_BASE 0xfe800000ULL
#define INT2B_BASE 0xffd40000ULL

#define MAP_SIZE 0x1000
#define MAP_PROT (PROT_READ | PROT_WRITE | PROT_NOCACHE)

#define DMAOR_DME 0x0001
#define DMAOR_AE 0x0004
#define CHCR_DE 0x00000001
#define CHCR_TS 0x00100018

#define IRQ_DMAE_7780 0x2016
#define IRQ_DMAE0_7785 0x2017
#define IRQ_DMAE1_7785 0x202a

#define SPIN_NS 1000

typedef enum { CPU_7780 = 3, CPU_7785 = 4 } cpu_type_t;

typedef struct {
    uint32_t pvr;
    uint32_t pvr_mask;
    uint32_t prr;
    uint32_t prr_mask;
    cpu_type_t type;
    int cut;
    int channels;
    const char *name;
    const char *revision;
} cpu_info_t;

typedef struct {
    volatile uint32_t *regs;
    uint32_t sar;
    uint32_t dar;
    uint32_t tcr;
    uint32_t chcr;
    uint32_t error;
} dma_channel_t;

static struct {
    uintptr_t dmac0;
    uintptr_t dmac1;
    uintptr_t bsc;
    uintptr_t pciecr;
    uintptr_t mim;
    uintptr_t int2b;
    volatile uint16_t *dmaor0_reg;
    volatile uint16_t *dmaor1_reg;
    volatile uint32_t *bsc_reg;
    volatile uint32_t *pciecr_reg;
    volatile uint32_t *mim_reg;
    volatile uint32_t *int2b_reg;
    int nchannels;
    dma_channel_t *channels;
    volatile uint16_t dmaor0;
    volatile uint16_t dmaor1;
    uint32_t bsc_value;
    uint32_t pciecr_value;
    uint32_t mim_value;
    uint32_t int2b_value;
    const cpu_info_t *cpu;
    struct sigevent event;
} dma;

static const cpu_info_t cpus[] = {
    { 0x10300700, 0xffffff00, 0x200, 0xffffff00, CPU_7785, 3, 12, "SH4A - 7785", "3rd cut or higher" },
    { 0x10300400, 0xffffff00, 0x200, 0xffffff00, CPU_7785, 2, 12, "SH4A - 7785", "2nd cut" },
    { 0x10300000, 0xffffff00, 0x200, 0xfffffff0, CPU_7785, 1, 12, "SH4A - 7785", "1st cut" },
    { 0x10200a00, 0xffffff00, 0x900, 0xffffff00, CPU_7780, 2, 12, "SH4A - 7780", "2nd cut or higher" },
    { 0x10200600, 0xffffff00, 0x900, 0xfffffff0, CPU_7780, 1, 12, "SH4A - 7780", "1st cut" },
    { 0 },
};

static const struct sigevent *dma_error_isr(void *area, int id);

static inline const cpu_info_t *detect_cpu(void)
{
    uintptr_t base;
    uint32_t pvr;
    uint32_t prr;
    const cpu_info_t *cpu = NULL;
    const cpu_info_t *p;
    int i;

    base = (uintptr_t)mmap_device_memory(NULL, MAP_SIZE, MAP_PROT, 0, CORE_BASE);
    if (base != -1) {
        pvr = *(volatile uint32_t *)(base + 0x30);
        prr = *(volatile uint32_t *)(base + 0x44);
        if (munmap_device_memory((void *)base, MAP_SIZE) == -1)
            hb_error("Unmap pvr area failed %d (%s)", errno, strerror(errno));
        for (i = 0; cpus[i].pvr != 0; i++) {
            if ((pvr & cpus[i].pvr_mask) == (cpus[i].pvr & cpus[i].pvr_mask) &&
                (prr & cpus[i].prr_mask) == (cpus[i].prr & cpus[i].prr_mask)) {
                cpu = &cpus[i];
                if (verbose > 0)
                    hb_error("CPU %s %s detected", cpu->name, cpu->revision);
                break;
            }
        }
        if (cpu == NULL)
            hb_error("CPU recognition failed");
    } else {
        hb_error("Mapping of pvr register area failed");
    }
    return cpu;
}

void *dma_error_thread(void *arg)
{
    int id0 = -1;
    int id1 = -1;
    int irq0 = -1;
    int irq1 = -1;
    unsigned ms;
    uintptr_t base;
    int i;
    int ok;
    int running;
    int offset;

    if (dma_delay > 0) {
        ms = dma_delay;
        while ((ms = delay(ms)) != 0)
            ;
    }
    dma.cpu = detect_cpu();
    if (dma.cpu == NULL) {
        hb_error("DMA error detection not possible, unsupported CPU");
        return NULL;
    }
    dma.dmac0 = -1;
    dma.dmac1 = -1;
    dma.bsc = -1;
    dma.pciecr = -1;
    dma.mim = -1;
    dma.int2b = -1;
    dma.dmaor0_reg = NULL;
    dma.dmaor1_reg = NULL;
    dma.bsc_reg = NULL;
    dma.pciecr_reg = NULL;
    dma.mim_reg = NULL;
    dma.int2b_reg = NULL;
    ok = 1;
    if (dma.cpu->type == CPU_7780) {
        dma.dmac0 = (uintptr_t)mmap_device_memory(NULL, MAP_SIZE, MAP_PROT, 0, DMAC0_BASE);
        if (dma.dmac0 == -1) {
            ok = 0;
            hb_error("Unmap dma controller group 0 area failed %d (%s)", errno, strerror(errno));
        }
        dma.dmac1 = (uintptr_t)mmap_device_memory(NULL, MAP_SIZE, MAP_PROT, 0, DMAC1_BASE_7780);
        if (dma.dmac1 == -1) {
            ok = 0;
            hb_error("Mapping of dma controller group 1 register area failed");
        }
        dma.bsc = (uintptr_t)mmap_device_memory(NULL, MAP_SIZE, MAP_PROT, 0, BSC_BASE);
        if (dma.bsc == -1) {
            ok = 0;
            hb_error("Mapping of bus controller register area failed");
        }
        dma.pciecr = (uintptr_t)mmap_device_memory(NULL, MAP_SIZE, MAP_PROT, 0, PCIECR_BASE);
        if (dma.pciecr == -1) {
            ok = 0;
            hb_error("Mapping of pciecr register area failed");
        }
        dma.mim = (uintptr_t)mmap_device_memory(NULL, MAP_SIZE, MAP_PROT, 0, MIM_BASE);
        if (dma.mim == -1) {
            ok = 0;
            hb_error("Mapping of mim register area failed");
        }
        dma.int2b = (uintptr_t)mmap_device_memory(NULL, MAP_SIZE, MAP_PROT, 0, INT2B_BASE);
        if (dma.int2b == -1) {
            ok = 0;
            hb_error("Mapping of int controller register area failed");
        }
    } else if (dma.cpu->type == CPU_7785) {
        dma.dmac0 = (uintptr_t)mmap_device_memory(NULL, MAP_SIZE, MAP_PROT, 0, DMAC0_BASE);
        if (dma.dmac0 == -1) {
            ok = 0;
            hb_error("Unmap dma controller group 0 area failed %d (%s)", errno, strerror(errno));
        }
        dma.dmac1 = (uintptr_t)mmap_device_memory(NULL, MAP_SIZE, MAP_PROT, 0, DMAC1_BASE_7785);
        if (dma.dmac1 == -1) {
            ok = 0;
            hb_error("Mapping of dma controller group 1 register area failed");
        }
        dma.bsc = (uintptr_t)mmap_device_memory(NULL, MAP_SIZE, MAP_PROT, 0, BSC_BASE);
        if (dma.bsc == -1) {
            ok = 0;
            hb_error("Mapping of bus controller register area failed");
        }
        dma.pciecr = (uintptr_t)mmap_device_memory(NULL, MAP_SIZE, MAP_PROT, 0, PCIECR_BASE);
        if (dma.pciecr == -1) {
            ok = 0;
            hb_error("Mapping of pciecr register area failed");
        }
        dma.mim = (uintptr_t)mmap_device_memory(NULL, MAP_SIZE, MAP_PROT, 0, MIM_BASE);
        if (dma.mim == -1) {
            ok = 0;
            hb_error("Mapping of mim register area failed");
        }
        dma.int2b = (uintptr_t)mmap_device_memory(NULL, MAP_SIZE, MAP_PROT, 0, INT2B_BASE);
        if (dma.int2b == -1) {
            ok = 0;
            hb_error("Mapping of int controller register area failed");
        }
    } else {
        ok = 0;
        hb_error("CPU type not supported");
    }
    if (ok) {
        if (dma.cpu->type == CPU_7780) {
            irq0 = IRQ_DMAE_7780;
            dma.pciecr_reg = (volatile uint32_t *)(dma.pciecr + 8);
            dma.nchannels = dma.cpu->channels;
            dma.bsc_reg = (volatile uint32_t *)dma.bsc;
            dma.mim_reg = (volatile uint32_t *)(dma.mim + 8);
            dma.int2b_reg = (volatile uint32_t *)(dma.int2b + 0x4c);
            dma.dmaor0_reg = (volatile uint16_t *)(dma.dmac0 + 0x60);
            dma.dmaor1_reg = (volatile uint16_t *)(dma.dmac1 + 0x60);
            dma.channels = calloc(dma.nchannels, sizeof(*dma.channels));
            if (dma.channels == NULL) {
                ok = 0;
                hb_error("No memory for regs structure");
            } else {
                base = dma.dmac0;
                offset = 0x20;
                for (i = 0; i < dma.nchannels; i++) {
                    dma.channels[i].regs = (volatile uint32_t *)(base + offset);
                    switch (i) {
                    case 5:
                        base = dma.dmac1;
                        offset = 0x20;
                        break;
                    case 3:
                    case 9:
                        offset += 0x20;
                        break;
                    default:
                        offset += 0x10;
                        break;
                    }
                }
            }
        } else if (dma.cpu->type == CPU_7785) {
            irq0 = IRQ_DMAE0_7785;
            irq1 = IRQ_DMAE1_7785;
            dma.pciecr_reg = (volatile uint32_t *)(dma.pciecr + 8);
            dma.nchannels = dma.cpu->channels;
            dma.bsc_reg = (volatile uint32_t *)dma.bsc;
            dma.mim_reg = (volatile uint32_t *)(dma.mim + 8);
            dma.int2b_reg = (volatile uint32_t *)(dma.int2b + 0x48);
            dma.dmaor0_reg = (volatile uint16_t *)(dma.dmac0 + 0x60);
            dma.dmaor1_reg = (volatile uint16_t *)(dma.dmac1 + 0x60);
            dma.channels = calloc(dma.nchannels, sizeof(*dma.channels));
            if (dma.channels == NULL) {
                ok = 0;
                hb_error("No memory for regs structure");
            } else {
                base = dma.dmac0;
                offset = 0x20;
                for (i = 0; i < dma.nchannels; i++) {
                    dma.channels[i].regs = (volatile uint32_t *)(base + offset);
                    switch (i) {
                    case 5:
                        base = dma.dmac1;
                        offset = 0x20;
                        break;
                    case 3:
                    case 9:
                        offset += 0x20;
                        break;
                    default:
                        offset += 0x10;
                        break;
                    }
                }
            }
        } else {
            hb_error("cpu architecture not supported !");
        }
    }
    if (ok) {
        SIGEV_INTR_INIT(&dma.event);
        dma.dmaor0 = *dma.dmaor0_reg;
        dma.dmaor0 |= DMAOR_DME;
        *dma.dmaor0_reg = dma.dmaor0;
        dma.dmaor1 = *dma.dmaor1_reg;
        dma.dmaor1 |= DMAOR_DME;
        *dma.dmaor1_reg = dma.dmaor1;
        if (dma.cpu->type == CPU_7785) {
            id0 = InterruptAttach(irq0, dma_error_isr, &dma, 0, _NTO_INTR_FLAGS_TRK_MSK);
            id1 = InterruptAttach(irq1, dma_error_isr, &dma, 0, _NTO_INTR_FLAGS_TRK_MSK);
        } else if (dma.cpu->type == CPU_7780) {
            id0 = InterruptAttach(irq0, dma_error_isr, &dma, 0, _NTO_INTR_FLAGS_TRK_MSK);
            if (id0 == -1)
                hb_error("InterruptAttach failed %d (%s)", errno, strerror(errno));
        } else {
            hb_error("interrupt attach not possible - unknown cpu type ) ");
        }
        if (verbose > 2) {
            hb_error("Attached to interrupt 0x%04X (required for DMA error analysis )", irq0);
            if (dma.cpu->type == CPU_7785)
                hb_error("Attached to interrupt 0x%04X (required for DMA error analysis )", irq1);
        }
        running = 1;
        while (running) {
            if (InterruptWait(0, NULL) == -1) {
                hb_error("InterruptWait failed %d (%s)", errno, strerror(errno));
                running = 0;
            } else {
                hb_error("Got interrupt (DMA error)! Dumping DMA engine registers");
                hb_error("DMAOR0 = 0x%04x DMAOR1 = 0x%04x", dma.dmaor0, dma.dmaor1);
                if (dma.dmaor0 & DMAOR_AE)
                    hb_error("DMA error detected in group 0!!!");
                if (dma.dmaor1 & DMAOR_AE)
                    hb_error("DMA error detected in group 1!!!");
                for (i = 0; i < dma.nchannels; i++)
                    hb_error("DMA%2d: src=0x%08x (%s) dst=0x%08x (%s) cnt=0x%08x (%s) cntl=0x%08x", i,
                             dma.channels[i].sar, (dma.channels[i].error & 1) == 0 ? " OK " : "FAIL",
                             dma.channels[i].dar, (dma.channels[i].error & 2) == 0 ? " OK " : "FAIL",
                             dma.channels[i].tcr, (dma.channels[i].error & 4) == 0 ? " OK " : "FAIL",
                             dma.channels[i].chcr);
            }
        }
        if (dma.cpu->type == CPU_7785) {
            if (InterruptDetach(id0) != 0)
                InterruptDetach(id1);
        } else {
            if (InterruptDetach(id0) == -1)
                hb_error("InterruptDetach failed %d (%s)", errno, strerror(errno));
        }
    }
    if (dma.int2b != -1) {
        if (munmap_device_memory((void *)dma.int2b, MAP_SIZE) == -1)
            hb_error("Unmap intc2b3 area failed %d (%s)", errno, strerror(errno));
    }
    if (dma.mim != -1) {
        if (munmap_device_memory((void *)dma.mim, MAP_SIZE) == -1)
            hb_error("Unmap mim area failed %d (%s)", errno, strerror(errno));
    }
    if (dma.pciecr != -1) {
        if (munmap_device_memory((void *)dma.pciecr, MAP_SIZE) == -1)
            hb_error("Unmap pciecr area failed %d (%s)", errno, strerror(errno));
    }
    if (dma.bsc != -1) {
        if (munmap_device_memory((void *)dma.bsc, MAP_SIZE) == -1)
            hb_error("Unmap bcr area failed %d (%s)", errno, strerror(errno));
    }
    if (dma.dmac1 != -1) {
        if (munmap_device_memory((void *)dma.dmac1, MAP_SIZE) == -1)
            hb_error("Unmap dma controller group 1 area failed %d (%s)", errno, strerror(errno));
    }
    if (dma.dmac0 != -1) {
        if (munmap_device_memory((void *)dma.dmac0, MAP_SIZE) == -1)
            hb_error("Unmap dma controller group 0 area failed %d (%s)", errno, strerror(errno));
    }
    return NULL;
}

static const struct sigevent *dma_error_isr(void *area, int id)
{
    int i;
    uint32_t mask;

    if (dma.cpu->type != CPU_7780 && dma.cpu->type != CPU_7785)
        return NULL;
    dma.dmaor0 = *dma.dmaor0_reg;
    dma.dmaor1 = *dma.dmaor1_reg;
    *dma.dmaor0_reg = dma.dmaor0 & ~DMAOR_AE;
    *dma.dmaor1_reg = dma.dmaor1 & ~DMAOR_AE;
    for (i = 0; i < dma.nchannels; i++) {
        dma.channels[i].sar = dma.channels[i].regs[0];
        dma.channels[i].dar = dma.channels[i].regs[1];
        dma.channels[i].tcr = dma.channels[i].regs[2];
        dma.channels[i].chcr = dma.channels[i].regs[3];
    }
    dma.bsc_value = *dma.bsc_reg;
    dma.pciecr_value = *dma.pciecr_reg;
    dma.mim_value = *dma.mim_reg;
    dma.int2b_value = *dma.int2b_reg;
    nanospin_ns(SPIN_NS);
    for (i = 0; i < dma.nchannels; i++) {
        mask = 0xffffffff;
        switch (dma.channels[i].chcr & CHCR_TS) {
        case 0x00000000:
            mask = 0;
            break;
        case 0x00000008:
            mask = 1;
            break;
        case 0x00000010:
            mask = 3;
            break;
        case 0x00000018:
            mask = 15;
            break;
        case 0x00100000:
            mask = 31;
            break;
        }
        dma.channels[i].error = dma.channels[i].sar & mask;
        if (dma.channels[i].error)
            dma.channels[i].error = 1;
        if (dma.channels[i].dar & mask)
            dma.channels[i].error |= 2;
        if (dma.channels[i].tcr & mask)
            dma.channels[i].error |= 4;
        if (dma.channels[i].error != 0)
            dma.channels[i].regs[3] = dma.channels[i].chcr & ~CHCR_DE;
    }
    return &dma.event;
}
