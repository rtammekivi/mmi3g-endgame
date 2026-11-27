#ifndef FPGA_H
#define FPGA_H

#include <hw/pci.h>

extern int phdl;
extern struct pci_dev_info pci_info;

int fpgaAttach(unsigned short vendor, unsigned short device);
void fpgaDetach(void);

#endif
