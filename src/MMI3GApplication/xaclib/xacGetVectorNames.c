/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

#include "xacEndian.h"
#include "xacTrace.h"

extern const char s_vectorSource[] __asm__("s_09432a7c");
#define XAC_SOURCE_FILE s_vectorSource
#define XAC_NO_NAME 0x3ffff

typedef struct {
    unsigned m_parts;
    unsigned short m_version;
    unsigned m_type;
    short m_chunk;
    short m_part;
    unsigned short m_firstPart;
    unsigned short m_partCount;
    int m_reserved20[11];
    int m_count;
    int m_reserved68[3];
    const unsigned char *m_vectors;
    int m_reserved84[29];
} SXacVectorChunk;

extern char g_namesLock[] __asm__("d_09433378");
extern const char s_locked[] __asm__("s_09433094");
extern const char s_changed[] __asm__("s_094330dc");
int xacReadChunk(unsigned name, int parts, SXacVectorChunk *chunk) __asm__("FUN_08278cac");
unsigned xacNameId(unsigned type, int area, int number) __asm__("FUN_082828dc");
int xacTypeOf(int index, SXacVectorChunk *chunk) __asm__("FUN_08279ec8");
int xacPartArea(int part) __asm__("FUN_08ea44f4");
int xacPartPlace(int part) __asm__("FUN_08ea44cc");
int xacGetLayerNames(SXacGlobals *state, int area, int place, int part, int letters, short size, short *count,
                     unsigned *names, int *types) __asm__("FUN_082740bc");

static inline int xacHasKind(unsigned kinds, int kind)
{
    return kinds >> kind & 1;
}

static inline void xacFindNames(int area, unsigned part, unsigned letters, int size, short *count, unsigned *names,
                                int *types)
{
    SXacVectorChunk chunk;
    const unsigned char *data;
    const unsigned char *end;
    unsigned short id;
    int length;
    int last;
    int isLarge;
    unsigned first;
    short found;
    unsigned name = xacNameId(0x80000000, area, 0);
    XAC_ASSERT(*count < size, 3846);
    if (xacReadChunk(name, 3, &chunk))
        return;
    if (chunk.m_count <= 0)
        return;
    if (chunk.m_firstPart > part || (int)part >= chunk.m_firstPart + chunk.m_partCount)
        return;
    data = chunk.m_vectors;
    for (;;) {
        id = xacSwap16(*(const short *)data) + chunk.m_firstPart;
        data += 2;
        if ((id == 0xffff) | (id > part))
            return;
        data += 2;
        length = xacSwap32(*(const int *)data);
        data += 4;
        if (id >= part)
            break;
        data += (length + 3) & ~3;
    }
    if (length <= 0)
        return;
    end = data + length;
    last = XAC_NO_NAME;
    isLarge = chunk.m_count > 0x8000;
    first = letters >> 8;
    found = *count;
    do {
        unsigned char byte = *data++;
        if (byte & 0x80) {
            last = (byte & 0x7f) << 8 | *data++;
            if (isLarge)
                last = last << 8 | *data++;
        } else if (byte == first) {
            byte = *data++;
            if (byte == (unsigned char)letters) {
                if (last == XAC_NO_NAME)
                    return;
                if (last >= chunk.m_count)
                    return;
                names[found] = xacNameId(chunk.m_type, chunk.m_chunk, last);
                if (types)
                    types[found] = xacTypeOf(last, &chunk);
                found++;
                if (found >= size) {
                    *count = found;
                    return;
                }
            }
        } else
            data++;
    } while (data < end);
    *count = found;
}

int xacGetVectorNames(unsigned vector, int kinds, int size, short *count, unsigned *names,
                      int *types) __asm__("FUN_08274558");

int xacGetVectorNames(unsigned vector, int kinds, int size, short *count, unsigned *names, int *types)
{
    unsigned letters;
    int mark;
    int area;
    unsigned part;

    XAC_ASSERT(size >= 0, 4202);
    XAC_ASSERT(count, 4203);
    XAC_ASSERT(names, 4204);
    if (!count)
        return -1;
    if (!names)
        return -1;
    if (!vector)
        return -1;
    xacLock(g_namesLock);
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_locked, vector, kinds, size);
        goto failed;
    }
    *count = 0;
    letters = vector & 0x7ffe;
    part = vector >> 16;
    area = xacPartArea(part);
    if (area < 0)
        goto failed;
    if ((kinds & 1) && *count < size)
        xacFindNames(area, part, letters, size, count, names, types);
    if ((xacHasKind(kinds, 1)) && *count < size) {
        short added;
        int error = xacGetLayerNames(0, area, xacPartPlace(part), part, letters, size - *count, &added, names + *count,
                                     types ? types + *count : 0);
        *count += added;
        if (error && !*count)
            goto failed;
    }
    if (mark != xacCheckMark()) {
        xacTrace(s_changed, vector, kinds, size);
        goto failed;
    }
    xacUnlock(g_namesLock, 4265);
    return 0;
failed:
    xacUnlock(g_namesLock, 4270);
    return -1;
}
