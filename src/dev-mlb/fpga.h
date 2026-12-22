#ifndef FPGA_H
#define FPGA_H

#include <inttypes.h>

int fpgaAttach(uint16_t vendor, uint16_t device, unsigned offset, unsigned size, unsigned bar, void **addr);
int fpgaDetach(void);
int fpgaGetIrq(void);

#endif
