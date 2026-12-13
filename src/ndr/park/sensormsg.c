#include <string.h>
unsigned sensorMsgSize(const int *m, int n) __asm__("FUN_0807cd34");
unsigned sensorMsgSize(const int *m, int n)
{
    unsigned size;
    if (n < 4)
        return 0;
    size = 4;
    switch (*m) {
    case 0:
        size = 0;
        break;
    case 1:
    case 6:
        size += 14;
        break;
    case 3:
    case 9:
    case 33:
        size += 12;
        break;
    case 4:
    case 8:
        size += strlen((const char *)m + 6) + 3;
        break;
    case 5:
        size += strlen((const char *)m + 4) + 1;
        break;
    case 10:
        size += 4;
        break;
    case 21:
    case 31:
        size = *(const unsigned short *)(m + 2) + 4;
    case 2:
    case 7:
    case 20:
        size += 8;
        break;
    case 22:
    case 32:
        size += 6;
        break;
    case 24:
        size += 56;
        break;
    case 25:
        size += 18;
        break;
    case 26:
        size += 16;
        break;
    case 27:
        size += 20;
        break;
    case 28:
        size += 0x9c;
        break;
    case 23:
        size += 0x1b0;
        break;
    case 29:
        size += 84;
        break;
    }
    if (size > 0x1b4)
        size = 0;
    return size;
}
