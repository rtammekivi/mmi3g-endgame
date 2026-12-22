#include <stdio.h>
#include <string.h>
#include "adjblock.h"
#include "flash.h"

int bcGetBiosPacketInfo(char *info)
{
    char text[128];
    unsigned i, len;
    int found;

    if (info == NULL) {
        if (verbose > 1)
            printf("** bcGetBiosPacketInfo: error - InfoStr given as null pointer \n");
        return 1;
    }
    if (readBiosHeaderCrc() != 0) {
        if (verbose > 1)
            printf("** bcGetBiosPacketInfo: error - wrong checksum in header \n");
    }
    i = biosFlash;
    if (i == -1) {
        if (verbose > 1)
            printf("** bcGetBiosPacketInfo: error - pattern for BIOS-packet not found \n");
        strcpy(text, "no BiosPacket found");
        strcpy(info, text);
        return ADJ_NO_HEADER;
    }
    if (flashRawIo(0, FLASH_READ, i + 96, sizeof(text), text) != 0) {
        if (verbose > 1)
            printf("** bcGetBiosPacketInfo: error - reading info header from flash \n");
        strcpy(text, "error reading BiosPacketInfo from Flash");
        strcpy(info, text);
        return ADJ_FLASH_ERROR;
    }
    found = 0;
    for (i = 0; i < sizeof(text); i++) {
        if (text[i] == 0) {
            found = 1;
            len = i;
            break;
        }
    }
    if (!found) {
        if (verbose > 1)
            printf("** bcGetBiosPacketInfo: no packet info found \n");
        strcpy(text, "no valid BiosPacketInfo found");
        strcpy(info, text);
        return 1;
    }
    if (verbose > 1)
        printf("** bcGetBiosPacketInfo: valid packet info was found\n");
    for (i = 0; i < len; i++) {
        if (text[i] < ' ')
            text[i] = '_';
        if (text[i] == 127)
            text[i] = '_';
    }
    strcpy(info, text);
    if (verbose > 1)
        printf("** bcGetBiosPacketInfo: %s\n", text);
    return 0;
}
