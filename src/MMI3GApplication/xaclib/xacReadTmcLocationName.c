/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

#include "xacEndian.h"
#include "xacTrace.h"

extern const char s_stringDecode[] __asm__("s_094335d4");
const char *xacSkipString(const char *tree, const char *data) __asm__("FUN_08278fc8");
const char *xacDecodeString(const char *tree, const char *data, unsigned prefix, int start, char *text, unsigned size) __asm__("FUN_08279074");

static inline int swapHalf(int value)
{
    __asm__("swap.b %0, %0" : "+r"(value));
    return value;
}

static inline unsigned readLong(const unsigned *data)
{
    unsigned value = *data;
    __asm__("swap.b %0, %0" : "+r"(value));
    __asm__("swap.w %0, %0" : "+r"(value));
    __asm__("swap.b %0, %0" : "+r"(value));
    return value;
}

static inline short copyPlain(const char *table, unsigned index, char *name, unsigned size)
{
    const short *data;
    const char *text;
    unsigned count;
    unsigned base;
    int skip;
    int missing = !name;
    if (missing > 0)
        return -1;
    if (table[0] != 5)
        return -1;
    count = XAC_BE16(*(const short *)(table + 6));
    if (!count)
        return 0;
    data = (const short *)(table + count * 2);
    count = swapHalf(*data++) << 16;
    count |= XAC_BE16(*data++);
    if (index >= count)
        return 0;
    base = swapHalf(*data++) << 16;
    base |= XAC_BE16(*data++);
    text = table + base;
    text += XAC_BE16(data[index >> 4]) * 8;
    skip = index & 15;
    goto test;
    do {
        while (*text)
            text++;
        text++;
        skip--;
    test:;
    } while (skip);
    size--;
    for (count = 0; count < size; count++) {
        char next = *text++;
        if (!next)
            break;
        *name++ = next;
    }
    *name = 0;
    return 0;
}

static inline short copyPacked(const char *data, unsigned index, char *name, unsigned size)
{
    unsigned magic;
    unsigned count;
    unsigned offset;
    unsigned first;
    unsigned second;
    unsigned prefix;
    const char *tree;
    int skip;
    int missing = !name;
    int status;

    if (!data)
        return -1;
    if (missing > 0)
        return -1;
    status = -1;
    magic = readLong((const unsigned *)data);
    switch (magic) {
    case 0x53503031:
        data += 4;
        count = readLong((const unsigned *)data);
        if (index >= count)
            return 0;
        data += 4;
        offset = readLong((const unsigned *)data);
        data += 4;
        tree = data;
        data += offset;
        second = (count + 15 >> 4) * 2;
        first = XAC_BE16(((const short *)data)[index >> 4]) * 8;
        skip = index & 15;
        data += first;
        data += second;
        for (; skip; skip--) {
            data = xacSkipString(tree, data);
            if (!data)
                goto failedFirst;
        }
        if (!xacDecodeString(tree, data, 0, 0, name, size))
            return -1;
        return 0;
    case 0x53503032:
        data += 4;
        count = readLong((const unsigned *)data);
        if (index >= count)
            return 0;
        data += 4;
        offset = readLong((const unsigned *)data);
        data += 4;
        tree = data;
        data += offset;
        second = (count + 15 >> 4) * 2;
        first = XAC_BE16(((const short *)data)[index >> 4]) * 8;
        skip = index & 15;
        data += first;
        data += second;
        prefix = 0;
        for (; skip; skip--) {
            data = xacDecodeString(tree, data, prefix, 0, name, size);
            if (!data)
                goto failedSecond;
            prefix = (unsigned char)*data++;
        }
        if (!xacDecodeString(tree, data, prefix, 0, name, size))
            return -1;
        return 0;
    }
    goto end;
failedFirst:
    xacTrace(s_stringDecode);
    return -1;
failedSecond:
    xacTrace(s_stringDecode);
    return -1;
end:
    return status;
}

int xacReadTmcLocationName(const char *table, unsigned location, char *name, unsigned size) __asm__("FUN_08277110");
int xacReadTmcLocationName(const char *table, unsigned location, char *name, unsigned size)
{
    unsigned offset;
    int result = -1;

    if (table) {
        if (!name || !size)
            goto done;
        *name = 0;
        result = 0;
        if (location) {
            location--;
            if ((unsigned)table[0] <= 5) {
                result = copyPlain(table, location, name, size);
            } else if ((unsigned char)(table[0] - 16) <= 15) {
                offset = readLong((const unsigned *)(table + 8));
                if (offset)
                    result = copyPacked(table + offset, location, name, size);
                else
                    result = -1;
            } else {
                result = -1;
            }
        }
    }
done:
    return result;
}
