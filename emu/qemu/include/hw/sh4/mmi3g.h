#ifndef HW_SH4_MMI3G_H
#define HW_SH4_MMI3G_H

#include "hw/pci/pci.h"
#include "chardev/char-fe.h"

#define TYPE_MMI3G_FPGA "mmi3g-fpga"

typedef struct MMI3GIOC MMI3GIOC;

MemoryRegion *mmi3g_fpga_bar(PCIDevice *d);
MMI3GIOC *mmi3g_ioc_init(Object *owner, MemoryRegion *bar, hwaddr base,
                         qemu_irq irq, CharFrontend *chr);
void mmi3g_ioc_reset(MMI3GIOC *s);
void mmi3g_ioc_send(MMI3GIOC *s, uint8_t ch, const uint8_t *p, unsigned n);

#endif
