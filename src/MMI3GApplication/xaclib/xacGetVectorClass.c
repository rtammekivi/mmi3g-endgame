/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-guess-branch-probability */

#include "xacEndian.h"
#include "xacTrace.h"

extern const char g_noVector[] __asm__("s_09432bbc");
extern const char g_wrongVector[] __asm__("s_09432be8");

const char *xacGetVectorAttributes(void) __asm__("FUN_08eb3874");
int xacGetVectorClass(const short *vector) __asm__("FUN_082731ec");

static inline unsigned readMarker(const short *position)
{
    unsigned value = *position;
    __asm__("swap.b %0, %0;" : "=r"(value) : "0"(value));
    return (unsigned short)value;
}

int xacGetVectorClass(const short *vector)
{
    const short *position = vector;
    const char *entry;
    unsigned value;
    unsigned header;
    unsigned index;
    if (!vector)
        return -1;
    value = readMarker(position) & 0xc000;
    if (value != 0xc000) {
        if (!value)
            xacTrace(g_noVector, vector);
        else
            xacTrace(g_wrongVector, vector);
        return -1;
    }
    position++;
    header = XAC_BE16(*position++);
    if (header >> 11 & 1) {
        short distance = header & 2047;
        distance *= 2;
        distance += 2;
        position = (const short *)((const char *)position - distance);
        header = XAC_BE16(*position++);
    }
    if (header >> 14 & 1)
        position++;
    index = header & 2047;
    entry = xacGetVectorAttributes();
    if (!entry)
        return -1;
    entry += 28;
    index <<= 2;
    entry += index;
    value = XAC_BE32(*(const unsigned *)entry);
    if ((int)value < 0)
        position++;
    if (value >> 15 & 1)
        value = (value & 0xffff0000) | XAC_BE16(*position);
    return value & 7;
}
