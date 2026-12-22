#include <stdio.h>
#include <stdlib.h>
#include "flash.h"
#include "util.h"

#define POLYNOMIAL 0x04c11db7

extern unsigned *crcTable __asm__("d_0804b5cc");

unsigned crcCalc(unsigned char *buf, unsigned len, unsigned *crc)
{
    unsigned i, bit, value, pos;

    if (crc == NULL) {
        if (verbose > 2)
            printf("** crcCalc: null pointer given for crc \n");
        return 0xff000001;
    }
    if (buf == NULL) {
        if (verbose > 2)
            printf("** crcCalc: null pointer given for crc \n");
        return 0xff000001;
    }
    crcTable = calloc(256, sizeof(unsigned));
    if (crcTable == NULL) {
        if (verbose > 2)
            printf("** crcCalc: memory allocation failed \n");
        return 0xff000001;
    }
    for (i = 0; i < 256; i++) {
        value = i << 24;
        for (bit = 0; bit < 8; bit++) {
            if (value & 0x80000000)
                value = (value << 1) ^ POLYNOMIAL;
            else
                value <<= 1;
        }
        crcTable[i] = value;
    }
    if (len < 4) {
        if (verbose > 2)
            printf("** crcCalc: buffer len less than 4 \n");
        return 0xff000002;
    }
    if (verbose > 2)
        printf("** crccalc: calculate from start-addr = 0x%08X, length = 0x%08X \n", (unsigned)buf, len);
    *crc = (signed char)*buf++ << 24;
    *crc |= *buf++ << 16;
    *crc |= *buf++ << 8;
    *crc |= *buf++;
    *crc = ~*crc;
    len -= 4;
    for (pos = 0; pos < len; pos++)
        *crc = ((*crc << 8) | *buf++) ^ crcTable[*crc >> 24];
    free(crcTable);
    *crc = ~*crc;
    if (verbose > 2)
        printf("** crcCalc: calculated CRC = 0x%08X \n", *crc);
    return 0;
}
