/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

#include "xacTrace.h"

extern const char s_correctionSource[] __asm__("s_09435490");
#define XAC_SOURCE_FILE s_correctionSource
extern char g_firstVectorLock[] __asm__("d_09435860");
extern const char s_firstVectorLocked[] __asm__("s_09435764");

typedef struct {
    int m_mark;
    int m_4;
    const char *m_data;
    int m_size;
    unsigned m_vector;
    char m_direction;
    short m_first;
    int m_24;
    int m_position;
    int m_32;
    int m_36;
} SXacVectorReader;

void xacGetGroupRange(int block, short *group, short *count) __asm__("FUN_08ea4174");
void xacGetGroupBlock(int group, int layer, int index, short *block) __asm__("FUN_08ea4090");
int xacNextLayerVector(SXacVectorReader *reader, unsigned *vector, char *direction) __asm__("FUN_0827be2c");
int xacFirstLayerVector(SXacVectorReader *reader, const char *data, int size, unsigned vector, char direction,
                        unsigned *first, char *firstDirection) __asm__("FUN_0827c114");

int xacFirstLayerVector(SXacVectorReader *reader, const char *data, int size, unsigned vector, char direction,
                        unsigned *first, char *firstDirection)
{
    int mark;
    int position;
    short count;
    short group;
    short block;

    XAC_ASSERT(reader, 571);
    XAC_ASSERT(data, 572);
    XAC_ASSERT(first, 573);
    XAC_ASSERT(firstDirection, 574);
    if (!reader)
        return -1;
    if (!first)
        return -1;
    if (!firstDirection)
        return -1;
    if (!data)
        return -1;
    xacLock(g_firstVectorLock);
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_firstVectorLocked, vector, direction, data, size);
        goto failed;
    }
    xacGetGroupRange(vector >> 16, &group, &count);
    if (group < 0)
        goto failed;
    if (count <= 0)
        goto failed;
    xacGetGroupBlock(group, 1, 0, &block);
    reader->m_mark = mark;
    reader->m_direction = direction;
    reader->m_data = data;
    reader->m_size = size;
    reader->m_vector = vector;
    reader->m_32 = -1;
    reader->m_36 = -1;
    reader->m_first = block;
    if (count == 1) {
        reader->m_position = 0;
        *first = vector;
        *firstDirection = direction;
        xacUnlock(g_firstVectorLock, 649);
        return 0;
    }
    position = 0;
    while (size > 0) {
        if ((unsigned char)(((unsigned char)*data & 0xc0) >> 6))
            break;
        if (size <= 4)
            goto failed;
        position += ((unsigned char)*data & 63) + 1;
        if (!direction)
            reader->m_data = data;
        data += 5;
        size -= 5;
    }
    reader->m_position = position;
    xacUnlock(g_firstVectorLock, 643);
    return xacNextLayerVector(reader, first, firstDirection);
failed:
    xacUnlock(g_firstVectorLock, 654);
    return -1;
}
