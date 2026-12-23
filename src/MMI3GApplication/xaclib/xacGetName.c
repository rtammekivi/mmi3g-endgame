/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
/* asmtree-syms: strncpy=0x0804b1ac strlen=0x0804cc08 */

#include "xacTrace.h"

extern const char s_nameSource[] __asm__("s_09433b14");
#define XAC_SOURCE_FILE s_nameSource

typedef struct {
    unsigned char m_type;
    char m_flags;
} SXacNameEntry;

typedef struct {
    int m_reserved0;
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
    char m_reserved68[132];
} SXacNameChunk;

typedef struct {
    int m_name;
    int m_type;
    int m_language;
    short m_parts[16];
    char m_text[224];
} SXacNameInfo;

extern char g_nameLock[] __asm__("d_094352a0");
extern const char s_nameLocked[] __asm__("s_094341e0");
extern const char s_nameBadPoi[] __asm__("s_09434208");
extern const char s_nameChanged[] __asm__("s_09434250");
extern const char s_nameBadText[] __asm__("s_09434278");

char *strncpy(char *destination, const char *source, unsigned size);
unsigned strlen(const char *text);
int xacNameIndex(unsigned name) __asm__("FUN_08282844");
int xacReadNameChunk(SXacGlobals *state, unsigned name, int parts, SXacNameChunk *chunk) __asm__("FUN_08278740");
int xacGetNameInfo(unsigned name, SXacNameInfo *info) __asm__("FUN_082799ec");
unsigned xacReadLong(const char *data) __asm__("FUN_08277f0a");
const unsigned char *xacUnpackName(const unsigned char *tokens, const unsigned char *data, int length,
                                   const char *prefix, char *text, int size) __asm__("FUN_08279074");
const unsigned char *xacSkipPoiDetails(SXacNameChunk *chunk, const SXacNameEntry *entry,
                                       const unsigned char *data) __asm__("FUN_082855e8");
int xacGetName(unsigned name, char *text, int size) __asm__("FUN_08279acc");

static inline const unsigned char *skipLinks(const unsigned char *data, int place)
{
    unsigned kind = place & 0xf0000000;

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
        do
            data += 2;
        while ((signed char)data[-2] < 0);
    } else if (kind == 0x10000000) {
        do
            data += 3;
        while ((signed char)data[-3] < 0);
    }
    return data;
}

int xacGetName(unsigned name, char *text, int size)
{
    SXacNameChunk chunk;
    SXacNameInfo info;
    int position;
    SXacGlobals *state;
    const SXacNameEntry *entry;
    const unsigned char *data;
    int index;
    int last;
    short count;
    short i;

    XAC_ASSERT(text, 2065);
    XAC_ASSERT(size > 0, 2066);
    if (!text)
        return -1;
    if (xacGetNameInfo(name, &info))
        return -1;
    if (size <= 223 || strlen(info.m_text) <= 222) {
        strncpy(text, info.m_text, size);
        text[size - 1] = 0;
        return 0;
    }
    state = xacState();
    if (!state)
        return -1;
    int mark;
    xacLock(g_nameLock);
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_nameLocked, name);
        goto failed;
    }
    if (xacReadNameChunk(state, name, 1, &chunk))
        goto failed;
    index = xacNameIndex(name);
    if (index < 0 || index >= chunk.m_count)
        goto failed;
    entry = chunk.m_entries + (index & ~15);
    data = chunk.m_texts + xacReadLong(chunk.m_blocks + (index >> 4) * 12 + 8);
    last = (chunk.m_count - 1) & ~15;
    count = index < last ? 16 : chunk.m_count - last;
    position = name & 15;
    if (position >= count)
        goto failed;
    for (i = 0; i <= position; i++) {
        data = xacUnpackName(chunk.m_tokens, data, entry->m_flags & 31, 0, state->m_reserved278c, 224);
        if (!data) {
            xacTrace(s_nameBadText, name);
            goto failed;
        }
        if ((name & 0xc0000000) == 0xc0000000) {
            data = xacSkipPoiDetails(&chunk, entry, data);
            if (!data) {
                xacTrace(s_nameBadPoi, name);
                goto failed;
            }
        } else {
            if ((unsigned char)entry->m_flags >> 6 & 1) {
                if (chunk.m_count > 0x10000)
                    data += 3;
                else
                    data += 2;
            }
            if (entry->m_flags < 0)
                data = skipLinks(data, chunk.m_place);
        }
        entry++;
    }
    strncpy(text, state->m_reserved278c, size);
    text[size - 1] = 0;
    if (mark != xacCheckMark()) {
        xacTrace(s_nameChanged, name);
        goto failed;
    }
    xacUnlock(g_nameLock, 2258);
    return 0;
failed:
    xacUnlock(g_nameLock, 2263);
    return -1;
}
