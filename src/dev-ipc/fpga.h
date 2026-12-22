#ifndef FPGA_H
#define FPGA_H

int fpgaAttach(unsigned short vendorId, unsigned short deviceId, unsigned offset, unsigned size, unsigned bar,
               void **base) __asm__("FUN_08042c60");
int fpgaInterrupt(void) __asm__("FUN_080430e0");

#endif
