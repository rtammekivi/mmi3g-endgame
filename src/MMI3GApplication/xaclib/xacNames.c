/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: strncpy=0x0804b1ac */

#include "xacTrace.h"

char *strncpy(char *destination, const char *source, unsigned size);

extern const char s_nameSource[] __asm__("s_09433b14");
#define XAC_SOURCE_FILE s_nameSource
#define XAC_NO_NAME 0x3ffff

typedef struct {
    unsigned char m_type;
    unsigned char m_flags;
} SXacNameEntry;

typedef struct {
    unsigned char m_language;
    unsigned char m_type;
} SXacNameKind;

typedef struct {
    int m_0;
    int m_4;
    int m_place;
    short m_layer;
    char m_pad14[32 - 14];
    SXacNameEntry *m_entries;
    char m_pad36[64 - 36];
    int m_count;
    const char *m_areas;
    char m_pad72[108 - 72];
    SXacNameKind *m_types;
    char m_pad112[4];
    unsigned char m_typeCount;
    char m_pad117[200 - 117];
} SXacNameChunk;

typedef struct {
    int m_name;
    int m_type;
    int m_language;
    short m_parts[16];
    char m_text[224];
} SXacNameInfo;

extern char g_areaLock[] __asm__("d_0943524c");
extern char g_languageLock[] __asm__("d_094352c4");
extern char g_typeLock[] __asm__("d_094352e0");
extern char g_infoLock[] __asm__("d_09435284");
extern const char s_badName[] __asm__("s_09433b68");
extern const char s_badArea[] __asm__("s_09433b94");
extern const char s_areaLocked[] __asm__("s_09433bc4");
extern const char s_areaChanged[] __asm__("s_09433bf4");
extern const char s_skipBadCode[] __asm__("s_09433e50");
extern const char s_skipEmptyToken[] __asm__("s_09433e78");
extern const char s_unpackTooLong[] __asm__("s_09433ea0");
extern const char s_unpackEmptyToken[] __asm__("s_09433ed8");
extern const char s_unpackBadCode[] __asm__("s_09433f04");
extern const char s_infoNoData[] __asm__("s_0943416c");
extern const char s_infoLocked[] __asm__("s_09434190");
extern const char s_infoChanged[] __asm__("s_094341b8");
extern const char s_languageLocked[] __asm__("s_0943437c");
extern const char s_languageBadName[] __asm__("s_094343a8");
extern const char s_languageChanged[] __asm__("s_094343d4");
extern const char s_typeBadName[] __asm__("s_09434400");
extern const char s_typeLocked[] __asm__("s_09434428");
extern const char s_typeChanged[] __asm__("s_09434450");

int xacIsNameId(unsigned name) __asm__("FUN_08282790");
int xacNameIndex(unsigned name) __asm__("FUN_08282844");
int xacNamePlace(unsigned name) __asm__("FUN_0828288c");
int xacReadNameChunk(int graph, unsigned name, int parts, SXacNameChunk *chunk) __asm__("FUN_08278740");
int xacCompareText(const char *a, const char *b) __asm__("FUN_08277bd8");
int xacNameText(unsigned name, char *text) __asm__("FUN_08279de8");

int xacAreaOf(SXacNameChunk *chunk, int index) __asm__("FUN_08278cd0");
int xacIsInArea(SXacNameChunk *chunk, int index, int area) __asm__("FUN_08278d68");
int xacCheckArea(unsigned name, unsigned area) __asm__("FUN_08278e2c");
int xacIsNameInArea(unsigned name, unsigned area) __asm__("FUN_08278f28");
const unsigned char *xacSkipName(const unsigned char *tokens, const unsigned char *data) __asm__("FUN_08278fc8");
const unsigned char *xacUnpackName(const unsigned char *tokens, const unsigned char *data, int length,
                                   const char *prefix, char *text, int size) __asm__("FUN_08279074");
int xacReadNameInfo(SXacGlobals *state, unsigned name, SXacNameInfo *info) __asm__("FUN_082798e8");
int xacGetNameInfo(unsigned name, SXacNameInfo *info) __asm__("FUN_082799ec");
int xacCompareNames(SXacNameInfo *a, SXacNameInfo *b) __asm__("FUN_08279e04");
int xacTypeOf(int index, SXacNameChunk *chunk) __asm__("FUN_08279ec8");
int xacGetNameLanguage(unsigned name, int *language) __asm__("FUN_08279f2c");
int xacReadNameType(unsigned name, int *type) __asm__("FUN_0827a060");
int xacGetNameType(unsigned name, int *type) __asm__("FUN_0827a0f0");
int xacGetShortInfo(unsigned name, SXacNameInfo *info) __asm__("FUN_0827a190");
int xacCompareRanks(const unsigned char *a, const unsigned char *b) __asm__("FUN_0827a1ec");

static inline SXacNameEntry *xacEntry(SXacNameChunk *chunk, int index)
{
    SXacNameEntry *entry = chunk->m_entries;
    entry += index;
    return entry;
}

int xacIsInArea(SXacNameChunk *chunk, int index, int area)
{
    if (!chunk) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 801);
        return 0;
    }
    if (xacEntry(chunk, index)->m_flags >> 5 & 1)
        index = xacAreaOf(chunk, index);
    if (xacEntry(chunk, area)->m_flags >> 5 & 1)
        area = xacAreaOf(chunk, area);
    while (index != XAC_NO_NAME) {
        if (index >= chunk->m_count)
            xacAssertFailed(0, XAC_SOURCE_FILE, 829);
        if (index == area)
            return 1;
        index = xacAreaOf(chunk, index);
    }
    return 0;
}

int xacCheckArea(unsigned name, unsigned area)
{
    SXacNameChunk chunk;
    unsigned kind;
    int index;
    int areaIndex;

    if (!xacIsNameId(name))
        return -1;
    if (xacIsNameId(area)) {
        kind = name & 0xf0000000;
        if (kind != 0x80000000 && kind != 0 && kind != 0x90000000)
            return -1;
        if (xacNamePlace(name) != xacNamePlace(area))
            return -1;
        if (xacReadNameChunk(0, name, 9, &chunk))
            return -1;
        index = xacNameIndex(name);
        if (index < 0 || index >= chunk.m_count) {
            xacTrace(s_badName, name);
            return -1;
        }
        areaIndex = xacNameIndex(area);
        if (areaIndex < 0 || areaIndex >= chunk.m_count) {
            xacTrace(s_badArea, area);
            return -1;
        }
        if (xacIsInArea(&chunk, index, areaIndex))
            return 0;
    }
    return -1;
}

int xacIsNameInArea(unsigned name, unsigned area)
{
    int mark;

    xacLock(g_areaLock);
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_areaLocked, name);
        goto failed;
    }
    if (xacCheckArea(name, area))
        goto failed;
    if (mark != xacCheckMark()) {
        xacTrace(s_areaChanged, name);
        goto failed;
    }
    xacUnlock(g_areaLock, 961);
    return 1;
failed:
    xacUnlock(g_areaLock, 966);
    return 0;
}

const unsigned char *xacSkipName(const unsigned char *tokens, const unsigned char *data)
{
    int code;

    if (!tokens)
        return 0;
    if (!data)
        return 0;
    while (1) {
        code = *data++;
        if (code == 1) {
            if (*data++ == 2)
                return data;
        } else if (code == 2) {
            return data;
        } else if (code == 3) {
            int count = *data++;
            for (; count > 0; count--)
                if (*data++ == 2)
                    return data;
        } else {
            const unsigned char *token;
            code -= 6;
            if (code < 0) {
                xacTrace(s_skipBadCode);
                return 0;
            }
            token = tokens + code * 10;
            code = *token++;
            if (!code) {
                xacTrace(s_skipEmptyToken);
                return 0;
            }
            do {
                if (code == 2)
                    return data;
                code = *token++;
            } while (code);
        }
    }
}

const unsigned char *xacUnpackName(const unsigned char *tokens, const unsigned char *data, int length,
                                   const char *prefix, char *text, int size)
{
    int code;
    int total;
    char *out;

    if (!tokens)
        return 0;
    if (!data)
        return 0;
    if (!text)
        return 0;
    out = text;
    total = length;
    if (total >= size) {
        xacTrace(s_unpackTooLong);
        return 0;
    }
    if (length) {
        if (!prefix)
            out += length;
        else
            for (; length > 0; length--)
                *out++ = *prefix++;
        if (!out[-1])
            goto done;
    }
    while (1) {
        code = *data++;
        if (code == 1) {
            code = *data++;
            if (code == 2)
                break;
            total++;
            *out = code;
            if (total < size)
                out++;
        } else if (code == 2) {
            break;
        } else if (code == 3) {
            length = *data++;
            for (; length > 0; length--) {
                code = *data++;
                if (code == 2)
                    goto done;
                total++;
                *out = code;
                if (total < size)
                    out++;
            }
        } else if (code > 5) {
            const unsigned char *token;
            token = tokens + code * 10 - 60;
            code = *token++;
            if (!code) {
                xacTrace(s_unpackEmptyToken);
                return 0;
            }
            do {
                if (code == 2)
                    goto done;
                total++;
                *out = code;
                if (total < size)
                    out++;
                code = *token++;
            } while (code);
        } else {
            xacTrace(s_unpackBadCode);
            return 0;
        }
    }
done:
    *out = 0;
    return data;
}

int xacGetNameInfo(unsigned name, SXacNameInfo *info)
{
    SXacGlobals *state = xacState();
    int mark;

    if (!state) {
        xacTrace(s_infoNoData, name);
        return -1;
    }
    XAC_ASSERT(info, 2365);
    xacLock(g_infoLock);
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_infoLocked, name);
        goto failed;
    }
    if (xacReadNameInfo(state, name, info))
        goto failed;
    if (mark != xacCheckMark()) {
        xacTrace(s_infoChanged, name);
        goto failed;
    }
    xacUnlock(g_infoLock, 2385);
    return 0;
failed:
    xacUnlock(g_infoLock, 2390);
    return -1;
}

int xacCompareNames(SXacNameInfo *a, SXacNameInfo *b)
{
    XAC_ASSERT(a, 2691);
    XAC_ASSERT(b, 2692);
    if (!a)
        return -1;
    if (!b)
        return -1;
    if (xacCompareText(a->m_text, b->m_text))
        return 1;
    if (a->m_type != b->m_type)
        return 2;
    if (a->m_language != b->m_language)
        return 3;
    return 0;
}

static inline int xacLanguageOf(int index, SXacNameChunk *chunk)
{
    SXacNameEntry *entry = xacEntry(chunk, index);

    if (chunk->m_types) {
        XAC_ASSERT(entry->m_type < chunk->m_typeCount, 3209);
        return chunk->m_types[entry->m_type].m_language;
    }
    return entry->m_type >> 4;
}

int xacGetNameLanguage(unsigned name, int *language)
{
    SXacNameChunk chunk;
    int mark;
    int index;

    if (!language) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 3378);
        return -1;
    }
    xacLock(g_languageLock);
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_languageLocked, name);
        goto failed;
    }
    if (xacReadNameChunk(0, name, 1, &chunk))
        goto failed;
    index = xacNameIndex(name);
    if (index < 0 || index >= chunk.m_count) {
        xacTrace(s_languageBadName, name);
        goto failed;
    }
    *language = xacLanguageOf(index, &chunk);
    if (mark != xacCheckMark()) {
        xacTrace(s_languageChanged, name);
        goto failed;
    }
    xacUnlock(g_languageLock, 3410);
    return 0;
failed:
    xacUnlock(g_languageLock, 3415);
    return -1;
}

int xacReadNameType(unsigned name, int *type)
{
    SXacNameChunk chunk;
    int index;

    if (!type) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 3288);
        return -1;
    }
    if (xacReadNameChunk(0, name, 1, &chunk))
        return -1;
    index = xacNameIndex(name);
    if (index < 0 || index >= chunk.m_count) {
        xacTrace(s_typeBadName, name);
        return -1;
    }
    *type = xacTypeOf(index, &chunk);
    return 0;
}

int xacGetNameType(unsigned name, int *type)
{
    int mark;

    xacLock(g_typeLock);
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_typeLocked, name);
        goto failed;
    }
    if (xacReadNameType(name, type))
        goto failed;
    if (mark != xacCheckMark()) {
        xacTrace(s_typeChanged, name);
        goto failed;
    }
    xacUnlock(g_typeLock, 3348);
    return 0;
failed:
    xacUnlock(g_typeLock, 3353);
    return -1;
}

int xacGetShortInfo(unsigned name, SXacNameInfo *info)
{
    if (!info)
        return -1;
    info->m_name = name;
    if (xacGetNameType(name, &info->m_type))
        return -1;
    if (xacGetNameLanguage(name, &info->m_language))
        return -1;
    if (xacNameText(name, info->m_text))
        return -1;
    return 0;
}

int xacCompareRanks(const unsigned char *a, const unsigned char *b)
{
    if (!a)
        return 0;
    if (!b)
        return 0;
    if (a[1] < b[1])
        return -1;
    if (a[1] > b[1])
        return 1;
    if (a[2] < b[2])
        return -1;
    if (a[2] > b[2])
        return 1;
    if (a[3] < b[3])
        return -1;
    return a[3] > b[3];
}
