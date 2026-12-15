#ifndef SH7785_H
#define SH7785_H

#include <stdint.h>
#include <hw/inout.h>

struct sh7785 {
	uint32_t r00;
	uint8_t *regs;
};

#define PCIC_REG32(h, off) (*(volatile uint32_t *)((h)->regs + (off)))

#define PCIC_PCIPAR 0x1c0
#define PCIC_PCIPDR 0x220

#endif
