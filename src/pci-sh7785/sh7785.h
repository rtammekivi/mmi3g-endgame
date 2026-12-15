#ifndef SH7785_H
#define SH7785_H

#include <stdint.h>
#include <pthread.h>
#include <sys/siginfo.h>
#include <hw/inout.h>

struct sh_cpu {
	uint32_t pvr;
	uint32_t pvr_mask;
	uint32_t prr;
	uint32_t prr_mask;
	uint32_t flags;
	const char *name;
};

struct errmon {
	pthread_t tid;
	int irq;
	int id;
	struct sigevent event;
	int pid;
	int tid1;
};

struct sh7785 {
	uint32_t r00;
	uint8_t *regs;
	uint32_t r08;
	uint32_t r0c;
	uint64_t cfg_base;
	uint64_t io_base;
	uint64_t io_pci;
	uint64_t mem_base;
	uint32_t r30;
	struct errmon *errmon;
};

extern const struct sh_cpu *sh_cpu __asm__("d_080529fc");

const struct sh_cpu *sh_cpu_identify(uint32_t *pvr, uint32_t *prr);

#define PCIC_REG32(h, off) (*(volatile uint32_t *)((h)->regs + (off)))

#define PCIC_PCIPAR 0x1c0
#define PCIC_PCIPDR 0x220

#endif
