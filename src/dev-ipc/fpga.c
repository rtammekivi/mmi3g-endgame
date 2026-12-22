#include <string.h>
#include <hw/pci.h>
#include "fpga.h"

extern struct pci_dev_info pciInfo __asm__("d_08051f7c");

int fpgaInterrupt(void)
{
    return pciInfo.Irq;
}
