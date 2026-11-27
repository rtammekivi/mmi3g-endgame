#define DMAC_NAME "SH7780 DMA Controller"
#define DMAC_SIZE 0x10160
#define DMAC_SETUP _pcidma_setup_7780
#define CHAN(n, irq, regs, dmaor) { { n, irq, -1, &ops }, (volatile uint32_t *)(regs), (volatile uint16_t *)(dmaor) }
#define DMAC_CHANS \
    CHAN(0, 0x2012, 0xfc808020, 0xfc808060), \
    CHAN(1, 0x2013, 0xfc808030, 0xfc808060), \
    CHAN(2, 0x2014, 0xfc808040, 0xfc808060), \
    CHAN(3, 0x2015, 0xfc808050, 0xfc808060), \
    CHAN(4, 0x201c, 0xfc808070, 0xfc808060), \
    CHAN(5, 0x201d, 0xfc808080, 0xfc808060), \
    CHAN(6, 0x201e, 0xfc818020, 0xfc818060), \
    CHAN(7, 0x201f, 0xfc818030, 0xfc818060), \
    CHAN(8, 0x204c, 0xfc818040, 0xfc818060), \
    CHAN(9, 0x204d, 0xfc818050, 0xfc818060), \
    CHAN(10, 0x204e, 0xfc818070, 0xfc818060), \
    CHAN(11, 0x204f, 0xfc818080, 0xfc818060)

#include "pcidma_dmac.h"
