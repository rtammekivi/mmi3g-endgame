#define DMAC_NAME "SH7785 DMA Controller"
#define DMAC_SIZE 0x410090
#define DMAC_SETUP _pcidma_setup_7785
#define CHAN(n, irq, regs, dmaor) { { n, irq, -1, &ops }, (volatile uint32_t *)(regs), (volatile uint16_t *)(dmaor) }
#define DMAC_CHANS \
    CHAN(0, 0x2011, 0xfc808020, 0xfc808060), \
    CHAN(1, 0x2012, 0xfc808030, 0xfc808060), \
    CHAN(2, 0x2013, 0xfc808040, 0xfc808060), \
    CHAN(3, 0x2014, 0xfc808050, 0xfc808060), \
    CHAN(4, 0x2015, 0xfc808070, 0xfc808060), \
    CHAN(5, 0x2016, 0xfc808080, 0xfc808060), \
    CHAN(6, 0x2024, 0xfcc08020, 0xfcc08060), \
    CHAN(7, 0x2025, 0xfcc08030, 0xfcc08060), \
    CHAN(8, 0x2026, 0xfcc08040, 0xfcc08060), \
    CHAN(9, 0x2027, 0xfcc08050, 0xfcc08060), \
    CHAN(10, 0x2028, 0xfcc08070, 0xfcc08060), \
    CHAN(11, 0x2029, 0xfcc08080, 0xfcc08060)

#include "pcidma_dmac.h"
