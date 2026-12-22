/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
/* asmtree-syms: strcmp=0x0804bcd4 */

#include "xacEndian.h"
#include "xacNameTables.h"
#include "xacTrace.h"

int strcmp(const char *a, const char *b);

typedef struct {
    int m_language;
    int m_length;
    char m_characters[256][2];
} SXacText;

typedef struct {
    const char *m_table;
    const char *m_entries;
    int m_count;
} SXacCountryIndex;

typedef struct {
    int m_country;
    int m_index;
} SXacCountryIterator;

typedef struct {
    int m_id;
    char m_reserved4[0xf42 - 4];
    short m_count;
} SXacNameList;

extern const char s_noCountry[] __asm__("s_0945aef0");
extern const char s_countryFailed[] __asm__("s_09437200");
extern const char s_centerBeginCheck[] __asm__("s_09438084");
extern const char s_centerEndCheck[] __asm__("s_094380c0");
extern const char s_townBeginCheck[] __asm__("s_094380fc");
extern const char s_townEndCheck[] __asm__("s_0943813c");
extern char g_countryNameMutex[] __asm__("d_0945af78");
extern char g_countryTextMutex[] __asm__("d_0945afd0");
extern char g_textMutex[] __asm__("d_09437ff4");
extern char g_centerMutex[] __asm__("d_09438210");
extern char g_townMutex[] __asm__("d_09438230");
extern const short *g_characterTypes __asm__("d_09a610f0");

unsigned xacReadLong(const char *data) __asm__("FUN_08277f0a");
unsigned xacReadNumber(const char *data, int size) __asm__("FUN_08277f3c");
int xacGetStreetChunkCount(void) __asm__("FUN_0827e7f8");
const char *xacCountryTable(void) __asm__("FUN_08285d4c");
const char *xacCountryEntries(const char *table) __asm__("FUN_08285e28");
int xacCountCountryTexts(const char *table) __asm__("FUN_08285e50");
int xacIsCountryTextValid(const SXacCountryIterator *iterator, int *valid) __asm__("FUN_08285e70");
int xacNextCountryText(SXacCountryIterator *iterator) __asm__("FUN_08285f04");
int xacFirstCountryText(const int *country, SXacCountryIterator *iterator) __asm__("FUN_08285f40");
int xacGetCountryName(const int *country, char *name) __asm__("FUN_0828604c");
int xacGetCountryTextId(const SXacCountryIterator *iterator, int *id) __asm__("FUN_08286198");
int xacFindCountryText(const int *language, const int *country, int *id) __asm__("FUN_08286234");
int xacFollowingCountry(const char *table, int country) __asm__("FUN_082862c8");
int xacFindCountry(int *country, const char *name) __asm__("FUN_082863f8");
void xacCopyCountryCode(char *to, const char *from, int size) __asm__("FUN_08285d70");
const char *xacFindCountryCode(const char *table, int country) __asm__("FUN_08285fe8");
void xacGetCountryCode(const char *table, int country, char *code) __asm__("FUN_082860f0");
int xacCountCountries(const char *table) __asm__("FUN_08285d9c");
int xacClearCountry(int *country) __asm__("FUN_08285cf4");
int xacGetIteratorCountry(const int *iterator, int *country) __asm__("FUN_08285d0e");
int xacIsCountryValid(const int *iterator, int *valid) __asm__("FUN_08285dbc");
int xacFirstCountry(int *iterator) __asm__("FUN_08286330");
int xacNextCountry(int *iterator) __asm__("FUN_08286384");
int xacClearTextId(int *id) __asm__("FUN_08282594");
int xacSetTextId(int *id, int value) __asm__("FUN_082825ae");
int xacGetTextCountry(const int *id, int *country) __asm__("FUN_082826f0");
int xacEncodeUtf8(const unsigned char *character, unsigned char *string, int size, int *used) __asm__("FUN_082864f2");
int xacGetTextLength(const SXacText *text, int *length) __asm__("FUN_08282940");
int xacGetCharacter(const SXacText *text, int index, char *character) __asm__("FUN_0828298c");
int xacToUtf8(const SXacText *text, char *string, int size) __asm__("FUN_082829b8");
int xacClearText(SXacText *text) __asm__("FUN_08282b30");
int xacFromString(SXacText *text, const char *string) __asm__("FUN_08282b70");
const char *xacStringChunk(void) __asm__("FUN_08282c04");
int xacGetStringSize(const char *chunk) __asm__("FUN_08282c28");
int xacReadText(SXacText *text, int offset) __asm__("FUN_08282c48");
int xacNameId(unsigned type, int number, int part) __asm__("FUN_082828dc");
int xacSearchName(SXacGlobals *state, int id, const char *name, int mode, SXacNameList *list) __asm__("FUN_08282cfc");
int xacSearchCenterName(int center, const char *name, int mode, SXacNameList *list) __asm__("FUN_082830f4");
int xacSearchTownName(int town, const char *name, int mode, SXacNameList *list) __asm__("FUN_082831e0");
int xacGetStreetKind(const char *data, int street, unsigned short *kind) __asm__("FUN_08280984");
int xacGetStreetCountry(int street) __asm__("FUN_0828091c");
const char *xacGetStreetBlock(int street, int part) __asm__("FUN_08eb3bc4");
int xacGetBlockCountry(const char *block) __asm__("FUN_082808cc");

static inline void xacEndName(int size, char *name)
{
    while (size > 0 && !(g_characterTypes[*name] & 0x144)) {
        name++;
        size--;
    }
    *name = 0;
}

int xacGetCountryName(const int *country, char *name)
{
    const char *code;
    if (!country)
        return -1;
    xacLock(g_countryNameMutex);
    code = xacFindCountryCode(xacCountryTable(), *country);
    if (!code) {
        *name = 0;
    } else {
        xacCopyCountryCode(name, code + 3, 3);
        xacEndName(3, name);
    }
    xacUnlock(g_countryNameMutex, 260);
    return 0;
}

int xacGetCountryTextId(const SXacCountryIterator *iterator, int *id)
{
    SXacCountryIndex index;
    int value;
    if (!iterator)
        return -1;
    value = -1;
    xacLock(g_countryTextMutex);
    index.m_table = xacCountryTable();
    index.m_entries = xacCountryEntries(index.m_table);
    if (index.m_entries) {
        index.m_count = xacCountCountryTexts(index.m_table);
        if (iterator->m_index < index.m_count) {
            const char *entry = index.m_entries;
            entry += iterator->m_index * 6;
            value = xacReadLong(entry + 2);
        }
    }
    xacUnlock(g_countryTextMutex, 532);
    xacSetTextId(id, value);
    return 0;
}

int xacFindCountryText(const int *language, const int *country, int *id)
{
    int foundCountry;
    int valid;
    SXacCountryIterator iterator;
    int matched = 0;
    int result = 0;
    valid = 0;
    xacFirstCountryText(language, &iterator);
    xacIsCountryTextValid(&iterator, &valid);
    while (!matched && valid) {
        xacGetCountryTextId(&iterator, id);
        xacGetTextCountry(id, &foundCountry);
        if (foundCountry == *country) {
            matched = 1;
        } else {
            xacNextCountryText(&iterator);
            xacIsCountryTextValid(&iterator, &valid);
        }
    }
    if (!matched) {
        xacClearTextId(id);
        result = -1;
    }
    return result;
}

static inline int xacIsCountryUsed(const char *table, int country)
{
    char code[4] = {0};
    xacGetCountryCode(table, country, code);
    return strcmp(code, s_noCountry) != 0;
}

int xacFollowingCountry(const char *table, int country)
{
    int count = xacCountCountries(table);
    for (country++; country < count; country++)
        if (xacIsCountryUsed(table, country))
            break;
    return country;
}

int xacFindCountry(int *country, const char *name)
{
    int valid = 0;
    int iterator;
    char code[4] = {0};
    int found = 0;
    xacFirstCountry(&iterator);
    xacIsCountryValid(&iterator, &valid);
    while (!found && valid) {
        int i = 0;
        xacGetIteratorCountry(&iterator, country);
        xacGetCountryName(country, code);
        while (1) {
            if ((code[i] == 0 || code[i] == ' ') && (name[i] == 0 || name[i] == ' ')) {
                found = 1;
                break;
            }
            if (code[i] != name[i])
                break;
            i++;
        }
        xacNextCountry(&iterator);
        xacIsCountryValid(&iterator, &valid);
    }
    if (!found)
        xacClearCountry(country);
    return 0;
}

int xacToUtf8(const SXacText *text, char *string, int size)
{
    int used;
    int length;
    char character[4];
    int offset;
    int i;
    length = 0;
    used = 0;
    offset = 0;
    if (!string)
        return -1;
    xacGetTextLength(text, &length);
    i = 0;
    while (i < length && offset < size - 1) {
        xacGetCharacter(text, i, character);
        i++;
        xacEncodeUtf8((unsigned char *)character, (unsigned char *)string + offset, size - offset - 1, &used);
        offset += used;
    }
    string[offset] = 0;
    return 0;
}

int xacReadText(SXacText *text, int offset)
{
    const char *strings = 0;
    int result = 0;
    if (!text) {
        result = -1;
    } else {
        const char *chunk;
        xacClearText(text);
        xacLock(g_textMutex);
        chunk = xacStringChunk();
        if (!chunk)
            result = -1;
        else
            strings = chunk + xacReadNumber(chunk + 26, 4);
        xacUnlock(g_textMutex, 334);
        if (strings && offset >= 0 && offset < xacGetStringSize(chunk)) {
            xacFromString(text, strings + offset);
            text->m_language = offset;
        }
    }
    return result;
}

int xacSearchCenterName(int center, const char *name, int mode, SXacNameList *list)
{
    int mark;
    SXacGlobals *state = xacState();
    if (!state)
        return -1;
    xacLock(g_centerMutex);
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_centerBeginCheck, center, mode, name);
        goto failed;
    }
    if (xacSearchName(state, xacNameId(0x80000000, center, 0x3ffff), name, mode, list))
        goto failed;
    if (mark != xacCheckMark()) {
        xacTrace(s_centerEndCheck, center, mode, name);
        goto failed;
    }
    xacUnlock(g_centerMutex, 412);
    return 0;
failed:
    xacUnlock(g_centerMutex, 417);
    return -1;
}

int xacSearchTownName(int town, const char *name, int mode, SXacNameList *list)
{
    int mark;
    SXacGlobals *state = xacState();
    if (!state)
        return -1;
    xacLock(g_townMutex);
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_townBeginCheck, town, mode, name);
        goto failed;
    }
    if (xacSearchName(state, xacNameId(0, town, 0x3ffff), name, mode, list))
        goto failed;
    if (mark != xacCheckMark()) {
        xacTrace(s_townEndCheck, town, mode, name);
        goto failed;
    }
    xacUnlock(g_townMutex, 474);
    return 0;
failed:
    xacUnlock(g_townMutex, 479);
    return -1;
}

int xacGetStreetKind(const char *data, int street, unsigned short *kind)
{
    int index, value;
    if (!kind)
        return -1;
    *kind = -1;
    if (street < 0 || street >= xacGetStreetChunkCount())
        return -1;
    if (!data) {
        *kind = 2;
        return 0;
    }
    data += xacReadLong(data + 24);
    index = street / 4;
    street -= index * 4;
    value = (unsigned char)data[index];
    value >>= (short)street * 2;
    *kind = value & 3;
    return 0;
}

int xacGetStreetCountry(int street)
{
    short part;
    int country;
    if (street < 0 || street >= xacGetStreetChunkCount())
        return 0;
    for (part = 1; part < 5; part++) {
        country = xacGetBlockCountry(xacGetStreetBlock(street, part));
        if (country)
            return country;
    }
    xacTrace(s_countryFailed, street);
    return 0;
}
