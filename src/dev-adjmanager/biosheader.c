#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adjblock.h"
#include "flash.h"
#include "util.h"

int readBiosHeaderCrc(void)
{
    char magic[8];
    unsigned value, stored, end, size;
    unsigned char *buf;

    biosFlash = -1;
    if (verbose > 1)
        printf("** read_BiosHeaderCRC: Search MagigPattern using DEFs \n");
    for (value = flashSize - sectorSize; value != 0; value -= sectorSize) {
        if (flashRawIo(0, FLASH_READ, value, sizeof(magic), magic) != 0)
            return ADJ_FLASH_ERROR;
        if (memcmp(BIOS_MAGIC, magic, sizeof(magic)) == 0) {
            biosFlash = value;
            break;
        }
        if (flashRawIo(0, FLASH_READ, value + 16, sizeof(magic), magic) != 0)
            return ADJ_FLASH_ERROR;
        if (memcmp(BIOS_MAGIC, magic, sizeof(magic)) == 0) {
            biosFlash = value + 16;
            break;
        }
    }
    if ((int)biosFlash == 0 || (int)biosFlash == -1) {
        if (verbose > 1)
            printf("** read_BiosHeaderCRC: Magic Pattern not found \n");
        return ADJ_NO_HEADER;
    }
    if (verbose > 1)
        printf("** read_BiosHeaderCRC: BiosBlock found at         0x%08X \n", (unsigned)biosFlash);
    if (flashRawIo(0, FLASH_READ, biosFlash, sizeof(biosRam), &biosRam) != 0)
        return ADJ_FLASH_ERROR;
    if (verbose > 1)
        printf("** read_BiosHeaderCRC: read in bios header ready \n");
    value = readLong(&biosRam.loaderSize);
    end = biosFlash + value - 4;
    size = end - biosFlash - 16;
    if (verbose > 1)
        printf("** read_BiosHeaderCRC: BiosHeaderRam.bloader_addr 0x%08X \n", value);
    if (verbose > 1)
        printf("** read_BiosHeaderCRC: BiosHeaderFlash            0x%08X \n", (unsigned)biosFlash);
    if (verbose > 1)
        printf("** read_BiosHeaderCRC: AddrCheckSumFlash          0x%08X \n", end);
    buf = malloc(size);
    if (buf == NULL)
        return ADJ_NO_HEADER;
    value = 24;
    if (flashRawIo(0, FLASH_READ, biosFlash, 24, buf) != 0) {
        free(buf);
        return ADJ_FLASH_ERROR;
    }
    stored = end - biosFlash - 40;
    if (flashRawIo(0, FLASH_READ, biosFlash + 40, stored, buf + value) != 0) {
        free(buf);
        return ADJ_FLASH_ERROR;
    }
    if (crcCalc(buf, size, &value) != 0) {
        free(buf);
        return ADJ_FAILED;
    }
    if (flashRawIo(0, FLASH_READ, end, sizeof(stored), &stored) != 0) {
        free(buf);
        return ADJ_FLASH_ERROR;
    }
    stored = readLong(&stored);
    if (verbose > 1)
        printf("** read_BiosHeaderCRC: Checksum calculated:       0x%08X \n", value);
    if (verbose > 1)
        printf("** read_BiosHeaderCRC: Checksum in Flash:         0x%08X \n", stored);
    free(buf);
    if (value != stored)
        return ADJ_NO_HEADER;
    return 0;
}
