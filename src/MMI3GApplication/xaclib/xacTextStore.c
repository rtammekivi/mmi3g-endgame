/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
/* asmtree-syms: strcmp=0x0804bcd4 strlen=0x0804cc08 */

#include "xacTrace.h"

int strcmp(const char *a, const char *b);
unsigned strlen(const char *s);

typedef struct {
    int m_language;
    int m_length;
    char m_characters[256][2];
} SXacText;

typedef struct {
    const char *m_table;
    const char *m_entries;
    int m_count;
    int m_reserved[2];
} SXacTextIndex;

typedef struct {
    int m_text;
    int m_index;
} SXacTextIterator;

extern const char s_boundsFailed[] __asm__("s_09437478");
extern const char s_noFactors[] __asm__("s_0943771c");
extern const char s_factorsFailed[] __asm__("s_0943775c");
extern const char s_noLanguage[] __asm__("s_094379d4");
extern char g_textBuffer[256] __asm__("d_09a32c30");
extern char g_textIdMutex[] __asm__("d_09437b90");
extern char g_languageMutex[] __asm__("d_09437be8");
extern char g_state[40] __asm__("d_09c9a640");
extern short g_encoding __asm__("d_09c9a668");

unsigned xacReadLong(const char *data) __asm__("FUN_08277f0a");
unsigned xacReadNumber(const char *data, int size) __asm__("FUN_08277f3c");
int xacClearLanguage(int *language) __asm__("FUN_08281508");
int xacSetText(int *text, int value) __asm__("FUN_08281522");
int xacGetIteratorLanguage(const int *iterator, int *language) __asm__("FUN_0828153a");
int xacFirstLanguage(int *iterator) __asm__("FUN_08281b54");
int xacIsLanguageValid(const int *iterator, int *valid) __asm__("FUN_082815d0");
int xacLanguageCode3(const int *language, char *code) __asm__("FUN_0828189c");
int xacLanguageCode2(const int *language, char *code) __asm__("FUN_08281914");
int xacNextLanguage(int *iterator) __asm__("FUN_08281ba8");
const char *xacTextTable(void) __asm__("FUN_08281560");
int xacCountLanguages(const char *table) __asm__("FUN_082815b0");
const char *xacTextEntries(const char *table) __asm__("FUN_0828163c");
int xacCountTexts(const char *table) __asm__("FUN_08281664");
int xacIsTextValid(const SXacTextIterator *iterator, int *valid) __asm__("FUN_08281684");
int xacNextText(SXacTextIterator *iterator) __asm__("FUN_08281718");
int xacFirstText(const int *text, SXacTextIterator *iterator) __asm__("FUN_08281754");
int xacGetTextId(const SXacTextIterator *iterator, int *id) __asm__("FUN_0828198c");
int xacFindText(const int *text, const int *country, int *id) __asm__("FUN_08281a2c");
int xacFollowingLanguage(const char *table, int language) __asm__("FUN_08281ae4");
void xacGetLanguageCode(const char *table, int language, char *code) __asm__("FUN_08281864");
int xacFindLanguage3(int *language, const char *code) __asm__("FUN_08281c20");
int xacFindLanguage2(int *language, const char *code) __asm__("FUN_08281cd4");
const char *xacGetTextString(int text, int country) __asm__("FUN_08281d90");
int xacCopyTextString(int text, int country, char *string, int size) __asm__("FUN_08281e14");
const char *xacFindAny(const char *text, const char *characters, int limit) __asm__("FUN_08281ee4");
const char *xacSkipAny(const char *text, const char *characters, int size) __asm__("FUN_08281f3c");
int xacClearTextId(int *id) __asm__("FUN_08282594");
int xacSetTextId(int *id, int value) __asm__("FUN_082825ae");
int xacCountStrings(void) __asm__("FUN_082825ec");
const char *xacGetStringEntry(const char *table, int index) __asm__("FUN_0828260c");
int xacGetTextById(const int *id, SXacText *text) __asm__("FUN_0828266c");
int xacGetTextCountry(const int *id, int *country) __asm__("FUN_082826f0");
int xacSetCountry(int *country, int value) __asm__("FUN_08285d32");
int xacGetCountry(const int *country, int *value) __asm__("FUN_08285cb4");
int xacTextEncoding(void) __asm__("FUN_08277b88");
int xacSetTextEncoding(int encoding) __asm__("FUN_08277b74");
int xacGetTextLength(const SXacText *text, int *length) __asm__("FUN_08282940");
int xacSetCharacter(SXacText *text, int index, const char *character) __asm__("FUN_08282964");
int xacGetCharacter(const SXacText *text, int index, char *character) __asm__("FUN_0828298c");
int xacToByte(const char *character, char *byte) __asm__("FUN_082864cc");
int xacDecodeCharacter(char *character, const char *string, int *size) __asm__("FUN_08286622");
int xacClearText(SXacText *text) __asm__("FUN_08282b30");
int xacToUtf8(const SXacText *text, char *string, int size) __asm__("FUN_082829b8");
int xacToBytes(const SXacText *text, char *string, int size) __asm__("FUN_08282a54");
int xacToString(const SXacText *text, char *string, int size) __asm__("FUN_08282ad4");
int xacFromString(SXacText *text, const char *string) __asm__("FUN_08282b70");
int xacCheckBits(void *state) __asm__("FUN_0828078c");
const char *xacFactorChunk(void) __asm__("FUN_08eb391c");
int xacReadFactors(const char *data) __asm__("FUN_0827e350");
int xacPrepare(void) __asm__("FUN_08281448");

int xacPrepare(void)
{
    const char *factors;
    if (xacCheckBits(g_state)) {
        xacTrace(s_boundsFailed);
        return -1;
    }
    factors = xacFactorChunk();
    if (!factors)
        xacTrace(s_noFactors);
    else if (xacReadFactors(factors))
        xacTrace(s_factorsFailed);
    xacSetTextEncoding(g_encoding);
    return 0;
}

int xacGetTextId(const SXacTextIterator *iterator, int *id)
{
    SXacTextIndex index;
    int value = -1;
    if (!iterator)
        return -1;
    xacLock(g_textIdMutex);
    index.m_table = xacTextTable();
    index.m_entries = xacTextEntries(index.m_table);
    if (index.m_entries) {
        index.m_count = xacCountTexts(index.m_table);
        if (iterator->m_index < index.m_count) {
            const char *entry = index.m_entries;
            entry += iterator->m_index * 6;
            value = xacReadLong(entry + 2);
        }
    }
    xacUnlock(g_textIdMutex, 992);
    xacSetTextId(id, value);
    return 0;
}

int xacFindText(const int *text, const int *country, int *id)
{
    int found;
    int foundCountry;
    int valid;
    SXacTextIterator iterator;
    int wanted;
    int matched = 0;
    int result = 0;
    wanted = 0;
    found = 0;
    valid = 0;
    xacGetCountry(country, &wanted);
    xacFirstText(text, &iterator);
    xacIsTextValid(&iterator, &valid);
    while (!matched && valid) {
        xacGetTextId(&iterator, id);
        xacGetTextCountry(id, &foundCountry);
        xacGetCountry(&foundCountry, &found);
        if (found == wanted) {
            matched = 1;
        } else {
            xacNextText(&iterator);
            xacIsTextValid(&iterator, &valid);
        }
    }
    if (!matched) {
        result = -1;
        xacClearTextId(id);
    }
    return result;
}

static inline int xacIsLanguageUsed(const char *table, int language)
{
    char code[3] = {0};
    xacGetLanguageCode(table, language, code);
    return strcmp(code, s_noLanguage) != 0;
}

int xacFollowingLanguage(const char *table, int language)
{
    int count = xacCountLanguages(table);
    for (language++; language < count; language++)
        if (xacIsLanguageUsed(table, language))
            break;
    return language;
}

int xacNextLanguage(int *iterator)
{
    int result = 0;
    if (!iterator) {
        result = -1;
    } else {
        const char *table;
        xacLock(g_languageMutex);
        table = xacTextTable();
        if (*iterator < xacCountLanguages(table))
            *iterator = xacFollowingLanguage(table, *iterator);
        else
            result = -1;
        xacUnlock(g_languageMutex, 1120);
    }
    return result;
}

int xacFindLanguage3(int *language, const char *code)
{
    int valid = 0;
    int iterator;
    char candidate[4] = {0};
    int found = 0;
    int result = 0;
    if (code) {
        xacFirstLanguage(&iterator);
        xacIsLanguageValid(&iterator, &valid);
        while (!found && valid) {
            xacGetIteratorLanguage(&iterator, language);
            xacLanguageCode3(language, candidate);
            if (strcmp(candidate, code) == 0)
                found = 1;
            xacNextLanguage(&iterator);
            xacIsLanguageValid(&iterator, &valid);
        }
    }
    if (!found) {
        result = -1;
        xacClearLanguage(language);
    }
    return result;
}

int xacFindLanguage2(int *language, const char *code)
{
    int valid = 0;
    int iterator;
    char candidate[3] = {0};
    int found = 0;
    int result = 0;
    if (code) {
        xacFirstLanguage(&iterator);
        xacIsLanguageValid(&iterator, &valid);
        while (!found && valid) {
            xacGetIteratorLanguage(&iterator, language);
            xacLanguageCode2(language, candidate);
            if (strcmp(candidate, code) == 0)
                found = 1;
            xacNextLanguage(&iterator);
            xacIsLanguageValid(&iterator, &valid);
        }
    }
    if (!found) {
        result = -1;
        xacClearLanguage(language);
    }
    return result;
}

const char *xacGetTextString(int text, int country)
{
    int id;
    int countryId;
    int textId;
    SXacText string;
    xacSetText(&textId, text);
    xacSetCountry(&countryId, country);
    xacFindText(&textId, &countryId, &id);
    xacGetTextById(&id, &string);
    xacToString(&string, g_textBuffer, 256);
    return g_textBuffer;
}

int xacCopyTextString(int text, int country, char *string, int size)
{
    int id;
    int countryId;
    int textId;
    SXacText wide;
    if (!string)
        return -1;
    xacSetText(&textId, text);
    xacSetCountry(&countryId, country);
    xacFindText(&textId, &countryId, &id);
    xacGetTextById(&id, &wide);
    xacToString(&wide, string, size);
    return (short)strlen(string);
}

const char *xacFindAny(const char *text, const char *characters, int limit)
{
    int i = 0;
    while (text && *text) {
        const char *character = characters;
        while (character && *character) {
            if ((unsigned char)*text == *character)
                return text;
            character++;
        }
        text++;
        if (++i > limit)
            return 0;
    }
    return text;
}

const char *xacSkipAny(const char *text, const char *characters, int size)
{
    int i = 0;
    if (!text || !characters)
        return text;
    while (i < size) {
        unsigned char character = text[i];
        const char *known;
        if (!character)
            break;
        known = characters;
        while (*known) {
            if ((unsigned char)*known == character)
                break;
            known++;
        }
        if (!*known)
            break;
        i++;
    }
    return text + i;
}

static inline const char *xacGetStringEntries(const char *table)
{
    if (!table)
        return 0;
    return table + xacReadNumber(table + 26, 4);
}

const char *xacGetStringEntry(const char *table, int index)
{
    const char *entry = 0;
    if (table && index >= 0) {
        if (index < xacCountStrings())
            entry = xacGetStringEntries(table) + index * 6;
    }
    return entry;
}

int xacToBytes(const SXacText *text, char *string, int size)
{
    int length = 0;
    char character[4];
    int i = 0;
    if (!string)
        return -1;
    xacGetTextLength(text, &length);
    for (; i < length && i < size - 1; i++) {
        xacGetCharacter(text, i, character);
        xacToByte(character, string + i);
    }
    string[i] = 0;
    return 0;
}

int xacToString(const SXacText *text, char *string, int size)
{
    if (xacTextEncoding() == 2)
        return xacToBytes(text, string, size);
    if (xacTextEncoding() == 4)
        return xacToUtf8(text, string, size);
    return -1;
}

int xacFromString(SXacText *text, const char *string)
{
    int size;
    char character[4];
    int offset = 0;
    int i = 0;
    size = 0;
    if (!string || !text)
        return -1;
    xacClearText(text);
    while (string[offset] && i < 256) {
        xacDecodeCharacter(character, string + offset, &size);
        xacSetCharacter(text, i, character);
        i++;
        offset += size;
    }
    text->m_length = i;
    return 0;
}
