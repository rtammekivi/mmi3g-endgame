#ifndef HW_SH4_MMI3G_H
#define HW_SH4_MMI3G_H

#include "hw/pci/pci.h"

#define TYPE_MMI3G_FPGA "mmi3g-fpga"

MemoryRegion *mmi3g_fpga_bar(PCIDevice *d);

#endif
