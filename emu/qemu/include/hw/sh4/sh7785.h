#ifndef HW_SH4_SH7785_H
#define HW_SH4_SH7785_H

#include "hw/sh4/sh_intc.h"
#include "target/sh4/cpu-qom.h"

#define TYPE_SH7785_SCIF "sh7785-scif"
#define TYPE_SH7785_PCI "sh7785-pci"

#define SH7785_ICK_HZ 792000000
#define SH7785_PCK_HZ 44000000

typedef struct SH7785State SH7785State;
typedef struct SH7785DMAC SH7785DMAC;

SH7785State *sh7785_init(SuperHCPU *cpu, MemoryRegion *sysmem,
                         Chardev *scif0);
qemu_irq sh7785_irq_pin(SH7785State *s, int n);
qemu_irq sh7785_irl(SH7785State *s);
DeviceState *sh7785_pci_init(MemoryRegion *sysmem);
MemoryRegion *sh7785_wdt_init(void);
SH7785DMAC *sh7785_dmac_init(MemoryRegion *sysmem, hwaddr base, int first,
                             qemu_irq *irqs);

#endif
