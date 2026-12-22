/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

#include "xacEndian.h"
#include "xacTrace.h"

extern const char s_correctionSource[] __asm__("s_09435490");
#define XAC_SOURCE_FILE s_correctionSource

typedef struct {
    int m_mark;
    short m_mode;
    const char *m_data;
    int m_size;
    unsigned m_vector;
    char m_pad20[4];
    short m_block;
} SXacBlockReader;

extern const char s_readerChangedBefore[] __asm__("s_09435584");
extern const char s_readerChanged[] __asm__("s_094355e4");
extern const char s_readerLocked[] __asm__("s_09435644");
extern char g_blockLock[] __asm__("d_094357f8");

int xacGetVectorGroup(int group) __asm__("FUN_08ea44f4");
void xacGetGroupBlock(int group, int layer, int index, short *block) __asm__("FUN_08ea4090");
int xacNextBlock(SXacBlockReader *reader, short *block) __asm__("FUN_0827bb54");
int xacFirstBlock(SXacBlockReader *reader, unsigned mode, unsigned vector, const char *data, int size,
                  short *block) __asm__("FUN_0827bd54");

int xacNextBlock(SXacBlockReader *reader, short *block)
{
    int mark;
    int mode;
    const char *data;
    int size;
    unsigned vector;
    int group;
    int kind;
    int part;
    unsigned short number;
    short first;

    XAC_ASSERT(reader, 419);
    XAC_ASSERT(block, 420);
    if (!reader)
        return -1;
    if (!block)
        return -1;
    xacLock(g_blockLock);
    mark = reader->m_mark;
    mode = reader->m_mode;
    data = reader->m_data;
    size = reader->m_size;
    vector = reader->m_vector;
    if (size <= 0)
        goto failed;
    if (mark != xacCheckMark()) {
        xacTrace(s_readerChangedBefore, vector, mode, data, size);
        goto failed;
    }
    group = xacGetVectorGroup(vector >> 16);
    if (group < 0)
        goto failed;
    kind = (unsigned char)(((unsigned char)*data & 0xc0) >> 6);
    if (mode < kind)
        goto failed;
    switch (kind) {
    case 0:
        if (size <= 4)
            goto failed;
        data++;
        number = *data++ << 8;
        number |= (unsigned char)*data++;
        data += 2;
        size -= 5;
        break;
    case 1:
        part = (unsigned char)*data & 63;
        if (part < 63) {
            number = part + reader->m_block;
            data++;
            size--;
        } else {
            if (size <= 2)
                goto failed;
            data++;
            number = *data++ << 8;
            number |= (unsigned char)*data++;
            size -= 3;
        }
        reader->m_block = number;
        break;
    default:
        part = *data & 63;
        if (part < 63) {
            if (size <= 0)
                goto failed;
            number = part + reader->m_block;
            data++;
            size--;
        } else {
            if (size <= 2)
                goto failed;
            data++;
            number = *data++ << 8;
            number |= (unsigned char)*data++;
            size -= 3;
        }
        reader->m_block = number;
        break;
    }
    xacGetGroupBlock(group, 1, 0, &first);
    number += first;
    *block = number;
    reader->m_data = data;
    reader->m_size = size;
    if (size > 0)
        if (kind != (*data & 0xc0) >> 6)
            reader->m_block = 0;
    if (mark != xacCheckMark()) {
        xacTrace(s_readerChanged, vector, mode, data, size);
        goto failed;
    }
    xacUnlock(g_blockLock, 535);
    return 0;
failed:
    xacUnlock(g_blockLock, 540);
    return -1;
}

int xacFirstBlock(SXacBlockReader *reader, unsigned mode, unsigned vector, const char *data, int size, short *block)
{
    int mark;

    XAC_ASSERT(reader, 368);
    XAC_ASSERT(mode <= 3, 369);
    XAC_ASSERT(data, 370);
    XAC_ASSERT(block, 371);
    if (!reader)
        return -1;
    mark = xacCheckMark();
    if (mark >= 0) {
        reader->m_mark = mark;
        reader->m_mode = mode;
        reader->m_data = data;
        reader->m_size = size;
        reader->m_vector = vector;
        reader->m_block = 0;
        return xacNextBlock(reader, block);
    } else {
        xacTrace(s_readerLocked, vector, mode, data, size);
    }
    return -1;
}
