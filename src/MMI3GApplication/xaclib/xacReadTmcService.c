/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -fno-gcse */

#include "xacEndian.h"

typedef struct {
    int m_words[5];
} SXacBitReader;

void xacOpenBits(SXacBitReader *reader, const char *data, int bits, int position) __asm__("FUN_08e85b24");
int xacReadBits(SXacBitReader *reader, int count, unsigned *value) __asm__("FUN_08e85b40");

static inline short xacDecodeText(const char *data, int index, char *text, unsigned *size)
{
    SXacBitReader reader;
    unsigned value;
    int count;
    char next;
    const char *letters;
    unsigned limit;
    int none;
    const char *start;
    int symbols;
    int bits;
    short position;
    unsigned first;
    unsigned short last;

    if (!data)
        return -1;
    int missing = !text;
    if (missing > 0)
        return -1;
    limit = *size;
    *size = missing;
    none = 0;
    if (*data++ != 'R')
        return -1;
    if (*data++ != 'S')
        return -1;
    if (*data++ != '0')
        return -1;
    if (*data++ != '0')
        return -1;
    if (index < 0)
        return -1;
    first = (unsigned short)(*data++ << 8);
    first |= (unsigned char)*data++;
    if ((unsigned short)index < first)
        return -1;
    last = (unsigned short)(*data++ << 8);
    last |= (unsigned char)*data++;
    if ((unsigned short)index > last)
        return -1;
    position = index - first;
    symbols = (unsigned char)*data++;
    bits = (unsigned char)*data++;
    if (symbols <= none || bits <= none)
        return -1;
    letters = data;
    data += symbols;
    for (;;) {
        count = (unsigned char)*data++;
        next = *data++;
        start = data;
        if (count > position)
            break;
        position -= count;
        data = start + (unsigned char)next;
    }
    count = (unsigned char)next;
    if (!count)
        return -1;
    xacOpenBits(&reader, start, count * 8, 0);
    while (position > 0) {
        xacReadBits(&reader, 1, &value);
        if (value)
            xacReadBits(&reader, bits, &value);
        else
            position--;
    }
    count = 0;
    for (;;) {
        xacReadBits(&reader, 1, &value);
        if (!value)
            break;
        xacReadBits(&reader, bits, &value);
        if (count >= limit)
            return -1;
        if (value >= symbols)
            return -1;
        count++;
        *text++ = letters[value];
    }
    *size = count;
    if (count)
        return 0;
    return -1;
}

int xacReadTmcService(const char *table, int index, char *text, unsigned *size) __asm__("FUN_0827735c");
int xacReadTmcService(const char *table, int index, char *text, unsigned *size)
{
    unsigned length;
    unsigned offset;
    int result;

    if (!table)
        return -1;
    if (!text || !size || !*size)
        return -1;
    length = *size;
    *size = 0;
    if ((unsigned)table[0] <= 5)
        return -1;
    if ((unsigned char)(table[0] - 16) > 15)
        return -1;
    offset = XAC_BE32(*(const unsigned *)(table + 20));
    if (!offset)
        return -1;
    result = xacDecodeText(table + offset, index, text, &length);
    if (!result)
        *size = length;
    return result;
}
