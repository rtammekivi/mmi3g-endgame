#include <stddef.h>
#include <stdint.h>
#include <time.h>
#include <sys/neutrino.h>
#include <sys/siginfo.h>
#include "dma_error.h"

const struct sigevent *dma_error_isr(void *area, int id)
{
    dma_state_t *d = &dma;
    int i;
    uint32_t mask;
    const struct sigevent *ev = NULL;

    if (d->cpu->type == CPU_7780 || d->cpu->type == CPU_7785) {
        d->dmaor0 = *d->dmaor0_reg;
        d->dmaor1 = *d->dmaor1_reg;
        *d->dmaor0_reg = d->dmaor0 & ~DMAOR_AE;
        *d->dmaor1_reg = d->dmaor1 & ~DMAOR_AE;
        for (i = 0; i < d->nchannels; i++) {
            d->channels[i].sar = d->channels[i].regs[0];
            d->channels[i].dar = d->channels[i].regs[1];
            d->channels[i].tcr = d->channels[i].regs[2];
            d->channels[i].chcr = d->channels[i].regs[3];
        }
        d->bsc_value = *d->bsc_reg;
        d->pciecr_value = *d->pciecr_reg;
        d->mim_value = *d->mim_reg;
        d->int2b_value = *d->int2b_reg;
        nanospin_ns(SPIN_NS);
        for (i = 0; i < d->nchannels; i++) {
            mask = 0xffffffff;
            switch (d->channels[i].chcr & CHCR_TS) {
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
            d->channels[i].error = d->channels[i].sar & mask;
            if (d->channels[i].error)
                d->channels[i].error = 1;
            if (d->channels[i].dar & mask)
                d->channels[i].error |= 2;
            if (d->channels[i].tcr & mask)
                d->channels[i].error |= 4;
            if (d->channels[i].error != 0)
                d->channels[i].regs[3] = d->channels[i].chcr & ~CHCR_DE;
        }
        ev = &d->event;
    }
    return ev;
}
