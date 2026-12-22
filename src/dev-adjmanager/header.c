#include <stdio.h>
#include "adjblock.h"
#include "flash.h"
#include "util.h"

int readHeader(adj_header_t *header, unsigned addr)
{
    if (header == NULL) {
        if (verbose > 1)
            printf("** check_FoundBlockCRC: Param Destination given as null pointer \n");
        return ADJ_FAILED;
    }
    if (verbose > 1)
        printf("** readHeader: read header of adjust block \n");
    if (flashRawIo(0, FLASH_READ, addr, sizeof(*header), header) != 0)
        return ADJ_FLASH_ERROR;
    header->flags = readLong((unsigned *)&header->flags);
    header->length = readLong((unsigned *)&header->length);
    header->next = readLong((unsigned *)&header->next);
    return 0;
}
