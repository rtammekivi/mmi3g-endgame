#include <stdio.h>
#include <string.h>
#include "adjblock.h"
#include "flash.h"
#include "util.h"

int bcSetStart(void)
{
    bios_header_t header;
    char magic[8];
    unsigned pos;
    int i, inverted;

    if (verbose > 0)
        printf("** bcSetStart: flash_size             = 0x%08X\n", flashSize);
    if (verbose > 0)
        printf("** bcSetStart: sector_size            = 0x%08X\n", sectorSize);
    if (verbose > 0)
        printf("** bcSetStart: address of last sector = 0x%08X\n", flashSize - sectorSize);
    for (pos = flashSize - sectorSize; pos != 0; pos -= sectorSize) {
        if (flashRawIo(0, FLASH_READ, pos, sizeof(magic), magic) != 0) {
            if (verbose > 0)
                printf("bcSetStart: Error with call of tffsdRawio\n");
            return 1;
        }
        if (memcmp(BIOS_MAGIC, magic, sizeof(magic)) == 0)
            break;
        if (flashRawIo(0, FLASH_READ, pos + 16, sizeof(magic), magic) != 0) {
            if (verbose > 0)
                printf("bcSetStart: Error with call of tffsdRawio\n");
            return 1;
        }
        if (memcmp(BIOS_MAGIC, magic, sizeof(magic)) == 0) {
            pos += 16;
            break;
        }
    }
    if (pos == 0) {
        if (verbose > 0)
            printf("** bcSetStart: Magic Pattern not found\n");
        return 1;
    }
    if (verbose > 0)
        printf("bcSetStart: Magic Pattern found @ 0x%08X\n", pos);
    if (flashRawIo(0, FLASH_READ, pos, sizeof(header), &header) != 0) {
        if (verbose > 0)
            printf("bcSetStart: Error reading pattern via FLASHIO\n");
        return 1;
    }
    for (i = 0; i < 2; i++) {
        header.startBios[i] = readLong(&header.startBios[i]);
        header.startAppl[i] = readLong(&header.startAppl[i]);
    }
    if (verbose > 0)
        printf("** bcSetStart: current StartPattern\n");
    if (verbose > 0)
        printf("** bcSetStart: StartPattern Bios (Flash) = 0x%08X 0x%08X\n", header.startBios[0], header.startBios[1]);
    if (verbose > 0)
        printf("** bcSetStart: StartPattern Appl (Flash) = 0x%08X 0x%08X\n", header.startAppl[0], header.startAppl[1]);
    inverted = 0;
    if ((header.startBios[1] & 1) == 0) {
        inverted = 1;
        for (i = 0; i < 2; i++) {
            header.startBios[i] = ~header.startBios[i];
            header.startAppl[i] = ~header.startAppl[i];
        }
    }
    if (header.startBios[0] != header.startAppl[0])
        return 0;
    if (header.startBios[1] != header.startAppl[1])
        return 0;
    if (header.startBios[0] != 0)
        header.startBios[0] >>= 1;
    else
        header.startBios[1] >>= 1;
    if (inverted == 1) {
        for (i = 0; i < 2; i++) {
            header.startBios[i] = ~header.startBios[i];
            header.startAppl[i] = ~header.startAppl[i];
        }
    }
    if (verbose > 0)
        printf("** bcSetStart: StartPattern after setting new startmode\n");
    if (verbose > 0)
        printf("** bcSetStart: StartPattern Bios (Flash) = 0x%08X 0x%08X\n", header.startBios[0],
               header.startBios[1]);
    if (verbose > 0)
        printf("** bcSetStart: StartPattern Appl (Flash) = 0x%08X 0x%08X\n", header.startAppl[0],
               header.startAppl[1]);
    for (i = 0; i < 2; i++) {
        header.startBios[i] = readLong(&header.startBios[i]);
        header.startAppl[i] = readLong(&header.startAppl[i]);
    }
    if (flashRawIo(0, FLASH_WRITE, pos, sizeof(header), &header) != 0) {
        if (verbose > 0)
            printf("bcSetStart: Error writing pattern via FLASHIO\n");
        return 1;
    }
    return 0;
}
