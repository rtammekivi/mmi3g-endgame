#ifndef PCIDMA_FPGA_H
#define PCIDMA_FPGA_H

#include <stdint.h>
#include "pcidma_priv.h"

#define CCR_LEN 0x00ffffff
#define CCR_CTL 0xff000000
#define CCR_ERROR(ccr) (((ccr) >> 24) & 1)
#define CCR_OWN(ccr) (((ccr) >> 26) & 1)
#define CCR_ENABLE(ccr) (((ccr) >> 30) & 1)
#define SET_LEN(r, val) ((r)->ccr = ((r)->ccr & ~CCR_LEN) | ((val) & CCR_LEN))
#define SET_CTL(r, val) ((r)->ccr = ((r)->ccr & ~CCR_CTL) | ((val) & CCR_CTL))

typedef struct {
    uint32_t ccr;
    uint32_t wba;
    uint32_t pca;
    uint32_t nda;
    uint32_t cda;
    uint32_t ien;
    uint32_t ist;
    uint32_t mask;
    uint32_t irq;
    uint32_t pad[7];
} chan_regs_t;

typedef struct {
    pcidma_chan_t hdr;
    volatile chan_regs_t *regs;
    volatile int done;
    pcidma_next_t next;
    void *arg;
    const struct sigevent *event;
    uint32_t ccr;
    uint32_t pcioff;
    uint32_t wboff;
} chan_t;

extern volatile uint32_t *_pcidma_fpga_regs __attribute__((visibility("hidden")));
extern chan_t _pcidma_fpga_chans[16] __attribute__((visibility("hidden")));

pcidma_chan_t *_pcidma_fpga_alloc(unsigned chan, unsigned opts) __attribute__((visibility("hidden")));

#endif
