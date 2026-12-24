/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: strcmp=0x0804bcd4 */
#include "pdrStream.h"

typedef struct SPdrTexts SPdrTexts;

enum { TEXT_CHUNK = 1, TEXT_ENTRY = 1 };
enum EPdrMatch { MATCH_COUNTRY, MATCH_LANGUAGE, MATCH_ANY_COUNTRY, MATCH_DEFAULT, MATCH_FIRST };

extern "C" int strcmp(const char *first, const char *second);
void sortEntries(void *entries, unsigned count, unsigned size, int (*compare)(const void *, const void *))
    __asm__("FUN_09388e40");
int comparePdrTexts(const void *first, const void *second) __asm__("FUN_09391710");
int readPdrOffset(SPdrTexts *texts, const SPdrBlock *chunk, int *offset, int index) __asm__("FUN_09391728");
int readPdrAmount(SPdrTexts *texts, const SPdrBlock *chunk, int *amount) __asm__("FUN_093917ac");
int openPdrText(SPdrTexts *texts, SPdrBlock *chunk, SPdrStream *stream, int index) __asm__("FUN_093917c4");
int findPdrText(SPdrTexts *texts, SPdrBlock *chunk, const char **text, int index, unsigned short language,
    unsigned short country) __asm__("FUN_09391884");
int listPdrTexts(SPdrTexts *texts, const char *data, int size, const char **list, int limit, unsigned short language,
    unsigned short country) __asm__("FUN_09391a0c");
int isPdrTextFree(SPdrTexts *texts, const char *data, int size, const char *name, int (*isUsed)(const char *))
    __asm__("FUN_09391b24");

int readPdrOffset(SPdrTexts *texts, const SPdrBlock *chunk, int *offset, int index)
{
    if (getPdrChunkType(chunk) != TEXT_CHUNK)
        return 0;
    SPdrStream stream;
    initPdrStream(&stream);
    if (!openPdrChunk(chunk, &stream))
        return 0;
    if (!setPdrPosition(&stream, getPdrPosition(&stream) + index * 4))
        return 0;
    if (readPdrInt(&stream, offset))
        return 1;
    return 0;
}

int openPdrText(SPdrTexts *texts, SPdrBlock *chunk, SPdrStream *stream, int index)
{
    int offset;
    if (!readPdrOffset(texts, chunk, &offset, index + 1))
        return 0;
    if (!openPdrChunk(chunk, stream))
        return 0;
    const char *start = getPdrStart(getPdrChunkStream(chunk)) + offset;
    if (!limitPdrStream(stream, start, getPdrEnd(stream)))
        return 0;
    SPdrBlock entry;
    initPdrEntry(&entry);
    if (!readPdrEntry(&entry, stream))
        return 0;
    if (getPdrEntryType(&entry) != TEXT_ENTRY)
        return 0;
    if (openPdrEntry(&entry, stream))
        return 1;
    return 0;
}

static inline int isMatch(int value, int wanted, int match, int level)
{
    return value == wanted && match == level;
}

int findPdrText(SPdrTexts *texts, SPdrBlock *chunk, const char **text, int index, unsigned short language,
    unsigned short country)
{
    SPdrStream stream;
    unsigned short amount;
    unsigned short words;
    initPdrStream(&stream);
    if (!openPdrText(texts, chunk, &stream, index))
        return 0;
    if (!readPdrShort(&stream, &amount))
        return 0;
    if (!readPdrShort(&stream, &words))
        return 0;
    for (int match = MATCH_COUNTRY; match <= MATCH_FIRST; match++) {
        SPdrStream entries;
        copyPdrStream(&entries, &stream);
        const char *start = getPdrPosition(&stream);
        if (!limitPdrStream(&entries, start, getPdrEnd(&stream)))
            return 0;
        for (int i = 0; i < amount; i++) {
            unsigned short textLanguage;
            unsigned short textCountry;
            if (!readPdrShort(&entries, &textLanguage))
                return 0;
            if (!readPdrShort(&entries, &textCountry))
                return 0;
            if ((textLanguage == language
                    && (isMatch(textCountry, country, match, MATCH_COUNTRY) || isMatch(textCountry, 0, match, MATCH_LANGUAGE)))
                || isMatch(textLanguage, language, match, MATCH_ANY_COUNTRY) || isMatch(textLanguage, 0, match, MATCH_DEFAULT)
                || match == MATCH_FIRST) {
                *text = getPdrPosition(&entries);
                return skipPdrText(&stream);
            }
            if (!skipPdrText(&entries))
                return 0;
        }
    }
    return 0;
}

int listPdrTexts(SPdrTexts *texts, const char *data, int size, const char **list, int limit, unsigned short language,
    unsigned short country)
{
    SPdrStream stream;
    SPdrBlock chunk;
    int amount;
    int found = 0;
    initPdrStream(&stream);
    setPdrStream(&stream, data, data + size);
    const char **end = list;
    for (;;) {
        initPdrChunk(&chunk);
        if (!readPdrChunk(&chunk, &stream))
            break;
        if (getPdrChunkType(&chunk) != TEXT_CHUNK)
            continue;
        if (!readPdrAmount(texts, &chunk, &amount))
            return 0;
        if (amount >= limit)
            amount = limit - 1;
        for (unsigned i = 0; i < amount; i++) {
            const char *text;
            if (!findPdrText(texts, &chunk, &text, i, language, country))
                return 0;
            list[i] = text;
            found++;
            end++;
        }
        *end = 0;
        if (found)
            sortEntries(list, found, sizeof(*list), comparePdrTexts);
        return 1;
    }
    return 0;
}

int isPdrTextFree(SPdrTexts *texts, const char *data, int size, const char *name, int (*isUsed)(const char *))
{
    SPdrStream stream;
    SPdrBlock chunk;
    initPdrStream(&stream);
    setPdrStream(&stream, data, data + size);
    for (;;) {
        int amount;
        initPdrChunk(&chunk);
        if (!readPdrChunk(&chunk, &stream))
            break;
        if (getPdrChunkType(&chunk) != TEXT_CHUNK)
            continue;
        if (!readPdrAmount(texts, &chunk, &amount))
            return 0;
        int isFound = 0;
        for (unsigned i = 0; i < amount; i++) {
            unsigned short entries;
            unsigned short words;
            unsigned short value;
            if (!openPdrText(texts, &chunk, &stream, i))
                return 0;
            if (!readPdrShort(&stream, &entries))
                return 0;
            if (!readPdrShort(&stream, &words))
                return 0;
            while (entries--) {
                if (!readPdrShort(&stream, &value))
                    return 0;
                if (!readPdrShort(&stream, &value))
                    return 0;
                if (!isFound && !strcmp(name, getPdrPosition(&stream)))
                    isFound = 1;
                if (!skipPdrText(&stream))
                    return 0;
            }
            if (isFound) {
                while (words--) {
                    if (isUsed(getPdrPosition(&stream)))
                        return 0;
                    if (!skipPdrText(&stream))
                        return 0;
                }
                return 1;
            }
        }
    }
    return 0;
}
