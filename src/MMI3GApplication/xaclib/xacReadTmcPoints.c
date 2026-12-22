/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop */

#include "xacEndian.h"

typedef struct {
    int m_x;
    int m_y;
    int m_value;
} SXacPlacePoint;

typedef struct {
    unsigned short m_first;
    unsigned char m_count;
    unsigned char m_offsetHigh;
    unsigned short m_offsetLow;
} SXacPointBlock;

int xacReadTmcPoints(const char *table, int kind, unsigned location, SXacPlacePoint *first,
                     SXacPlacePoint *second) __asm__("FUN_08276e2c");

static inline unsigned readSwapped(unsigned value)
{
    __asm__("swap.b %0, %0" : "+r"(value));
    __asm__("swap.w %0, %0" : "+r"(value));
    __asm__("swap.b %0, %0" : "+r"(value));
    return value;
}

#define XAC_NEXT_BIT(bit, bits, data) \
    __asm__("add %1, %1;" \
            "extu.b %1, %0;" \
            "tst %0, %0;" \
            "bf.s 0f;" \
            "swap.b %1, %0;" \
            "mov.b @%2+, %1;" \
            "bra 1f;" \
            "rotcl %1;" \
            "0: shlr %0;" \
            "1: movt %0" \
            : "=&r"(bit), "+r"(bits), "+r"(data) : : "t")

#define XAC_READ_NUMBER(number, bit, bits, data) \
    do { \
        number = 0; \
        XAC_NEXT_BIT(bit, bits, data); \
        while (bit) { \
            number = (number << 8) + *data++; \
            XAC_NEXT_BIT(bit, bits, data); \
        } \
        XAC_NEXT_BIT(bit, bits, data); \
        while (bit) { \
            number += number; \
            XAC_NEXT_BIT(bit, bits, data); \
            number += bit; \
            XAC_NEXT_BIT(bit, bits, data); \
        } \
    } while (0)

static inline short readPoints(const char *base, unsigned index, SXacPlacePoint *first, SXacPlacePoint *second)
{
    const short *position = (const short *)base;
    const SXacPointBlock *blocks;
    const SXacPointBlock *found;
    const unsigned char *data;
    unsigned total;
    unsigned count;
    unsigned bits;
    unsigned bit;
    unsigned delta;
    int x;
    int y;
    int i;

    if (!base)
        return -1;
    __asm__("" : "+r"(position));
    if (readSwapped(*((const unsigned *)position)++) != 0x58593030)
        return -1;
    index -= XAC_BE16(*position++);
    total = XAC_BE16(*position++);
    if (index >= total)
        return -1;
    x = readSwapped(*((const unsigned *)position)++);
    y = readSwapped(*((const unsigned *)position)++);
    position++;
    count = XAC_BE16(*position++);
    if (!count)
        return -1;
    blocks = (const SXacPointBlock *)position;
    found = 0;
    if (index + 256 >= total) {
        found = blocks + count - 1;
        if (XAC_BE16(found->m_first) > index)
            found = 0;
    }
    if (!found) {
        found = blocks;
        do {
            unsigned half = count >> 1;
            const SXacPointBlock *block = found + half;
            if (XAC_BE16(block->m_first) <= index) {
                found = block + 1;
                if (XAC_BE16(found->m_first) > index) {
                    found = block;
                    break;
                }
                count -= half;
                count--;
            } else {
                count = half;
            }
        } while (count);
    }
    if (!found)
        return -1;
    index -= XAC_BE16(*((const short *)found)++);
    if (index >= *((const unsigned char *)found)++)
        return -1;
    delta = *((const unsigned char *)found)++ << 16;
    data = (const unsigned char *)base + (delta | XAC_BE16(*(const short *)found));
    bits = 0;
    i = index * 2 + 1;
    do {
        XAC_NEXT_BIT(bit, bits, data);
        if (bit) {
            XAC_READ_NUMBER(delta, bit, bits, data);
            if (delta) {
                XAC_NEXT_BIT(bit, bits, data);
                if (bit)
                    x -= delta;
                else
                    x += delta;
            }
            XAC_READ_NUMBER(delta, bit, bits, data);
            if (delta) {
                XAC_NEXT_BIT(bit, bits, data);
                if (bit)
                    y -= delta;
                else
                    y += delta;
            }
            if (i == 1 && first) {
                first->m_x = x;
                first->m_y = y;
            } else if (i == 0 && second) {
                second->m_x = x;
                second->m_y = y;
            }
        }
    } while (--i >= 0);
    return 0;
}

int xacReadTmcPoints(const char *table, int kind, unsigned location, SXacPlacePoint *first,
                     SXacPlacePoint *second)
{
    unsigned char version;
    unsigned offset;

    if (!table)
        return -1;
    version = table[0];
    if (version <= 5)
        return -1;
    if (version < 16 || version > 31)
        return -1;
    offset = readSwapped(*(const unsigned *)(table + kind));
    if (!offset)
        return -1;
    if (!first && !second)
        return 0;
    return readPoints(table + offset, location, first, second);
}
