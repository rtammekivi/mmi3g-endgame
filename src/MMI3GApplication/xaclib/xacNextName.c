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
    char m_reserved14[50];
    int m_count;
    char m_reserved68[12];
    const char *m_links;
    char m_reserved84[116];
} SXacNameChunk;

extern char g_nextNameLock[] __asm__("d_09433304");
extern const char s_nextNameChanged[] __asm__("s_09432fd0");

int xacNameIndex(unsigned name) __asm__("FUN_08282844");
int xacNamePlace(unsigned name) __asm__("FUN_0828288c");
int xacReadNameInfo(SXacGlobals *state, unsigned name, SXacNameInfo *info) __asm__("FUN_082798e8");
int xacReadNameChunk(SXacGlobals *state, unsigned name, int parts, SXacNameChunk *chunk) __asm__("FUN_08278740");
int xacReadNextName(SXacGlobals *state, SXacVectorNames *names, SXacNameInfo *info,
                    SXacNameChunk *chunk) __asm__("FUN_08273cc0");
int xacGetNextName(SXacVectorNames *names, SXacNameInfo *info) __asm__("FUN_08273dc4");

int xacReadNextName(SXacGlobals *state, SXacVectorNames *names, SXacNameInfo *info, SXacNameChunk *chunk)
{
    const char *data;
    const char *end;
    int index;
    int value;
    int found;
    unsigned vector;

    if (!chunk->m_count)
        return -1;
    data = chunk->m_links + names->m_next;
    end = chunk->m_links + names->m_end;
    vector = names->m_vector & 0x7ffe;
    found = XAC_NO_NAME;
    index = XAC_NO_NAME;
    while (data < end) {
        if (*data < 0) {
            if (chunk->m_count > 0x8000) {
                index = (unsigned char)*data++ & 127;
                index = index << 8 | (unsigned char)*data++;
                index = index << 8 | (unsigned char)*data++;
            } else {
                index = (unsigned char)*data++ & 127;
                index = index << 8 | (unsigned char)*data++;
            }
        } else {
            value = (unsigned short)(*data++ << 8);
            value |= (unsigned char)*data++;
            if (value == vector) {
                found = index;
                break;
            }
        }
    }
    if (found == XAC_NO_NAME)
        return -1;
    if (found < 0 || found >= chunk->m_count)
        return -1;
    names->m_name = xacNamePlace(xacNamePlace(names->m_name)) | xacNameIndex(found);
    names->m_next = data - chunk->m_links;
    names->m_end = end - chunk->m_links;
    return xacReadNameInfo(state, names->m_name, info);
}

int xacGetNextName(SXacVectorNames *names, SXacNameInfo *info)
{
    SXacNameChunk chunk;
    SXacGlobals *state;
    int result;

    if (!info) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 3388);
        return -1;
    }
    if (!names) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 3391);
        return -1;
    }
    state = xacState();
    if (!state) {
        names->m_kind = 0;
        return -1;
    }
    if (names->m_kind != 4)
        return -1;
    xacLock(g_nextNameLock);
    if (names->m_mark != xacCheckMark()) {
        xacTrace(s_nextNameChanged);
        result = -1;
    } else {
        result = xacReadNameChunk(state, names->m_name, 3, &chunk);
        if (!result)
            result = xacReadNextName(state, names, info, &chunk);
    }
    xacUnlock(g_nextNameLock, 3424);
    if (result)
        names->m_kind = 0;
    return result;
}
