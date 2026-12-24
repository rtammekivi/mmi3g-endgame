/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

#include "xacNameTables.h"
#include "xacTrace.h"

extern const char s_nameSource[] __asm__("s_09433b14");
#define XAC_SOURCE_FILE s_nameSource
#define XAC_NO_NAME 0x3ffff

typedef struct {
    unsigned char m_type;
    char m_flags;
} SXacNameEntry;

typedef struct {
    unsigned char m_language;
    unsigned char m_type;
} SXacNameKind;

typedef struct {
    unsigned m_parts;
    int m_4;
    int m_place;
    short m_layer;
    char m_reserved14[6];
    const char *m_blocks;
    char m_reserved24[8];
    const SXacNameEntry *m_entries;
    char m_reserved36[8];
    const unsigned char *m_tokens;
    char m_reserved48[8];
    const unsigned char *m_texts;
    char m_reserved60[4];
    int m_count;
    char m_reserved68[40];
    const SXacNameKind *m_types;
    char m_reserved112[4];
    unsigned char m_typeCount;
    char m_reserved117[83];
} SXacNameChunk;

extern const short g_partsOfKind[] __asm__("d_09435258");
extern const char s_badKind[] __asm__("s_09433f30");
extern const char s_noChunk[] __asm__("s_09433f5c");
extern const char s_badIndex[] __asm__("s_09433f8c");
extern const char s_locked[] __asm__("s_09433fbc");
extern const char s_noBlock[] __asm__("s_09433fec");
extern const char s_badPoi[] __asm__("s_09434028");
extern const char s_badNumber[] __asm__("s_09434078");
extern const char s_badText[] __asm__("s_094340ac");
extern const char s_badType[] __asm__("s_094340f0");

int xacGetNameKind(unsigned name) __asm__("FUN_08282770");
int xacNameIndex(unsigned name) __asm__("FUN_08282844");
unsigned xacNameId(int place, int layer, int index) __asm__("FUN_082828dc");
int xacReadNameChunk(SXacGlobals *state, unsigned name, int parts, SXacNameChunk *chunk) __asm__("FUN_08278740");
int xacAreaOf(SXacNameChunk *chunk, int index) __asm__("FUN_08278cd0");
unsigned xacReadLong(const char *data) __asm__("FUN_08277f0a");
void xacClearNameCache(SXacNameCache *cache) __asm__("FUN_0827d094");
SXacNameBlock *xacGetNameBlock(SXacNameCache *cache, unsigned block) __asm__("FUN_0827d0f4");
const unsigned char *xacUnpackName(const unsigned char *tokens, const unsigned char *data, int length,
                                   const char *prefix, char *text, int size) __asm__("FUN_08279074");
const unsigned char *xacSkipPoiDetails(SXacNameChunk *chunk, const SXacNameEntry *entry,
                                       const unsigned char *data) __asm__("FUN_082855e8");
SXacNameBlock *xacReadNameBlock(SXacGlobals *state, SXacNameChunk *chunk, unsigned name,
                                unsigned parts) __asm__("FUN_08279190");

static inline int lacksPart(unsigned parts, int part)
{
    return !(parts >> part & 1);
}

static inline int lacksEntries(SXacNameChunk *chunk)
{
    return !(chunk->m_parts >> 3 & 1);
}

static inline short partsOfName(unsigned name)
{
    int kind = xacGetNameKind(name);

    if ((unsigned short)(kind - 1) > 9) {
        xacTrace(s_badKind, name);
        return 0;
    }
    return g_partsOfKind[kind];
}

static inline short readKind(unsigned kind, SXacNameChunk *chunk, int *language, int *type)
{
    if (!chunk)
        return -1;
    if (!language)
        return -1;
    if (!type)
        return -1;
    if (chunk->m_types) {
        XAC_ASSERT(kind < chunk->m_typeCount, 3253);
        if (kind >= chunk->m_typeCount)
            return -1;
        *language = chunk->m_types[kind].m_language;
        *type = chunk->m_types[kind].m_type;
    } else {
        *language = kind >> 4;
        *type = kind & 15;
    }
    return 0;
}

SXacNameBlock *xacReadNameBlock(SXacGlobals *state, SXacNameChunk *chunk, unsigned name, unsigned parts)
{
    SXacNameChunk read;
    unsigned chunkParts = 1;
    short count;
    short i;
    const SXacNameEntry *entry;
    int index;
    SXacNameBlock *block;
    SXacNameCache *cache;
    const unsigned char *data;
    int allowed;
    int mark;
    int last;

    if (!state)
        return 0;
    allowed = partsOfName(name);
    if (!allowed)
        goto failed;
    if (parts & ~allowed)
        parts &= allowed;
    if (parts & 0x30)
        chunkParts = 9;
    if (!chunk || (xacHasPart(chunkParts, 3) && lacksEntries(chunk))) {
        chunk = &read;
        if (xacReadNameChunk(state, name, chunkParts, &read)) {
            xacTrace(s_noChunk, name);
            goto failed;
        }
    }
    index = xacNameIndex(name);
    if (index < 0 || index >= chunk->m_count) {
        if (index == chunk->m_count)
            goto failed;
        xacTrace(s_badIndex, name);
        goto failed;
    }
    cache = &state->m_names;
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_locked, name);
        goto failed;
    }
    if (mark != state->m_layer) {
        state->m_layer = mark;
        xacClearNameCache(cache);
    }
    block = xacGetNameBlock(cache, name);
    if (!block) {
        xacTrace(s_noBlock, name);
        goto failed;
    }
    parts &= ~block->m_parts;
    if (parts & 0x1c8)
        parts |= 1;
    if (xacHasPart(parts, 0))
        parts |= 0x40;
    if (parts) {
        entry = chunk->m_entries + (index & ~15);
        data = chunk->m_texts + xacReadLong(chunk->m_blocks + (index >> 4) * 12 + 8);
        last = (chunk->m_count - 1) & ~15;
        count = index < last ? 16 : chunk->m_count - last;
        block->m_count = count;
        for (i = 0; i < count; i++, entry++) {
            if (xacHasPart(parts, 1) || xacHasPart(parts, 2)) {
                if (readKind(entry->m_type, chunk, &block->m_languages[i], &block->m_types[i]))
                    goto badType;
                block->m_parts |= 6;
            }
            if (xacHasPart(parts, 3))
                block->m_aliases[i] = XAC_NO_NAME;
            if (xacHasPart(parts, 5) || xacHasPart(parts, 4)) {
                int area = xacAreaOf(chunk, (index & ~15) + i);
                if (lacksPart((unsigned char)entry->m_flags, 5)) {
                    block->m_ownAreas[i] = XAC_NO_NAME;
                    block->m_areas[i] = xacNameId(chunk->m_place, chunk->m_layer, area);
                } else {
                    block->m_ownAreas[i] = xacNameId(chunk->m_place, chunk->m_layer, area);
                    area = xacAreaOf(chunk, area);
                    block->m_areas[i] = xacNameId(chunk->m_place, chunk->m_layer, area);
                }
            }
            if (xacHasPart(parts, 8)) {
                block->m_links[i][0] = chunk->m_layer;
                block->m_links[i][1] = -1;
            }
            if (xacHasPart(parts, 6))
                block->m_linkData[i] = 0;
            if (xacHasPart(parts, 0)) {
                if (i == 0)
                    data = xacUnpackName(chunk->m_tokens, data, 0, 0, block->m_texts[0], 224);
                else
                    data = xacUnpackName(chunk->m_tokens, data, entry->m_flags & 31, block->m_texts[i - 1],
                                         block->m_texts[i], 224);
                if (!data)
                    goto badText;
                if ((name & 0xc0000000) == 0xc0000000) {
                    block->m_types[i] = -1;
                    block->m_languages[i] = 0;
                    data = xacSkipPoiDetails(chunk, entry, data);
                    if (!data) {
                        xacTrace(s_badPoi, name);
                        return 0;
                    }
                } else {
                    if ((unsigned char)entry->m_flags >> 6 & 1) {
                        if ((name & 0xf0000000) != 0x10000000) {
                            if (xacHasPart(parts, 3)) {
                                int alias;
                                if (chunk->m_count > 0x10000) {
                                    alias = *data++ & 3;
                                    alias = alias << 8 | *data++;
                                    alias = alias << 8 | *data++;
                                } else {
                                    alias = *data++;
                                    alias = alias << 8 | *data++;
                                }
                                block->m_aliases[i] = xacNameId(chunk->m_place, chunk->m_layer, alias);
                            } else {
                                if (chunk->m_count > 0x10000)
                                    data += 3;
                                else
                                    data += 2;
                            }
                        }
                    } else if (xacHasPart(parts, 3)) {
                        block->m_aliases[i] = XAC_NO_NAME;
                    }
                    if (entry->m_flags < 0) {
                        unsigned kind;
                        if (xacHasPart(parts, 6))
                            block->m_linkData[i] = data;
                        kind = chunk->m_place & 0xf0000000;
                        if (kind == 0x80000000) {
                            unsigned isMore;
                            do {
                                unsigned size;
                                isMore = (signed char)*data < 0;
                                size = *data & 127;
                                if (size <= 125)
                                    data++;
                                else if (size == 126)
                                    data += 2;
                                else if (size == 127)
                                    data += 3;
                            } while (isMore);
                        } else if (kind == 0) {
                            if (parts >> 8 & 1) {
                                short links = 0;
                                unsigned char high;
                                do {
                                    int link;
                                    high = *data++;
                                    link = (high & 127) << 8 | *data++;
                                    if (links < 16)
                                        block->m_links[i][links++] = link;
                                } while ((signed char)high < 0);
                                if (links < 16)
                                    block->m_links[i][links] = -1;
                            } else {
                                signed char high;
                                do {
                                    high = *data;
                                    data += 2;
                                } while (high < 0);
                            }
                        } else if (kind == 0x10000000) {
                            signed char high;
                            do {
                                high = *data;
                                data += 3;
                            } while (high < 0);
                        }
                    }
                }
            }
        }
        block->m_parts |= parts;
    }
    i = name & 15;
    if (block->m_count > i)
        return block;
    xacTrace(s_badNumber, name);
    return 0;
badText:
    xacTrace(s_badText, name);
    return 0;
badType:
    xacTrace(s_badType, name);
failed:
    return 0;
}
