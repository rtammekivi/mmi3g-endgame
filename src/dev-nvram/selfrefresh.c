#include <stdlib.h>
#include <sys/mman.h>
#include <sys/neutrino.h>
#include "dev-nvram.h"

#define CCR_ENABLED 0x0101
#define DMAOR_DME 0x0001
#define PCIECR_ENBL 0x0001
#define PCIECR_BMAM 0x0002
#define DBCMDCNT_PALL 2
#define DBCMDCNT_REF 4

typedef struct cpu {
    uint32_t pvr;
    uint32_t pvr_mask;
    uint32_t prr;
    uint32_t prr_mask;
    uint32_t frqcr;
    uint32_t frqcr_mask;
    uint64_t frqcr_addr;
    int (*selfrefresh)(void);
    const char *name;
} cpu_t;

static int selfrefresh_7780(void);
static int selfrefresh_7785(void);

static cpu_t cpus[] = {
    { 0x10200a00, 0xffffff00, 0x00000910, 0xfffffff0, 0x10444346, 0xffffffff, 0xffc80000ULL, selfrefresh_7780,
      "SH7780 (2nd cut, clk mode 12)" },
    { 0x10200a00, 0xffffff00, 0x00000920, 0xfffffff0, 0x10244336, 0xffffffff, 0xffc80000ULL, selfrefresh_7780,
      "SH7780 (3rd cut, clk mode 1)" },
    { 0x10200a00, 0xffffff00, 0x00000920, 0xfffffff0, 0x10444346, 0xffffffff, 0xffc80000ULL, selfrefresh_7780,
      "SH7780 (3rd cut, clk mode 12)" },
    { 0x10200a00, 0xffffff00, 0x00000900, 0xffffff00, 0x10244336, 0xffffffff, 0xffc80000ULL, selfrefresh_7780,
      "SH7780 (4th cut or higher, clk mode 1)" },
    { 0x10200a00, 0xffffff00, 0x00000900, 0xffffff00, 0x10444346, 0xffffffff, 0xffc80000ULL, selfrefresh_7780,
      "SH7780 (4th cut or higher, clk mode 12)" },
    { 0x10300400, 0xffffff00, 0x00000210, 0xfffffff0, 0x122524f8, 0xffffffff, 0xffc80014ULL, selfrefresh_7785,
      "SH7785 (2nd cut, clk_mode 16)" },
    { 0x10300400, 0xffffff00, 0x00000210, 0xfffffff0, 0x133735fa, 0xffffffff, 0xffc80014ULL, selfrefresh_7785,
      "SH7785 (2nd cut, clk_mode 20)" },
    { 0x10300700, 0xffffff00, 0x00000220, 0xfffffff0, 0x122524f8, 0xffffffff, 0xffc80014ULL, selfrefresh_7785,
      "SH7785 (3rd cut, clk_mode 16)" },
    { 0x10300700, 0xffffff00, 0x00000220, 0xfffffff0, 0x133735fa, 0xffffffff, 0xffc80014ULL, selfrefresh_7785,
      "SH7785 (3rd cut, clk_mode 20)" },
    { 0x10300700, 0xffffff00, 0x00000230, 0xfffffff0, 0x122524f8, 0xffffffff, 0xffc80014ULL, selfrefresh_7785,
      "SH7785 (4th cut, clk_mode 16)" },
    { 0x10300700, 0xffffff00, 0x00000230, 0xfffffff0, 0x133735fa, 0xffffffff, 0xffc80014ULL, selfrefresh_7785,
      "SH7785 (4th cut, clk_mode 20)" },
    { 0x10300700, 0xffffff00, 0x00000200, 0xffffff00, 0x122524f8, 0xffffffff, 0xffc80014ULL, selfrefresh_7785,
      "SH7785 (5th cut or higher, clk_mode 16)" },
    { 0x10300700, 0xffffff00, 0x00000200, 0xffffff00, 0x133735fa, 0xffffffff, 0xffc80014ULL, selfrefresh_7785,
      "SH7785 (5th cut or higher, clk_mode 20)" },
    { 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000ULL, NULL,
      "*** UNKNOWN ***" },
};

static cpu_t *cpu;

int detect_cpu(void)
{
    const uint64_t pvr_addr = 0xff000030;
    const uint64_t prr_addr = 0xff000044;
    uint32_t *pvr;
    uint32_t *prr;
    uint32_t *frqcr;
    cpu_t *c = cpus;

    pvr = mmap_device_memory(NULL, 4, PROT_READ | PROT_NOCACHE, 0, pvr_addr);
    prr = mmap_device_memory(NULL, 4, PROT_READ | PROT_NOCACHE, 0, prr_addr);
    if (pvr == MAP_FAILED || prr == MAP_FAILED) {
        TRACE_ERROR("could not map registers PVR, PRR\n");
    } else {
        c--;
        while (1) {
            c++;
            if (c->pvr != (*pvr & c->pvr_mask))
                continue;
            if (c->prr != (*prr & c->prr_mask))
                continue;
            frqcr = mmap_device_memory(NULL, 4, PROT_READ | PROT_NOCACHE, 0, c->frqcr_addr);
            if (frqcr == MAP_FAILED) {
                TRACE_ERROR("could not map register frqcr\n");
                break;
            }
            if (c->frqcr == (*frqcr & c->frqcr_mask)) {
                TRACE_INFO("CPU: %s [%x:%x, %x]", c->name, *pvr, *prr, *frqcr);
                if (c->selfrefresh == NULL) {
                    TRACE_ERROR("*** NOT SUPPORTED ***");
                    cpu = c;
                    munmap_device_memory(pvr, 4);
                    munmap_device_memory(prr, 4);
                    munmap_device_memory(frqcr, 4);
                    return -1;
                }
                cpu = c;
                munmap_device_memory(pvr, 4);
                munmap_device_memory(prr, 4);
                munmap_device_memory(frqcr, 4);
                return 0;
            }
        }
    }
    munmap_device_memory(pvr, 4);
    munmap_device_memory(prr, 4);
    return -1;
}

int selfrefresh(void)
{
    if (cpu != NULL && cpu->selfrefresh != NULL)
        return cpu->selfrefresh();
    TRACE_ERROR("CPU was not identified or is not supported");
    return -1;
}

static int selfrefresh_7780(void)
{
    const uint64_t ddrif_7780_addr = 0xfe800000;
    const uint64_t pciecr_7780_addr = 0xfe040100;
    const uint64_t dmaor0_7780_addr = 0xfc808060;
    const uint64_t dmaor1_7780_addr = 0xfc818060;
    const uint64_t ccr_7780_addr = 0xff00001c;
    volatile uint32_t dummy;
    uint32_t *ddrif;
    uint32_t *ccr;
    uint32_t *pciecr;
    uint16_t *dmaor0;
    uint16_t *dmaor1;

    ddrif = mmap_device_memory(NULL, 0x38, PROT_READ | PROT_WRITE | PROT_NOCACHE, 0, ddrif_7780_addr);
    ccr = mmap_device_memory(NULL, 4, PROT_READ | PROT_WRITE | PROT_NOCACHE, 0, ccr_7780_addr);
    pciecr = mmap_device_memory(NULL, 4, PROT_READ | PROT_WRITE | PROT_NOCACHE, 0, pciecr_7780_addr);
    dmaor0 = mmap_device_memory(NULL, 2, PROT_READ | PROT_WRITE | PROT_NOCACHE, 0, dmaor0_7780_addr);
    dmaor1 = mmap_device_memory(NULL, 2, PROT_READ | PROT_WRITE | PROT_NOCACHE, 0, dmaor1_7780_addr);
    TRACE_INFO("Put DDR-RAM into self-refresh mode\n");
    if (ddrif == MAP_FAILED || ccr == MAP_FAILED || pciecr == MAP_FAILED || dmaor0 == MAP_FAILED ||
        dmaor1 == MAP_FAILED) {
        TRACE_ERROR("could not map registers\n");
        return -1;
    }
    TRACE_INFO("ddrif[0x%p]:0x%x\n", ddrif, *ddrif);
    TRACE_INFO("ccr  [0x%p]:0x%x\n", ccr, *ccr);
    if ((*ccr & CCR_ENABLED) != CCR_ENABLED) {
        TRACE_ERROR("cache is not configured correctly CCR:0x%x\n", *ccr);
        return -1;
    }
    dummy = *pciecr;
    dummy = *dmaor0;
    dummy = *dmaor1;
    dummy = *ddrif;
    if (signal_reg != NULL)
        dummy = *signal_reg;
    InterruptDisable();
    *dmaor0 &= ~DMAOR_DME;
    *dmaor1 &= ~DMAOR_DME;
    *pciecr = (*pciecr & ~PCIECR_ENBL) | PCIECR_BMAM;
    if (signal_reg != NULL)
        *signal_reg |= config.mask;
    __asm__ __volatile__("mova 1f, r0\n"
                         "prefi @r0\n"
                         "add #32, r0\n"
                         "prefi @r0\n"
                         "bra 1f\n"
                         "nop\n"
                         ".align 5\n"
                         "1:\n"
                         "mov.l @(12, %1), r0\n"
                         "and %0, r0\n"
                         "mov.l r0, @(12, %1)\n"
                         "mov #2, r0\n"
                         "mov.l r0, @(20, %1)\n"
                         "mov #4, r0\n"
                         "mov.l r0, @(20, %1)\n"
                         "mov.l @(12, %1), r0\n"
                         "not %0, %0\n"
                         "or %0, r0\n"
                         "mov.l r0, @(12, %1)\n"
                         "mov #2, r0\n"
                         "mov.l r0, @(8, %1)\n"
                         "2:\n"
                         "bra 2b\n"
                         "nop\n"
                         :
                         : "r"(~0x200), "r"(ddrif)
                         : "r0");
    return -1;
}

static int selfrefresh_7785(void)
{
    const uint64_t ddrif_7785_addr = 0xfe800000;
    const uint64_t pciecr_7785_addr = 0xfe040100;
    const uint64_t dmaor0_7785_addr = 0xfc808060;
    const uint64_t dmaor1_7785_addr = 0xfcc08060;
    const uint64_t ccr_7785_addr = 0xff00001c;
    volatile uint32_t dummy;
    uint32_t *ddrif;
    uint32_t *ccr;
    uint32_t *pciecr;
    uint16_t *dmaor0;
    uint16_t *dmaor1;

    ddrif = mmap_device_memory(NULL, 100, PROT_READ | PROT_WRITE | PROT_NOCACHE, 0, ddrif_7785_addr);
    ccr = mmap_device_memory(NULL, 4, PROT_READ | PROT_WRITE | PROT_NOCACHE, 0, ccr_7785_addr);
    pciecr = mmap_device_memory(NULL, 4, PROT_READ | PROT_WRITE | PROT_NOCACHE, 0, pciecr_7785_addr);
    dmaor0 = mmap_device_memory(NULL, 2, PROT_READ | PROT_WRITE | PROT_NOCACHE, 0, dmaor0_7785_addr);
    dmaor1 = mmap_device_memory(NULL, 2, PROT_READ | PROT_WRITE | PROT_NOCACHE, 0, dmaor1_7785_addr);
    TRACE_INFO("Put DDR-RAM into self-refresh mode\n");
    if (ddrif == MAP_FAILED || ccr == MAP_FAILED || pciecr == MAP_FAILED || dmaor0 == MAP_FAILED ||
        dmaor1 == MAP_FAILED) {
        TRACE_ERROR("could not map registers\n");
        return -1;
    }
    TRACE_INFO("ddrif[0x%p]:0x%x\n", ddrif, *ddrif);
    TRACE_INFO("ccr  [0x%p]:0x%x\n", ccr, *ccr);
    if ((*ccr & CCR_ENABLED) != CCR_ENABLED) {
        TRACE_ERROR("cache is not configured correctly CCR:0x%x\n", *ccr);
        return -1;
    }
    dummy = *pciecr;
    dummy = *dmaor0;
    dummy = *dmaor1;
    dummy = *ddrif;
    if (signal_reg != NULL)
        dummy = *signal_reg;
    InterruptDisable();
    *dmaor0 &= ~DMAOR_DME;
    *dmaor1 &= ~DMAOR_DME;
    *pciecr = (*pciecr & ~PCIECR_ENBL) | PCIECR_BMAM;
    if (signal_reg != NULL)
        *signal_reg |= config.mask;
    __asm__ __volatile__("mov %0, r0\n"
                         "ldc r0, gbr\n"
                         "mova 1f, r0\n"
                         "prefi @r0\n"
                         "add #32, r0\n"
                         "prefi @r0\n"
                         "bra 1f\n"
                         "nop\n"
                         ".align 5\n"
                         "1:\n"
                         "mov #0, r0\n"
                         "mov.l r0, @(16, gbr)\n"
                         "mov.l r0, @(64, gbr)\n"
                         "mov #2, r0\n"
                         "mov.l r0, @(20, gbr)\n"
                         "mov #4, r0\n"
                         "mov.l r0, @(20, gbr)\n"
                         "mov.l @(12, gbr), r0\n"
                         "mov.l @(12, gbr), r0\n"
                         "mov.l @(12, gbr), r0\n"
                         "mov.l @(12, gbr), r0\n"
                         "mov.l @(12, gbr), r0\n"
                         "mov #1, r0\n"
                         "mov.l r0, @(64, gbr)\n"
                         "2:\n"
                         "bra 2b\n"
                         "nop\n"
                         :
                         : "r"(ddrif)
                         : "r0");
    return -1;
}
