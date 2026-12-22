/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

#include "xacNameTables.h"
#include "xacTrace.h"

extern const char s_vectorSource[] __asm__("s_09432a7c");
#define XAC_SOURCE_FILE s_vectorSource
#define XAC_NO_NAME 0x3ffff

typedef struct {
    short m_kind;
    int m_4;
    int m_mark;
    int m_12;
    unsigned m_vector;
    unsigned m_name;
    int m_next;
    int m_end;
} SXacVectorNames;

typedef struct {
    int m_name;
    int m_type;
    int m_language;
    short m_parts[16];
    char m_text[224];
} SXacNameInfo;

typedef struct {
    int m_reserved0;
    int m_4;
    int m_place;
    short m_layer;
    short m_kinds;
    unsigned short m_firstBlock;
    unsigned short m_blockCount;
    char m_reserved20[44];
    int m_count;
    char m_reserved68[12];
    const char *m_vectors;
    char m_reserved84[116];
} SXacNameChunk;

extern char g_firstNameLock[] __asm__("d_09433330");
extern const char s_noCheckMark[] __asm__("s_09432ffc");

int xacGetVectorGroup(int vector) __asm__("FUN_08ea44f4");
unsigned xacNameId(unsigned kind, int area, int number) __asm__("FUN_082828dc");
int xacReadNameParts(unsigned name, int parts, SXacNameChunk *chunk) __asm__("FUN_08278cac");
int xacReadNextName(SXacGlobals *state, SXacVectorNames *names, SXacNameInfo *info,
                    SXacNameChunk *chunk) __asm__("FUN_08273cc0");

int xacGetFirstName(SXacVectorNames *names, SXacNameInfo *info, unsigned vector) __asm__("FUN_08273eb4");

static inline int xacFindFirstName(SXacGlobals *state, SXacVectorNames *names, SXacNameInfo *info, unsigned vector)
{
    SXacNameChunk chunk;
    const char *data;
    const char *end;
    int block;
    int group;
    int number;
    int size;

    names->m_mark = xacCheckMark();
    if (names->m_mark < 0) {
        xacTrace(s_noCheckMark, vector);
        return -1;
    }
    block = vector >> 16;
    group = xacGetVectorGroup(block);
    if (group < 0)
        return -1;
    if (xacReadNameParts(xacNameId(0x80000000, group, 0), 3, &chunk))
        return -1;
    if (chunk.m_count <= 0)
        return -1;
    if (chunk.m_firstBlock > (unsigned)block)
        return -1;
    if (block >= chunk.m_firstBlock + chunk.m_blockCount)
        return -1;
    data = chunk.m_vectors;
    for (;;) {
        int low;
        number = (unsigned short)(*data++ << 8);
        low = (unsigned char)*data++;
        low |= number;
        number = (unsigned short)(low + (short)chunk.m_firstBlock);
        if (number == 0xffff || (unsigned)number > (unsigned)block)
            return -1;
        data += 2;
        size = (unsigned char)*data++;
        size = size << 8 | (unsigned char)*data++;
        size = size << 8 | (unsigned char)*data++;
        size = size << 8 | (unsigned char)*data++;
        end = data + size;
        if ((unsigned)number >= (unsigned)block)
            break;
        data = end;
        if (size & 3)
            data += 4 - size % 4;
    }
    names->m_kind = 4;
    names->m_vector = vector;
    names->m_name = xacNameId(0x80000000, group, XAC_NO_NAME);
    if (data >= end)
        return -1;
    names->m_next = data - chunk.m_vectors;
    names->m_end = end - chunk.m_vectors;
    return xacReadNextName(state, names, info, &chunk);
}

int xacGetFirstName(SXacVectorNames *names, SXacNameInfo *info, unsigned vector)
{
    SXacGlobals *state;
    short result;

    if (!info) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 3458);
        return -1;
    }
    if (!names) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 3461);
        return -1;
    }
    state = xacState();
    if (!state) {
        names->m_kind = 0;
        return -1;
    }
    xacLock(g_firstNameLock);
    result = xacFindFirstName(state, names, info, vector);
    xacUnlock(g_firstNameLock, 3477);
    if (result)
        names->m_kind = 0;
    return result;
}
