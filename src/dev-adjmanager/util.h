#ifndef UTIL_H
#define UTIL_H

unsigned crcCalc(unsigned char *buf, unsigned len, unsigned *crc) __asm__("FUN_08044560");
unsigned readLong(unsigned *p) __asm__("FUN_080447e0");
void writeLong(unsigned *p, unsigned value) __asm__("FUN_08044860");

#endif
