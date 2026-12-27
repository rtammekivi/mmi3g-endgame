/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

#include "xacTrace.h"

extern const char s_nameSource[] __asm__("s_09433b14");
#define XAC_SOURCE_FILE s_nameSource

typedef struct {
    unsigned char m_type;
    unsigned char m_flags;
} SXacNameEntry;

typedef struct {
    unsigned char m_language;
    unsigned char m_type;
} SXacNameKind;

typedef struct {
    char m_pad0[32];
    const SXacNameEntry *m_entries;
    char m_pad36[108 - 36];
    const SXacNameKind *m_types;
    char m_pad112[4];
    unsigned char m_typeCount;
} SXacNameChunk;

int xacTypeOf(int index, SXacNameChunk *chunk) __asm__("FUN_08279ec8");

static inline int xacTypeIndex(unsigned char type)
{
    return type;
}

int xacTypeOf(int index, SXacNameChunk *chunk)
{
    const SXacNameEntry *entry;
    if (!chunk)
        return -1;
    entry = chunk->m_entries;
    entry += index;
    if (!chunk->m_types)
        return entry->m_type & 15;
    XAC_ASSERT(xacTypeIndex(entry->m_type) < (unsigned)chunk->m_typeCount, 3166);
    return chunk->m_types[xacTypeIndex(entry->m_type)].m_type;
}
