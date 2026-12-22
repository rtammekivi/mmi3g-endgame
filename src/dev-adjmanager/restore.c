#include <stdio.h>
#include <stdlib.h>
#include "flash.h"
#include "adjblock.h"
#include "util.h"

static int formatAdjData(adj_vars_t *vars)
{
    unsigned size, sector, start, end, adjStart, firstSector, before, behind, sectors, bios, i;
    char *buf = NULL;

    if (vars == NULL)
        return ADJ_FAILED;
    vars->mode = 4;
    if (readBiosHeaderCrc() != 0)
        return ADJ_NO_BLOCK;
    bios = biosFlash;
    adjStart = readLong((unsigned *)&biosRam.adjustOffset) + biosFlash;
    vars->biosEnd = readLong((unsigned *)&biosRam.biosSize) + biosFlash;
    start = bios;
    end = start + sectorSize;
    if (verbose > 1)
        printf("** FormatAdjData: start of bios block:             0x%08X\n", start);
    if (verbose > 1)
        printf("** FormatAdjData: start of adj data:               0x%08X\n", adjStart);
    if (verbose > 1)
        printf("** FormatAdjData: last address of bios block:      0x%08X\n", vars->biosEnd - 1);
    while (end <= adjStart) {
        start = end;
        end += sectorSize;
        if (end > flashSize + flashBaseAddr - 1)
            return ADJ_FAILED;
    }
    firstSector = start;
    before = adjStart - firstSector;
    sectors = 1;
    if (end < vars->biosEnd) {
        do {
            start = end;
            end += sectorSize;
            sectors++;
            if (end > flashSize + flashBaseAddr - 1)
                return ADJ_FAILED;
        } while (end < vars->biosEnd);
    }
    behind = end - vars->biosEnd;
    start = firstSector;
    if (verbose > 1)
        printf("** FormatAdjData: StartSector:       0x%08X\n", firstSector);
    if (verbose > 1)
        printf("** FormatAdjData: number of Sectors: 0x%08X\n", sectors);
    if (verbose > 1)
        printf("** FormatAdjData: other data before: 0x%08X\n", before);
    if (verbose > 1)
        printf("** FormatAdjData: other data behind: 0x%08X\n", behind);
    sector = 1;
    size = 4;
    if (before + behind != 0) {
        if (sectors == 1)
            size = before + behind;
        else if (sectors > 1) {
            size = before;
            if (behind > before)
                size = behind;
        }
    }
    if (verbose > 1)
        printf("** FormatAdjData: memory needed for backups    0x%08X\n", size);
    if (size != 0) {
        buf = malloc(size);
        if (buf == NULL)
            return ADJ_FAILED;
        if (verbose > 1)
            printf("** FormatAdjData: allocated mem at:            0x%08X\n", (unsigned)buf);
    }
    i = 0;
    if (size != 0) {
        if (before != 0) {
            if (flashRawIo(0, FLASH_READ, firstSector, before, buf) != 0) {
                free(buf);
                return ADJ_FLASH_ERROR;
            }
        }
        if (sectors == 1 && behind != 0) {
            if (flashRawIo(0, FLASH_READ, firstSector + sectorSize - behind, behind, buf + before) != 0) {
                free(buf);
                return ADJ_FLASH_ERROR;
            }
        }
    }
    if (flashRawIo(0, FLASH_ERASE, firstSector / sectorSize, 1, NULL) != 0) {
        if (size != 0)
            free(buf);
        if (verbose > 1)
            printf("** FormatAdjData: error with flashio sec erase \n");
        return ADJ_FLASH_ERROR;
    }
    if (size != 0) {
        if (before != 0) {
            if (flashRawIo(0, FLASH_WRITE, firstSector, before, buf) != 0) {
                if (verbose > 1)
                    printf("** FormatAdjData: error with flashio write \n");
                free(buf);
                return ADJ_FLASH_ERROR;
            }
        }
        if (sectors == 1 && behind != 0) {
            if (flashRawIo(0, FLASH_WRITE, firstSector + sectorSize - behind, behind, buf + before) != 0) {
                if (verbose > 1)
                    printf("** FormatAdjData: error with flashio write \n");
                free(buf);
                return ADJ_FLASH_ERROR;
            }
            free(buf);
            return 0;
        }
    }
    if (sectors > 2) {
        if (verbose > 1)
            printf("** FormatAdjData: Format sectors between \n");
        for (i = sector; i < sectors - 1; i++) {
            sector++;
            start += sectorSize;
            if (flashRawIo(0, FLASH_ERASE, start / sectorSize, 1, NULL) != 0) {
                if (size != 0)
                    free(buf);
                if (verbose > 1)
                    printf("** FormatAdjData: error with flashio sec erase \n");
                return ADJ_FLASH_ERROR;
            }
        }
    }
    if (sectors > 1) {
        if (verbose > 1)
            printf("** FormatAdjData: Format more than 1 block \n");
        sector++;
        start += sectorSize;
    }
    if (sector == sectors) {
        if (sector != 1) {
            if (behind != 0) {
                if (flashRawIo(0, FLASH_READ, start + sectorSize - behind, behind, buf) != 0) {
                    free(buf);
                    return ADJ_FLASH_ERROR;
                }
            }
            if (flashRawIo(0, FLASH_ERASE, start / sectorSize, 1, NULL) != 0) {
                if (verbose > 1)
                    printf("** FormatAdjData: error with flashio sec erase \n");
                if (size != 0)
                    free(buf);
                return ADJ_FLASH_ERROR;
            }
        }
        if (behind != 0) {
            if (flashRawIo(0, FLASH_WRITE, start + sectorSize - behind, behind, buf) != 0) {
                if (verbose > 1)
                    printf("** FormatAdjData: error with flashio write \n");
                free(buf);
                return ADJ_FLASH_ERROR;
            }
        }
    }
    if (size != 0)
        free(buf);
    return 0;
}

int bcRestoreAdjustData(unsigned char *data, unsigned size, int fromRam)
{
    int status;
    unsigned needed, available, i;
    unsigned char *buf, *dst, *src;

    status = readBiosHeaderCrc();
    if (status != 0)
        return status;
    adjVars.reqSize = size;
    needed = size & 3;
    if (needed != 0)
        needed = 4 - needed;
    adjVars.workSize = size + needed;
    needed = adjVars.workSize + sizeof(adjHeader);
    available = readLong((unsigned *)&biosRam.biosSize) - readLong((unsigned *)&biosRam.adjustOffset);
    if (verbose > 1)
        printf("** bcRestoreAdjustData: flash memory needed      0x%08X \n", needed);
    if (verbose > 1)
        printf("** bcRestoreAdjustData: flash memory availabe    0x%08X \n", available);
    if (needed > available)
        return ADJ_TOO_LARGE;
    formatAdjData(&adjVars);
    adjVars.headerAct = readLong((unsigned *)&biosRam.adjustOffset) + biosFlash;
    adjVars.addrAct = adjVars.headerAct + sizeof(adjHeader);
    adjHeader.flags = 0xfdfffffd;
    adjHeader.flags = readLong((unsigned *)&adjHeader.flags);
    adjHeader.length = readLong(&adjVars.reqSize);
    adjHeader.next = -1;
    buf = malloc(adjVars.workSize + sizeof(adjHeader));
    if (buf == NULL)
        return ADJ_FAILED;
    src = (unsigned char *)&adjHeader;
    dst = buf;
    for (i = 0; i < sizeof(adjHeader); i++)
        *dst++ = *src++;
    if (fromRam == 1) {
        src = data;
        if (verbose > 1)
            printf("  SourceAddr = 0x%08X    &SourceAddr = 0x%08X  \n", (unsigned)data, (unsigned)&data);
        if (verbose > 1)
            printf("  &DataSrc   = 0x%08X    *DataSrc    = 0x%08X \n", (unsigned)&src, *src);
        for (i = 0; i < size; i++)
            *dst++ = *src++;
        needed = adjVars.workSize - adjVars.reqSize;
        if (needed != 0) {
            for (i = 0; i < needed; i++)
                *dst++ = 0xff;
        }
    } else {
        if (flashRawIo(0, FLASH_READ, (unsigned)data, adjVars.workSize, buf + sizeof(adjHeader)) != 0) {
            free(buf);
            return ADJ_FLASH_ERROR;
        }
    }
    if (verbose > 1)
        printf("** bcRestoreAdjustData: start of adj block at   %08X \n", adjVars.addrAct);
    if (verbose > 1)
        printf("** bcRestoreAdjustData: buffer in RAM at        %08X \n", (unsigned)buf);
    if (verbose > 1)
        printf("** bcRestoreAdjustData: given block size        %08X \n", adjVars.reqSize);
    if (verbose > 1)
        printf("** bcRestoreAdjustData: work size for new block %08X \n", adjVars.workSize);
    if (verbose > 1)
        printf("** bcRestoreAdjustData: programming new adj data block now \n");
    if (flashRawIo(0, FLASH_WRITE, adjVars.headerAct, adjVars.workSize + sizeof(adjHeader), buf) != 0) {
        if (verbose > 1)
            printf("** bcRestoreAdjustData: error with flashio write \n");
        free(buf);
        return ADJ_FLASH_ERROR;
    }
    free(buf);
    if (verbose > 1)
        printf("** bcRestoreAdjustData: end of adj data restore \n");
    return 0;
}
