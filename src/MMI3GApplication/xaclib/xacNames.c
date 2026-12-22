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

typedef struct {
    short m_count;
    SXacNameInfo m_names[11];
    short m_parts[16];
} SXacNamePath;

typedef struct {
    char m_pad0[3852];
    int m_aliases[16];
} SXacAliasBlock;

extern char g_areaLock[] __asm__("d_0943524c");
extern char g_languageLock[] __asm__("d_094352c4");
extern char g_typeLock[] __asm__("d_094352e0");
extern char g_infoLock[] __asm__("d_09435284");
extern char g_firstLock[] __asm__("d_09435384");
extern char g_lastLock[] __asm__("d_094353ac");
extern char g_previousLock[] __asm__("d_094353d4");
extern char g_nextLock[] __asm__("d_094353fc");
extern char g_mainLock[] __asm__("d_0943541c");
extern char g_aliasLock[] __asm__("d_09435440");
extern char g_rangeLock[] __asm__("d_09435464");
extern const char s_firstLocked[] __asm__("s_09434764");
extern const char s_firstBadArea[] __asm__("s_09434794");
extern const char s_firstBadKind[] __asm__("s_094347c8");
extern const char s_firstChanged[] __asm__("s_09434800");
extern const char s_lastLocked[] __asm__("s_0943491c");
extern const char s_lastBadArea[] __asm__("s_0943494c");
extern const char s_lastBadKind[] __asm__("s_09434980");
extern const char s_lastChanged[] __asm__("s_094349b8");
extern const char s_previousLocked[] __asm__("s_09434ad0");
extern const char s_previousBadName[] __asm__("s_09434b00");
extern const char s_previousBadArea[] __asm__("s_09434b30");
extern const char s_previousBadKind[] __asm__("s_09434b64");
extern const char s_previousChanged[] __asm__("s_09434b9c");
extern const char s_nextLocked[] __asm__("s_09434cec");
extern const char s_nextBadName[] __asm__("s_09434d1c");
extern const char s_nextBadArea[] __asm__("s_09434d4c");
extern const char s_nextBadKind[] __asm__("s_09434d80");
extern const char s_nextChanged[] __asm__("s_09434db8");
extern const char s_mainLocked[] __asm__("s_09434f08");
extern const char s_mainBadName[] __asm__("s_09434f30");
extern const char s_mainChanged[] __asm__("s_09434f58");
extern const char s_aliasLocked[] __asm__("s_09434f80");
extern const char s_aliasNoBlock[] __asm__("s_09434fb0");
extern const char s_aliasChanged[] __asm__("s_09434fe0");
extern const char s_rangeLocked[] __asm__("s_09435010");
extern const char s_rangeChanged[] __asm__("s_09435048");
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
unsigned xacNameId(int place, int layer, int index) __asm__("FUN_082828dc");
int xacSearchCenterName(int center, const char *name, int mode, SXacNameInfo *found) __asm__("FUN_082830f4");
int xacNextFoundName(unsigned name, SXacNameInfo *found) __asm__("FUN_08279e80");
SXacAliasBlock *xacReadAliasBlock(SXacGlobals *state, int graph, unsigned name, int parts) __asm__("FUN_08279190");
int xacGetHigherArea(unsigned name, unsigned *area) __asm__("FUN_0827a864");
int xacGetNamePath(unsigned name, SXacNamePath *path) __asm__("FUN_0827a9f4");
int xacCompareNamePath(SXacNamePath *path, unsigned name) __asm__("FUN_0827ab28");
int xacFindNamePath(SXacNamePath *path, int center, unsigned *name) __asm__("FUN_0827ac20");
int xacGetFirstNameInArea(unsigned area, unsigned *name) __asm__("FUN_0827ad00");
int xacGetLastNameInArea(unsigned area, unsigned *name) __asm__("FUN_0827ae78");
int xacGetPreviousNameInArea(unsigned name, unsigned area, unsigned *previous) __asm__("FUN_0827afec");
int xacGetNextNameInArea(unsigned name, unsigned area, unsigned *next) __asm__("FUN_0827b1b8");
int xacGetMainName(unsigned name, unsigned *main) __asm__("FUN_0827b38c");
int xacGetNextAliasName(unsigned name, unsigned *alias) __asm__("FUN_0827b510");
int xacGetNameRange(unsigned name, unsigned *range) __asm__("FUN_0827b638");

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

int xacGetNamePath(unsigned name, SXacNamePath *path)
{
    SXacNameInfo info;
    unsigned area;
    unsigned kind;
    short i;
    short count;

    if (!path) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 2854);
        return -1;
    }
    kind = name & 0xf0000000;
    if (kind != 0 && kind != 0x80000000 && kind != 0x10000000)
        if (kind != 0x90000000)
            goto failed;
    if (xacGetNameInfo(name, &info))
        goto failed;
    for (i = 0; i < 16; i++)
        path->m_parts[i] = info.m_parts[i];
    path->m_names[0].m_name = name;
    path->m_names[0].m_type = info.m_type;
    path->m_names[0].m_language = info.m_language;
    if (xacNameText(name, path->m_names[0].m_text))
        goto failed;
    count = 1;
    if ((name & 0xf0000000) != 0x10000000) {
        for (; count < 11; count++) {
            if (xacGetHigherArea(name, &area))
                goto failed;
            if (!xacIsNameId(area))
                break;
            if (xacGetShortInfo(area, &path->m_names[count]))
                goto failed;
            if ((unsigned)path->m_names[count].m_type > 9)
                goto failed;
            name = area;
        }
    }
    path->m_count = count;
    return 0;
failed:
    path->m_count = 0;
    path->m_parts[0] = -1;
    return -1;
}

int xacCompareNamePath(SXacNamePath *path, unsigned name)
{
    SXacNameInfo info;
    int result;
    int i;

    if (!path)
        return -1;
    if (xacGetShortInfo(name, &info))
        return -1;
    if (path->m_count <= 0)
        return -1;
    if (!xacIsNameId(path->m_names[0].m_name))
        return -1;
    i = 0;
    result = xacCompareNames(&path->m_names[0], &info);
    if (result < 0)
        return -1;
    if (result == 1)
        return 2;
    if (result)
        return 1;
    while (1) {
        if (xacGetHigherArea(name, &name))
            return -1;
        i++;
        if (i >= path->m_count) {
            if (xacIsNameId(name))
                return 1;
            return 0;
        }
        if (!xacIsNameId(name))
            break;
        if (xacGetShortInfo(name, &info))
            return -1;
        result = xacCompareNames(&path->m_names[i], &info);
        if (result < 0)
            return -1;
        if (result > 0)
            break;
    }
    return 1;
}

int xacFindNamePath(SXacNamePath *path, int center, unsigned *name)
{
    SXacNameInfo found;
    int result;
    int missing;

    XAC_ASSERT(name, 2951);
    XAC_ASSERT(path, 2952);
    if (!name)
        return -1;
    if (!path)
        return -1;
    *name = XAC_NO_NAME;
    if (center < 0)
        return -1;
    if (path->m_count <= 0)
        return -1;
    if (!xacIsNameId(path->m_names[0].m_name))
        return -1;
    if (path->m_names[0].m_name & 0xf0000000)
        return -1;
    for (missing = xacSearchCenterName(center, path->m_names[0].m_text, 0, &found); !missing;
         missing = xacNextFoundName(found.m_name, &found)) {
        result = xacCompareNamePath(path, found.m_name);
        if ((unsigned short)result > 2)
            return -1;
        if (result == 0) {
            *name = found.m_name;
            return 0;
        }
        if (result == 2)
            break;
    }
    return 0;
}

int xacGetFirstNameInArea(unsigned area, unsigned *name)
{
    SXacNameChunk chunk;
    unsigned kind;
    int mark;
    int index;
    int areaIndex;

    if (!name) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 4270);
        return -1;
    }
    *name = XAC_NO_NAME;
    xacLock(g_firstLock);
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_firstLocked, area);
        goto failed;
    }
    if (xacReadNameChunk(0, area, 9, &chunk))
        goto failed;
    areaIndex = xacNameIndex(area);
    if (areaIndex < 0 || areaIndex >= chunk.m_count) {
        xacTrace(s_firstBadArea, area);
        goto failed;
    }
    kind = chunk.m_place & 0xf0000000;
    if (kind != 0x80000000 && kind != 0 && kind != 0x90000000) {
        xacTrace(s_firstBadKind, chunk.m_place, area);
        goto failed;
    }
    for (index = 0; index < chunk.m_count; index++) {
        if (xacIsInArea(&chunk, index, areaIndex)) {
            *name = xacNameId(chunk.m_place, chunk.m_layer, index);
            break;
        }
    }
    if (mark != xacCheckMark()) {
        xacTrace(s_firstChanged, area);
        goto failed;
    }
    xacUnlock(g_firstLock, 4317);
    return 0;
failed:
    *name = XAC_NO_NAME;
    xacUnlock(g_firstLock, 4323);
    return -1;
}

int xacGetLastNameInArea(unsigned area, unsigned *name)
{
    SXacNameChunk chunk;
    unsigned kind;
    int mark;
    int index;
    int areaIndex;

    if (!name) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 4437);
        return -1;
    }
    *name = XAC_NO_NAME;
    xacLock(g_lastLock);
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_lastLocked, area);
        goto failed;
    }
    if (xacReadNameChunk(0, area, 9, &chunk))
        goto failed;
    areaIndex = xacNameIndex(area);
    if (areaIndex < 0 || areaIndex >= chunk.m_count) {
        xacTrace(s_lastBadArea, area);
        goto failed;
    }
    kind = chunk.m_place & 0xf0000000;
    if (kind != 0x80000000 && kind != 0 && kind != 0x90000000) {
        xacTrace(s_lastBadKind, chunk.m_place, area);
        goto failed;
    }
    for (index = chunk.m_count - 1; index >= 0; index--) {
        if (xacIsInArea(&chunk, index, areaIndex)) {
            *name = xacNameId(chunk.m_place, chunk.m_layer, index);
            break;
        }
    }
    if (mark != xacCheckMark()) {
        xacTrace(s_lastChanged, area);
        goto failed;
    }
    xacUnlock(g_lastLock, 4484);
    return 0;
failed:
    *name = XAC_NO_NAME;
    xacUnlock(g_lastLock, 4490);
    return -1;
}

int xacGetPreviousNameInArea(unsigned name, unsigned area, unsigned *previous)
{
    SXacNameChunk chunk;
    unsigned kind;
    int mark;
    int index;
    int areaIndex;
    int i;

    if (!previous) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 4607);
        return -1;
    }
    *previous = XAC_NO_NAME;
    xacLock(g_previousLock);
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_previousLocked, name);
        goto failed;
    }
    if (xacReadNameChunk(0, name, 9, &chunk))
        goto failed;
    index = xacNameIndex(name);
    if (index < 0 || index >= chunk.m_count) {
        xacTrace(s_previousBadName, name);
        goto failed;
    }
    areaIndex = xacNameIndex(area);
    if (areaIndex < 0 || areaIndex >= chunk.m_count) {
        xacTrace(s_previousBadArea, area);
        goto failed;
    }
    kind = chunk.m_place & 0xf0000000;
    if (kind != 0x80000000 && kind != 0 && kind != 0x90000000) {
        xacTrace(s_previousBadKind, chunk.m_place, name);
        goto failed;
    }
    if (xacNamePlace(name) != xacNamePlace(area))
        goto failed;
    for (i = index - 1; i >= 0; i--) {
        if (xacIsInArea(&chunk, i, areaIndex)) {
            *previous = xacNameId(chunk.m_place, chunk.m_layer, i);
            break;
        }
    }
    if (mark != xacCheckMark()) {
        xacTrace(s_previousChanged, name);
        goto failed;
    }
    xacUnlock(g_previousLock, 4664);
    return 0;
failed:
    *previous = XAC_NO_NAME;
    xacUnlock(g_previousLock, 4670);
    return -1;
}

int xacGetNextNameInArea(unsigned name, unsigned area, unsigned *next)
{
    SXacNameChunk chunk;
    unsigned kind;
    int mark;
    int index;
    int areaIndex;
    int i;

    if (!next) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 4800);
        return -1;
    }
    *next = XAC_NO_NAME;
    xacLock(g_nextLock);
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_nextLocked, name);
        goto failed;
    }
    if (xacReadNameChunk(0, name, 9, &chunk))
        goto failed;
    index = xacNameIndex(name);
    if (index < 0 || index >= chunk.m_count) {
        xacTrace(s_nextBadName, name);
        goto failed;
    }
    areaIndex = xacNameIndex(area);
    if (areaIndex < 0 || areaIndex >= chunk.m_count) {
        xacTrace(s_nextBadArea, area);
        goto failed;
    }
    kind = chunk.m_place & 0xf0000000;
    if (kind != 0x80000000 && kind != 0 && kind != 0x90000000) {
        xacTrace(s_nextBadKind, chunk.m_place, name);
        goto failed;
    }
    if (xacNamePlace(name) != xacNamePlace(area))
        goto failed;
    for (i = index + 1; i < chunk.m_count; i++) {
        if (xacIsInArea(&chunk, i, areaIndex)) {
            *next = xacNameId(chunk.m_place, chunk.m_layer, i);
            break;
        }
    }
    if (mark != xacCheckMark()) {
        xacTrace(s_nextChanged, name);
        goto failed;
    }
    xacUnlock(g_nextLock, 4857);
    return 0;
failed:
    *next = XAC_NO_NAME;
    xacUnlock(g_nextLock, 4863);
    return -1;
}

int xacGetMainName(unsigned name, unsigned *main)
{
    SXacNameChunk chunk;
    int mark;
    int index;

    if (!main) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 4987);
        return -1;
    }
    *main = XAC_NO_NAME;
    xacLock(g_mainLock);
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_mainLocked, name);
        goto failed;
    }
    if ((name & 0xc0000000) == 0x40000000 || (name & 0xc0000000) == 0xc0000000 || (name & 0xf0000000) == 0x10000000) {
        *main = name;
    } else {
        SXacNameEntry *entry;
        if (xacReadNameChunk(0, name, 1, &chunk))
            goto failed;
        index = xacNameIndex(name);
        if (index < 0 || index >= chunk.m_count) {
            xacTrace(s_mainBadName, name);
            goto failed;
        }
        entry = xacEntry(&chunk, index);
        if (entry->m_flags >> 5 & 1) {
            if (xacReadNameChunk(0, name, 9, &chunk))
                goto failed;
            index = xacAreaOf(&chunk, index);
            *main = xacNameId(chunk.m_place, chunk.m_layer, index);
        } else
            *main = name;
    }
    if (mark != xacCheckMark()) {
        xacTrace(s_mainChanged, name);
        goto failed;
    }
    xacUnlock(g_mainLock, 5062);
    return 0;
failed:
    *main = XAC_NO_NAME;
    xacUnlock(g_mainLock, 5068);
    return -1;
}

int xacGetNextAliasName(unsigned name, unsigned *alias)
{
    SXacGlobals *state;
    SXacAliasBlock *block;
    int mark;
    int index;

    if (!alias) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 5094);
        return -1;
    }
    *alias = XAC_NO_NAME;
    state = xacState();
    if (!state)
        return -1;
    xacLock(g_aliasLock);
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_aliasLocked, name);
        goto failed;
    }
    block = xacReadAliasBlock(state, 0, name, 8);
    if (!block) {
        xacTrace(s_aliasNoBlock, name);
        goto failed;
    }
    index = name & 15;
    *alias = xacNamePlace(xacNamePlace(name)) | xacNameIndex(block->m_aliases[index]);
    if (mark != xacCheckMark()) {
        xacTrace(s_aliasChanged, name);
        goto failed;
    }
    xacUnlock(g_aliasLock, 5134);
    return 0;
failed:
    *alias = XAC_NO_NAME;
    xacUnlock(g_aliasLock, 5140);
    return -1;
}

int xacGetNameRange(unsigned name, unsigned *range)
{
    SXacNameChunk chunk;
    int mark;

    if (!range) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 5164);
        return -1;
    }
    xacLock(g_rangeLock);
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_rangeLocked, name);
        goto failed;
    }
    if (xacReadNameChunk(0, name, 1, &chunk))
        goto failed;
    if (!chunk.m_count)
        goto failed;
    range[0] = xacNamePlace(name) | xacNameIndex(0);
    range[1] = xacNamePlace(name) | xacNameIndex(chunk.m_count - 1);
    if (mark != xacCheckMark()) {
        xacTrace(s_rangeChanged, name);
        goto failed;
    }
    xacUnlock(g_rangeLock, 5193);
    return 0;
failed:
    range[0] = XAC_NO_NAME;
    range[1] = XAC_NO_NAME;
    xacUnlock(g_rangeLock, 5201);
    return -1;
}
