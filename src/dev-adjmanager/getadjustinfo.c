#include <stdio.h>
#include <stdlib.h>
#include "flash.h"
#include "adjblock.h"
#include "util.h"

static int checkFoundBlockCrc(adj_vars_t *vars)
{
    unsigned value, stored;
    unsigned *buf;

    if (vars == NULL) {
        if (verbose > 1)
            printf("** c: Param given as null pointer\n");
        return ADJ_FAILED;
    }
    if (verbose > 1)
        printf("** check_FoundBlockCRC: checking crc of found block \n");
    if (vars->sizeAct == 0)
        return ADJ_FAILED;
    value = vars->sizeAct & 3;
    if (value != 0)
        value = 4 - value;
    value = vars->sizeAct + value;
    buf = malloc(value);
    if (buf == NULL)
        return ADJ_FAILED;
    if (verbose > 1)
        printf("** check_FoundBlockCRC: AdjVars->AdjAddrAct:    0x%08X \n", vars->addrAct);
    if (verbose > 1)
        printf("** check_FoundBlockCRC: AdjVars->ActSize:       0x%08X \n", vars->sizeAct);
    if (verbose > 1)
        printf("** check_FoundBlockCRC: AdjVars->WorkSize:      0x%08X \n", value);
    if (verbose > 1)
        printf("** check_FoundBlockCRC: AdjVars->addr:          0x%08X \n", (unsigned)buf);
    if (flashRawIo(0, FLASH_READ, vars->addrAct, value, buf) != 0) {
        free(buf);
        return ADJ_FLASH_ERROR;
    }
    if (crcCalc((unsigned char *)(buf + 1), vars->sizeAct - 4, &value) != 0) {
        free(buf);
        return ADJ_FAILED;
    }
    stored = *buf;
    free(buf);
    if (verbose > 1)
        printf("** check_FoundBlockCRC: Checksum calculated:    0x%08X \n", value);
    if (verbose > 1)
        printf("** check_FoundBlockCRC: Checksum in Flash:      0x%08X \n", stored);
    if (value != stored) {
        stored = readLong(&stored);
        if (value != stored)
            return ADJ_NO_HEADER;
        if (verbose > 1)
            printf("** not native endianess \n");
    } else {
        if (verbose > 1)
            printf("** native endianess \n");
    }
    return 0;
}

static unsigned getAdrValidAdjBlock(adj_vars_t *vars)
{
    int found;

    if (vars == NULL) {
        if (verbose > 1)
            printf("** g: Param given as null pointer\n");
        return ADJ_NO_BLOCK;
    }
    vars->mode = 1;
    vars->sizeAct = 0;
    vars->sizeNext = 0;
    vars->status = 0;
    if (readBiosHeaderCrc() != 0)
        return ADJ_NO_BLOCK;
    adjBlock = readLong((unsigned *)&biosRam.adjustOffset) + biosFlash;
    vars->biosEnd = readLong((unsigned *)&biosRam.biosSize) + biosFlash;
    if (verbose > 1)
        printf("** Get_AdrValidAdjBlock: MagicPattern found at:           0x%08X\n", (unsigned)biosFlash);
    if (verbose > 1)
        printf("** Get_AdrValidAdjBlock: Last Addr of BiosBlock at:       0x%08X\n", vars->biosEnd - 1);
    do {
        readHeader(&adjHeader, adjBlock);
        if (verbose > 1)
            printf("** Get_AdrValidAdjBlock: Test Adj Data Block at:          0x%08X\n", adjBlock);
        if (verbose > 1)
            printf("** Get_AdrValidAdjBlock: Header->Flags:                   0x%08X\n", adjHeader.flags);
        if (verbose > 1)
            printf("** Get_AdrValidAdjBlock: Header->Offset_of_next:          0x%08X\n", adjHeader.next);
        if ((adjHeader.flags & 1) != 0) {
            if ((adjHeader.flags & 2) != 0) {
                if (verbose > 1)
                    printf("** Get_AdrValidAdjBlock: Found Valid but unformatted Block at: 0x%08X\n", adjBlock);
                vars->headerAct = adjBlock;
                vars->sizeAct = adjHeader.length;
                vars->addrAct = vars->headerAct + sizeof(adjHeader);
                vars->status = 4;
                found = 1;
            } else {
                if (verbose > 1)
                    printf("** Get_AdrValidAdjBlock: Found Valid Block at:            0x%08X\n", adjBlock);
                if (adjHeader.next == -1) {
                    vars->headerAct = adjBlock;
                    vars->sizeAct = adjHeader.length;
                    vars->status = 0;
                    vars->addrAct = vars->headerAct + sizeof(adjHeader);
                    if (vars->sizeAct >= vars->biosEnd - vars->addrAct) {
                        if (verbose > 1)
                            printf("** Get_AdrValidAdjBlock: found block too large for BiosPacket \n");
                        vars->status |= 0x2d000000;
                        found = 2;
                    } else {
                        vars->status = checkFoundBlockCrc(vars);
                        found = 1;
                    }
                } else {
                    if (verbose > 1)
                        printf("** Get_AdrValidAdjBlock: Valid Block with offset to next at:  0x%08X\n", adjBlock);
                    adjBlock += adjHeader.next;
                    readHeader(&adjHeader, adjBlock);
                    vars->sizeNext = adjHeader.length;
                    vars->headerNext = adjBlock;
                    vars->addrNext = vars->headerNext + sizeof(adjHeader);
                    if ((adjHeader.flags & 1) != 0) {
                        if ((adjHeader.flags & 2) != 0)
                            vars->status = 0x40;
                        else
                            vars->status = 0x10;
                    } else {
                        vars->status = 0x20;
                    }
                    found = 1;
                }
            }
        } else {
            if (adjHeader.next == -1) {
                vars->headerAct = adjBlock;
                vars->status = 0x400;
                vars->addrAct = vars->headerAct + sizeof(adjHeader);
                found = 2;
            } else if (vars->addrAct + adjHeader.next > vars->biosEnd
                       || vars->addrAct + adjHeader.next <= vars->addrAct) {
                vars->headerAct = adjBlock;
                vars->status = 0x400;
                vars->addrAct = vars->headerAct + sizeof(adjHeader);
                found = 2;
            } else {
                adjBlock += adjHeader.next;
                found = 0;
            }
        }
    } while (!found);
    if (found == 2)
        return ADJ_NO_BLOCK;
    vars->addrAct = adjBlock + sizeof(adjHeader);
    if (vars->status != 4) {
        if (vars->addrAct + adjHeader.length > vars->biosEnd
            || vars->addrAct + adjHeader.length <= vars->addrAct)
            vars->status = 0x100;
    }
    if (vars->status == 4 || vars->status == 0)
        vars->mode = 2;
    if (vars->status != 0)
        vars->status |= 0x2d000000;
    return vars->status;
}

int bcGetAdjustInfo(unsigned *start, unsigned *length)
{
    if (start == NULL) {
        if (verbose > 1)
            printf("** bcGetAdjustInfo: Param AdjStart given as null pointer\n");
        return 1;
    }
    if (length == NULL) {
        if (verbose > 1)
            printf("** bcGetAdjustInfo: Param AdjLength given as null pointer\n");
        return 1;
    }
    *start = 0;
    *length = 0;
    if (verbose > 1)
        printf("** bcGetAdjInfo: &AdjStart:  0x%08X \n", (unsigned)start);
    if (verbose > 1)
        printf("** bcGetAdjInfo: &AdjLength: 0x%08X \n", (unsigned)length);
    if (verbose > 1)
        printf("** bcGetAdjInfo: Calling Get_AdrValidAdjBlock\n");
    adjVars.status = getAdrValidAdjBlock(&adjVars);
    if (adjVars.status != 0) {
        if (verbose > 1)
            printf("** bcGetAdjustInfo: error searching start of adjust data\n");
        return 1;
    }
    *start = adjVars.addrAct;
    *length = adjVars.sizeAct;
    return 0;
}
