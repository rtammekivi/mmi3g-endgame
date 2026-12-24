/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
/* asmtree-syms: memcpy=0x08049910 */

#include "xacEndian.h"
#include "xacNameTables.h"
#include "xacTrace.h"

extern const char s_correctionSource[] __asm__("s_09435490");
#define XAC_SOURCE_FILE s_correctionSource
extern const char s_tableLocked[] __asm__("s_094354e4");
extern const char s_tableChanged[] __asm__("s_09435534");
extern char g_tableLock[] __asm__("d_094357c4");

#define XAC_CORRECTION_SIZE 24

void *memcpy(void *destination, const void *source, unsigned size);
void xacGetGroupRange(int block, short *group, short *count) __asm__("FUN_08ea4174");
char *xacGetPartChunk(int group, int part) __asm__("FUN_08eb3be8");
int xacGetPartTables(char *data, int chunk, int kind, SXacPartTables *info) __asm__("FUN_0827f774");
int xacGetCorrections(unsigned vector, char *buffer, int size, int *used) __asm__("FUN_0827b84c");

static inline int xacCompareKeys(const unsigned char *first, const unsigned char *second)
{
    if (!first)
        return 0;
    if (*first < *second)
        return -1;
    if (*first > *second)
        return 1;
    first++;
    second++;
    if (*first < *second)
        return -1;
    if (*first > *second)
        return 1;
    first++;
    second++;
    if (*first < *second)
        return -1;
    if (*first > *second)
        return 1;
    first++;
    second++;
    if (*first < *second)
        return -1;
    if (*first > *second)
        return 1;
    return 0;
}

int xacGetCorrections(unsigned vector, char *buffer, int size, int *used)
{
    int mark;
    SXacPartTables tables;
    unsigned char key[8];
    short group;
    short count;
    const char *start;
    const char *end;
    const char *data;
    unsigned short chunk;
    unsigned short first;
    unsigned short number;
    unsigned id;
    unsigned offset;
    int kind;
    int index;
    int length;
    int part;

    XAC_ASSERT(buffer, 119);
    XAC_ASSERT(used, 120);
    if (!buffer)
        return -1;
    if (!used)
        return -1;
    *used = 0;
    xacLock(g_tableLock);
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_tableLocked, vector, buffer, size);
        goto failed;
    }
    chunk = vector >> 16;
    id = vector & 0x7ffe;
    xacGetGroupRange(chunk, &group, &count);
    if (group < 0)
        goto failed;
    if (count <= 0)
        goto failed;
    if (count == 1) {
        xacUnlock(g_tableLock, 146);
        return 1;
    }
    if (xacGetPartTables(xacGetPartChunk(group, count), group, count, &tables))
        goto failed;
    if (!tables.m_indexCount)
        goto failed;
    if (size <= 0)
        goto failed;
    chunk -= tables.m_letters;
    key[0] = chunk >> 8;
    key[1] = chunk;
    key[2] = id >> 8;
    key[3] = id;
    data = tables.m_names;
    for (index = tables.m_nameCount; index > 0; index--) {
        int order = xacCompareKeys((const unsigned char *)data, key);
        if (order == 0)
            goto matched;
        if (order > 0) {
            if (data != tables.m_names) {
                data -= XAC_CORRECTION_SIZE;
                kind = 2;
                goto previous;
            }
            break;
        }
        data += XAC_CORRECTION_SIZE;
    }
    if (data == tables.m_names)
        goto failed;
    data -= XAC_CORRECTION_SIZE;
    kind = 2;
previous:
    first = *data++ << 8;
    first |= (unsigned char)*data++;
    if (first == chunk)
        goto position;
    goto failed;
matched:
    data += 2;
    kind = 1;
position:
    number = *data++ << 8;
    number |= (unsigned char)*data++;
    offset = (unsigned char)*data++;
    offset = offset << 8 | (unsigned char)*data++;
    offset = offset << 8 | (unsigned char)*data++;
    offset = offset << 8 | (unsigned char)*data++;
    index = 0;
    start = tables.m_index + offset;
    if (kind == 2) {
        for (index = 1; index <= 16; index++) {
            number += (unsigned char)*data++;
            if (number == id)
                break;
        }
        if (index > 16)
            goto failed;
    }
    end = tables.m_index + tables.m_size;
    data = start;
    length = 0;
    while (index > -2) {
        if (data > end)
            goto failed;
        if (data == end)
            goto found;
        switch ((unsigned char)(((unsigned char)*data & 0xc0) >> 6)) {
        case 0:
            if ((unsigned char)data[3] >> 6 & 1) {
                if (index == 0) {
                    start = data;
                    length = 0;
                } else if (index < 0) {
                    goto found;
                }
                index--;
            }
            data += 5;
            length += 5;
            break;
        case 1:
            part = (unsigned char)*data & 63;
            if (part < 63) {
                data++;
                length++;
            } else {
                data += 3;
                length += 3;
            }
            break;
        default:
            part = *data & 63;
            if (part < 63) {
                data++;
                length++;
            } else {
                data += 3;
                length += 3;
            }
            break;
        }
    }
    goto failed;
found:
    if (!length)
        goto failed;
    if (length > size)
        goto failed;
    *used = length;
    memcpy(buffer, start, length);
    if (mark != xacCheckMark()) {
        xacTrace(s_tableChanged, vector, buffer, size);
        goto failed;
    }
    xacUnlock(g_tableLock, 339);
    return 0;
failed:
    xacUnlock(g_tableLock, 344);
    return -1;
}
