/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

#include "xacTrace.h"

extern const char s_nameSource[] __asm__("s_09433b14");
#define XAC_SOURCE_FILE s_nameSource
#define XAC_NO_NAME 0x3ffff

typedef struct {
    unsigned char m_type;
    unsigned char m_flags;
} SXacNameEntry;

typedef struct {
    int m_reserved0[2];
    unsigned m_type;
    short m_chunk;
    short m_reserved14[9];
    const SXacNameEntry *m_entries;
    int m_reserved36[7];
    int m_count;
    int m_reserved68[33];
} SXacNameChunk;

extern char g_areaLock[] __asm__("d_0943535c");
extern const char s_locked[] __asm__("s_094346a4");
extern const char s_wrongType[] __asm__("s_094346d4");
extern const char s_wrongNumber[] __asm__("s_09434704");
extern const char s_changed[] __asm__("s_09434734");
int xacReadNameChunk(SXacGlobals *state, unsigned name, int parts, SXacNameChunk *chunk) __asm__("FUN_08278740");
int xacNameIndex(unsigned name) __asm__("FUN_08282844");
int xacAreaOf(SXacNameChunk *chunk, int index) __asm__("FUN_08278cd0");
unsigned xacNameId(unsigned type, int area, int number) __asm__("FUN_082828dc");

static inline int xacIsMain(const SXacNameEntry *entry)
{
    return (entry->m_flags >> 5 ^ 1) & 1;
}

static inline short xacFindParent(unsigned name, unsigned *parent)
{
    SXacNameChunk chunk;
    const SXacNameEntry *entry;
    int index;
    int area;
    unsigned type;
    if (!parent) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 4144);
        goto failed;
    }
    type = name & 0xf0000000;
    if (type != 0x80000000 && type != 0 && type != 0x90000000) {
        xacTrace(s_wrongType, name);
        *parent = XAC_NO_NAME;
        goto failed;
    }
    if (xacReadNameChunk(0, name, 9, &chunk))
        goto failed;
    index = xacNameIndex(name);
    if (index < 0 || index >= chunk.m_count) {
        xacTrace(s_wrongNumber, name);
        goto failed;
    }
    entry = chunk.m_entries + index;
    area = xacAreaOf(&chunk, index);
    if (xacIsMain(entry))
        *parent = xacNameId(chunk.m_type, chunk.m_chunk, area);
    else {
        area = xacAreaOf(&chunk, area);
        *parent = xacNameId(chunk.m_type, chunk.m_chunk, area);
    }
    return 0;
failed:
    return -1;
}

int xacGetParentName(unsigned name, unsigned *parent) __asm__("FUN_0827a864");

int xacGetParentName(unsigned name, unsigned *parent)
{
    int mark;

    xacLock(g_areaLock);
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_locked, name);
        goto failed;
    }
    if (xacFindParent(name, parent))
        goto failed;
    if (mark != xacCheckMark()) {
        xacTrace(s_changed, name);
        goto failed;
    }
    xacUnlock(g_areaLock, 4235);
    return 0;
failed:
    xacUnlock(g_areaLock, 4240);
    return -1;
}
