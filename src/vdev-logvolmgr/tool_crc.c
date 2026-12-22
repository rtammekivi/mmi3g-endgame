#include "tool_crc.h"

#define CRC_POLYNOMIAL 0x04c11db7
#define CRC_OFFSET 0xc7

int tool_crc_update(int *state, const int *data, int size)
{
    unsigned int crc = *state;
    unsigned int value;

    while (size != 0) {
        value = crc;
        if (value & 0x80000000)
            value = (value << 1) ^ CRC_POLYNOMIAL;
        else
            value <<= 1;
        value += CRC_OFFSET;
        value += *data++;
        crc = value;
        size -= 4;
    }
    *state = crc;
    return crc;
}
