/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: memset=0x0804b7cc strcmp=0x0804bcd4 strncpy=0x0804b1ac strnicmp=0x0804c2bc */
#include "cdmDbInfo.h"
#include "cdmFileHandle.h"
#include "cdmNavCdDriver.h"
#include "cdmPosix.h"
#include "cdmTools.h"
#include "cdmTrace.h"

void traceMessage(const char *format, ...) __asm__("FUN_08e830f0");
int acquireCdmReadLock(int timeout, const char *user) __asm__("FUN_08e94f8c");
void releaseCdmReadLock(const char *user) __asm__("FUN_08e94fbc");

extern const char standardCompareFunctionInputPatternText[] __asm__("s_0987c030");
extern const char modelText[] __asm__("s_0987c194");
extern const char languageText[] __asm__("s_0987c19c");
extern const char sectionText[] __asm__("s_0987c1a8");
extern const char labelText[] __asm__("s_0987c1b0");
extern const char dbinfoUnknownFiltercriteriaSkippedText[] __asm__("s_0987c1b8");
extern const char emptyText[] __asm__("s_0987c1e8");
extern const char emptyText2[] __asm__("s_0987c1ec");
extern const char illegalFilterCharText[] __asm__("s_0987c1f0");
extern const char cdmDbinfoIteratorInitText[] __asm__("s_0987d704");
extern const char cdmDbinfoIteratorInitFailsText[] __asm__("s_0987d72c");
extern const char emptyText3[] __asm__("s_0987d7cc");
extern const char cdmDbinfoIteratorGetNextText[] __asm__("s_0987d7d0");
extern const char cannotGetReadLockText[] __asm__("s_0987d7f4");

int matchDbInfoLine(const char *line, const SCdmDbInfoIterator *iterator, char *text, unsigned int size)
{
    if (CDM_UNLIKELY(!text || !line) || !iterator || !iterator->m_pattern) {
        CDM_TRACE(cdmError, standardCompareFunctionInputPatternText);
        return 0;
    }
    const char *pattern = iterator->m_pattern;
    unsigned int flags = iterator->m_flags;
    int isSpaceSkipped = (flags >> 1) & 1;
    const char *current = line;
    for (;;) {
        if (!*pattern)
            break;
        if (isSpaceSkipped && *pattern == ' ') {
            int hasSpace = 0;
            pattern++;
            for (;;) {
                if ((unsigned char)*current > ' ')
                    break;
                hasSpace = 1;
                if (CDM_UNLIKELY(*current == '\n' || !*current))
                    break;
                current++;
            }
            if (!hasSpace)
                return 0;
        } else {
            if (CDM_UNLIKELY(*current == '\n' || !*current))
                return 0;
            if (*current++ != *pattern)
                return 0;
            pattern++;
        }
    }
    if (!(flags & 1))
        current = line;
    for (;;) {
        if (CDM_UNLIKELY(*current == '\n' || !*current))
            break;
        if (size <= 1)
            break;
        *text++ = *current++;
        size--;
    }
    if (size)
        *text = 0;
    return 1;
}

const char *skipDbInfoLine(const char *line)
{
    if (!line)
        return 0;
    for (;;) {
        char character = *++line;
        if (!character)
            break;
        if (character == '\n') {
            line++;
            break;
        }
    }
    return line;
}

const char *skipDbInfoWord(const char *text)
{
    for (;;) {
        if (!text)
            break;
        if (!*text)
            break;
        if (*text == '\n')
            break;
        if ((unsigned char)*text <= ' ')
            break;
        text++;
    }
    return text;
}

const char *skipDbInfoSpaces(const char *text)
{
    for (;;) {
        if (!text)
            break;
        if (!*text)
            break;
        if (*text == '\n')
            break;
        if ((unsigned char)*text > ' ')
            break;
        text++;
    }
    return text;
}

static inline void applyDbInfoFilter(const char *line, SCdmDbInfoIterator *iterator)
{
    const char *name = line + 1;
    int filter;
    int isMatching;
    int (*check)(const char *, SCdmDbInfoIterator *);
    const char *next;
    char word[32];
    const char *value = skipDbInfoSpaces(skipDbInfoWord(name));
    if (strnicmp(name, modelText, 5) == 0) {
        filter = 1;
        check = isDbInfoModel;
    } else if (strnicmp(name, languageText, 8) == 0) {
        filter = 2;
        check = isDbInfoLanguage;
    } else if (strnicmp(name, sectionText, 7) == 0) {
        filter = 4;
        check = isDbInfoSection;
    } else if (strnicmp(name, labelText, 5) == 0) {
        filter = 8;
        check = isDbInfoLabel;
    } else {
        CDM_TRACE(cdmInfo, dbinfoUnknownFiltercriteriaSkippedText, line);
        return;
    }
    isMatching = 0;
    while (CDM_UNLIKELY(*value != '\n' && *value)) {
        next = skipDbInfoWord(value);
        unsigned int length = next - value;
        if (length > 30)
            length = 31;
        strncpy(word, value, length);
        word[length] = 0;
        if (strcmp(word, emptyText) == 0) {
            isMatching = 1;
            break;
        }
        if (strcmp(word, emptyText2) == 0) {
            if (iterator && iterator->m_specific & filter) {
                isMatching = 0;
                iterator->m_specific &= ~filter;
            } else {
                isMatching = 1;
            }
            break;
        }
        if (iterator && check(word, iterator)) {
            isMatching = 1;
            iterator->m_specific |= filter;
            break;
        }
        value = skipDbInfoSpaces(next);
    }
    switch (*line) {
    case '+':
        if (iterator) {
            if (isMatching)
                iterator->m_filtered &= ~filter;
        }
        break;
    case '-':
        if (iterator) {
            if (!isMatching)
                iterator->m_filtered |= filter;
        }
        break;
    case '=':
        if (iterator) {
            if (isMatching)
                iterator->m_filtered &= ~filter;
            else
                iterator->m_filtered |= filter;
        }
        break;
    default:
        CDM_TRACE(cdmFileFatal, illegalFilterCharText, CDM_INTERNAL_ERROR, 0x22a, *line);
        break;
    }
}

int initDbInfoIterator(SCdmDbInfoIterator *iterator, int disc, const char *pattern)
{
    int result = 0;
    if (!iterator)
        return CDM_INVALID_HANDLE;
    traceMessage(cdmDbinfoIteratorInitText, pattern, disc);
    memset(iterator, 0, sizeof(*iterator));
    if (disc == -1) {
        clearCdmFileHandle(&iterator->m_file, 0);
    } else {
        result = getCdmRoot(&iterator->m_file, disc);
        if (result) {
            short error = result;
            if (error)
                CDM_TRACE(cdmFileError, cdmDbinfoIteratorInitFailsText, error, 0x1a9, disc);
            return result;
        }
    }
    iterator->m_entry = -1;
    iterator->m_position = 0;
    iterator->m_filtered = 0;
    iterator->m_specific = 0;
    if (!pattern)
        iterator->m_pattern = emptyText3;
    else
        iterator->m_pattern = pattern;
    iterator->m_path = emptyText3;
    iterator->m_flags = 0;
    if (iterator->m_file.m_driver)
        result = rewindNavCdInfo(iterator->m_file.m_driver, iterator);
    return result;
}

int getNextDbInfo(SCdmDbInfoIterator *iterator, char *text, int size)
{
    if (!iterator)
        return CDM_INVALID_HANDLE;
    if (!iterator->m_file.m_driver)
        return CDM_FAILED;
    int result;
    if (acquireCdmReadLock(-1, cdmDbinfoIteratorGetNextText) > 0) {
        result = getNextNavCdInfo(iterator->m_file.m_driver, iterator, text, size);
        releaseCdmReadLock(cdmDbinfoIteratorGetNextText);
    } else {
        CDM_TRACE(cdmError, cannotGetReadLockText);
        result = CDM_FAILED;
    }
    return result;
}
