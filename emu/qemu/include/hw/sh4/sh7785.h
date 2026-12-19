#ifndef HW_SH4_SH7785_H
#define HW_SH4_SH7785_H

#include "hw/sh4/sh_intc.h"
#include "target/sh4/cpu-qom.h"

#define TYPE_SH7785_SCIF "sh7785-scif"

#define SH7785_PCK_HZ 50000000

typedef struct SH7785State SH7785State;

SH7785State *sh7785_init(SuperHCPU *cpu, MemoryRegion *sysmem);
qemu_irq sh7785_irq_pin(SH7785State *s, int n);

#endif
