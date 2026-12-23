#ifndef DMA_ERROR_H
#define DMA_ERROR_H

#include <stdint.h>
#include <sys/siginfo.h>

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

typedef struct {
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
} dma_state_t;

extern dma_state_t dma;

const struct sigevent *dma_error_isr(void *area, int id);

#endif
