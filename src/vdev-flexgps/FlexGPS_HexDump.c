#include <errno.h>
#include <stdio.h>
#include <string.h>
#include "flexgps.h"

void FlexGPS_HexDump(int addr, unsigned short len, int off, const char *title, int fd)
{
    char tmp[8];
    char line[76];
    unsigned short pos;
    unsigned short i;
    unsigned short n;
    unsigned char c;

    if (fd == -1) {
        printf("hex_dump $Err FileDescriptor -> errno = %d\n", errno);
        return;
    }
    pos = 0;
    memcpy(&line[48], "    ", 4);
    while (pos < len) {
        if (len - pos > 16)
            n = 16;
        else
            n = len - pos;
        if (title == NULL)
            title = "";
        DbgLvlOut(fd, 1, "%s%04X = %4d: ", title, off + pos, off + pos);
        for (i = 0; i < n; i++) {
            c = ((char *)addr)[pos + i];
            sprintf(tmp, "%02X ", c);
            strncpy(&line[i * 3], tmp, 3);
            line[52 + i] = (c >= 0x20 && c <= 0x7e) ? c : '.';
        }
        for (; i < 16; i++) {
            memcpy(&line[i * 3], "    ", 3);
            line[52 + i] = ' ';
        }
        memcpy(&line[52 + i], "\n", 2);
        DbgLvlOut(fd, 1, "%s", line);
        pos += i;
    }
}
