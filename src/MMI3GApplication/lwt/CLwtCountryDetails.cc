/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN11CLwtColumnsC1Ev=0x08ccdc4c _ZN13CISLitColumnsC1Ev=0x08ccdc4c _ZN14SLwtNameResultC1Ev=0x08301d88 _ZN14CLwtSpellCharsC1Ev=0x08f1a1dc _ZN14CLwtSpellCharsD1Ev=0x08f1a208 _ZN13CLwtTextQueryC1EPKciPv=0x08cce034 _ZN19CLwtTextQueryBufferD1Ev=0x0822c41c memset=0x0804b7cc memcpy=0x08049910 */
#include "CLwtCountryDetails.h"
#include "CLwtNameList.h"
#include "CLwtSpellChars.h"
#include "CLwtTextQuery.h"
#include "lwtTracing.h"

extern "C" {
void *memset(void *target, int value, unsigned size);
}

extern const char countryFormat[] __asm__("s_0991fa3c");
extern const char abbreviationFormat[] __asm__("s_0991fa88");
extern const char itemNotFound[] __asm__("s_0991fa54");
extern const char abbreviationNotFound[] __asm__("s_0991fa90");

extern const char countrySetNotFound[] __asm__("s_0991fad0");
extern const char noCountrySets[] __asm__("s_0991fb10");
extern const char abbreviationResolved[] __asm__("s_0991fb4c");
extern const char abbreviationNotResolved[] __asm__("s_0991fb94");
extern const char unknownOperation[] __asm__("s_0991fbe0");
extern const char noResultMessage[] __asm__("s_0991fc20");

struct SLwtCountryRequest : public SLwtRequest {
    enum { ResolveSet = 18, ResolveCountry = 19, ResolveAbbreviation = 21 };

    int m_operation;
    CLwtColumns m_columns;
    int m_sortFlags;
    unsigned m_flags;
    int m_reserved[32];
    char m_abbreviation[CLwtCountryDetails::FieldSize];
    int m_kind;
};

struct SLwtNameKey {
    unsigned short m_values[3];
};

struct SLwtCountryResult : public SLwtResult {
    enum { Type = 4 };

    int m_isValid;
    char m_set[CLwtCountryDetails::TextSize];
    char m_name[CLwtCountryDetails::TextSize];
    char m_abbreviation[CLwtCountryDetails::FieldSize];
    char m_secondCode[CLwtCountryDetails::FieldSize];
    char m_firstCode[CLwtCountryDetails::FieldSize];
    char m_dialCode[CLwtCountryDetails::FieldSize];
    char m_characters[256];
    char m_statistics[1536];
    TLitPoint m_position;
    int m_values[4];
};

int getLitResultAmount(CISLitSearchPool *pool) __asm__("FUN_08f0dd74");

static inline int isNullLocation(const CISLitLocation *location)
{
    return location->m_block < 0;
}

static inline int isSameLocation(const CISLitLocation &first, const CISLitLocation &second)
{
    return first.m_block == second.m_block && (unsigned short)first.m_index == (unsigned short)second.m_index;
}

static inline int isDifferent(int first, int second)
{
    return first != second;
}

static inline int isEqual(int first, int second)
{
    return first == second;
}

static inline int isLess(int first, int second)
{
    return first < second;
}

static inline int isSet(const void *pointer)
{
    return pointer != 0;
}

int CLwtCountryDetails::openDatabase()
{
    int isOpen = CLwtJobBase::openDatabase();
    m_hasSets = m_pool && ((unsigned)m_pool->getLowestValue(0) >> 7 & 1);
    return isOpen;
}

static inline int isDigit(char character)
{
    return (unsigned char)(character - '0') <= 9;
}

void CLwtCountryDetails::fillResult(SLwtCountryResult *result)
{
    char *end = m_set;
    while (isDifferent(*end, 0) & isDifferent(*end, '|'))
        end++;
    *end = 0;
    end = m_name;
    char character = *end;
    while ((isDifferent(character, 0) & isDifferent(character, '|')) && character != '/')
        character = *++end;
    *end = 0;
    copyLitText(result->m_set, m_set, TextSize);
    copyLitText(result->m_name, m_name, TextSize);
    copyLitText(result->m_abbreviation, m_abbreviation, TextSize);
    copyLitText(result->m_secondCode, m_secondCode, TextSize);
    copyLitText(result->m_firstCode, m_firstCode, TextSize);
    if (isEqual(m_dialCode[0], '+') | isDigit(m_dialCode[0]))
        copyLitText(result->m_dialCode, m_dialCode, TextSize);
    CISLitColumns columns;
    if (m_set) {
        copyLitText(columns.m_columns[ColumnSet].m_text, m_set, TextSize);
        columns.m_type = ColumnSet;
    }
    if (m_name) {
        copyLitText(columns.m_columns[ColumnCountry].m_text, m_name, TextSize);
        columns.m_type = ColumnCountry;
    }
    unsigned long long types;
    if (m_pool && m_pool->prepareTexts(&columns, 1) && m_pool->openResult(0, &columns, &types, 1, 1)) {
        const CISLitArea *area = columns.getArea(34);
        if (area) {
            result->m_position.m_x = area->m_upper.m_x / 2 + area->m_lower.m_x / 2;
            result->m_position.m_y = area->m_upper.m_y / 2 + area->m_lower.m_y / 2;
        }
    }
    result->m_isValid = 1;
}

static inline int isBoth(int a, int b)
{
    return a & b;
}

int CLwtCountryDetails::splitFields(const char *text, char separator)
{
    if (!text)
        return 0;
    char *fields[4];
    memset(fields, 0, sizeof(fields));
    fields[0] = m_abbreviation;
    char character = *text;
    fields[1] = m_firstCode;
    fields[2] = m_secondCode;
    fields[3] = m_dialCode;
    unsigned short count = 0;
    while (isBoth(character != 0, count <= 3)) {
        if (character) {
            if (character != separator) {
                do {
                    text++;
                } while (*text && *text != separator);
            }
        }
        if (*text == separator) {
            text++;
            char *out = fields[count++];
            while (*text && *text != separator)
                *out++ = *text++;
            *out = 0;
        }
        character = *text;
    }
    return count != 0;
}

int CLwtCountryDetails::findItemByName(const char *name, int column)
{
    int isFound = 0;
    CLwtColumns columns;
    columns.reset();
    columns.m_type = column;
    copyLitText(columns.m_columns[column].m_text, name, CISLitColumns::TextSize);
    columns.m_number = 0;
    if (m_pool && m_4 && m_pool->prepare(&columns, 1)) {
        SLwtNameResult result;
        CLwtTextQuery query(countryFormat, CLwtTextQuery::LanguageSchema, (void *)m_4);
        int isMore;
        if (m_pool->find(0, 0, 0, 0, (CISLitSearchMatch *)&result, &isMore, (CISLitCodeTable *)&query, 0)) {
            if (compareLitTextUntil(result.m_name, name, '/') == 0 || compareLitTextUntil(result.m_name, name, '|') == 0) {
                if (splitFields(result.m_name, '|')) {
                    if (column == ColumnCountry)
                        *(SLwtNameKey *)&m_location = *(const SLwtNameKey *)result.m_first;
                    isFound = 1;
                }
            }
        }
    }
    if (!isFound)
        lwtTrace(lwtTraceInfo, itemNotFound);
    return isFound;
}

int CLwtCountryDetails::translateItemByAbbreviation(int column, short number)
{
    int isFound = 0;
    CLwtColumns columns;
    columns.reset();
    columns.m_type = column;
    columns.m_number = number;
    if (m_pool && m_4 && m_pool->prepare(&columns, 1)) {
        SLwtNameResult results[PageSize];
        CLwtTextQuery query(abbreviationFormat, CLwtTextQuery::LanguageSchema, (void *)m_4);
        int first = 0;
        int amount = getLitResultAmount(m_pool);
        if (amount > 0) {
            int count;
            do {
                count = m_pool->find(first, first + PageSize - 1, 0, 0, (CISLitSearchMatch *)results, 0, (CISLitCodeTable *)&query, 0);
                for (unsigned short i = 0; i < count; i++) {
                    const char *text = results[i].m_name;
                    while (isDifferent(*text, 0) & isDifferent(*text, '|'))
                        text++;
                    if (*text == '|' && compareLitText(text + 1, m_abbreviation) == 0) {
                        isFound = 1;
                        if (column == ColumnSet)
                            copyLitText(m_set, results[i].m_name, TextSize);
                        else
                            copyLitText(m_name, results[i].m_name, TextSize);
                        break;
                    }
                }
                first += count;
            } while ((isFound ^ 1) & isLess(first, amount) && count);
        }
    }
    if (!isFound)
        lwtTrace(lwtTraceInfo, abbreviationNotFound);
    return isFound;
}

int CLwtCountryDetails::isAbbreviation(const char *abbreviation, int kind, const char *text)
{
    int isFound = 0;
    short field = -1;
    switch (kind) {
    case 1:
        field = 1;
        break;
    case 3:
        field = 2;
        break;
    case 2:
        field = 3;
        break;
    case 4:
        field = 4;
        break;
    }
    while (field > 0 && *text) {
        while (isDifferent(*text, 0) & isDifferent(*text, '|'))
            text++;
        if (*text == '|') {
            text++;
            field--;
        }
    }
    if (isDifferent(*text, 0) & isEqual(field, 0) && compareLitTextUntil(abbreviation, text, '|') == 0)
        isFound = 1;
    return isFound;
}

int CLwtCountryDetails::findSetByAbbreviation(const char *abbreviation, int kind, short number)
{
    int isFound = 0;
    CLwtColumns columns;
    columns.reset();
    columns.m_number = number;
    columns.m_type = ColumnSet;
    if (m_pool && m_4 && m_pool->prepare(&columns, 1)) {
        SLwtNameResult result;
        CLwtTextQuery query(countryFormat, CLwtTextQuery::LanguageSchema, (void *)m_4);
        for (short i = 0; i < getLitResultAmount(m_pool); i++) {
            if (m_pool->find(i, i, 0, 0, (CISLitSearchMatch *)&result, 0, (CISLitCodeTable *)&query, 0) && isAbbreviation(abbreviation, kind, result.m_name)) {
                if (splitFields(result.m_name, '|')) {
                    copyLitText(m_set, result.m_name, TextSize);
                    isFound = 1;
                }
                break;
            }
        }
    }
    return isFound;
}

int CLwtCountryDetails::findInColumns(const CISLitColumns *columns, const char *abbreviation, int kind)
{
    int isFound = 0;
    if (m_pool && m_pool->prepare(columns, 1)) {
        SLwtNameResult results[PageSize];
        CLwtTextQuery query(countryFormat, CLwtTextQuery::LanguageSchema, (void *)m_4);
        int first = 0;
        int amount = getLitResultAmount(m_pool);
        if (amount > 0) {
            int count;
            do {
                count = m_pool->find(first, first + PageSize - 1, 0, 0, (CISLitSearchMatch *)results, 0, (CISLitCodeTable *)&query, 0);
                for (unsigned short i = 0; i < count; i++) {
                    if (isAbbreviation(abbreviation, kind, results[i].m_name)) {
                        if (splitFields(results[i].m_name, '|')) {
                            copyLitText(m_name, results[i].m_name, TextSize);
                            isFound = 1;
                        }
                        break;
                    }
                }
                first += count;
            } while ((isFound ^ 1) & isLess(first, amount) && count);
        }
    }
    return isFound;
}

int CLwtCountryDetails::findByAbbreviation(const char *abbreviation, int kind, short number)
{
    int isFound = 0;
    CISLitColumns columns;
    columns.m_number = number;
    if (m_hasSets) {
        columns.m_type = ColumnSet;
        if (m_pool && m_4 && m_pool->prepare(&columns, 1)) {
            SLwtNameResult results[PageSize];
            int amount = getLitResultAmount(m_pool);
            if ((short)amount > PageSize)
                amount = PageSize;
            short count = amount;
            columns.m_type = ColumnCountry;
            if (count > 0 && m_pool->find(0, count - 1, 0, 0, (CISLitSearchMatch *)results, 0, 0, 0) > 0) {
                for (count--; count >= 0; count--) {
                    copyLitText(columns.m_columns[0].m_text, results[count].m_name, TextSize);
                    if (findInColumns(&columns, abbreviation, kind)) {
                        copyLitText(m_set, results[count].m_name, TextSize);
                        isFound = 1;
                        break;
                    }
                }
            }
        }
    } else {
        columns.m_type = ColumnCountry;
        isFound = findInColumns(&columns, abbreviation, kind);
    }
    return isFound;
}

int CLwtCountryDetails::findCountryName(const char *name, char *country, int size, short number)
{
    reset();
    if (m_pool && isDifferent(m_4, 0) & isSet(name) && country) {
        CLwtColumns columns;
        columns.m_number = 0;
        columns.m_type = ColumnCountry;
        if (m_pool && m_4 && m_pool->prepare(&columns, 1)) {
            SLwtNameResult results[PageSize];
            CLwtTextQuery query(countryFormat, CLwtTextQuery::LanguageSchema, (void *)m_4);
            int amount;
            int first = 0;
            amount = getLitResultAmount(m_pool);
            if (amount > 0) {
                int count;
                do {
                    count = m_pool->find(first, first + PageSize - 1, 0, 0, (CISLitSearchMatch *)results, 0, (CISLitCodeTable *)&query, 0);
                    first += count;
                    for (unsigned short i = 0; i < count; i++) {
                        if (compareLitTextUntil(name, results[i].m_name, '|') == 0 || (m_hasSets && compareLitTextUntil(name, results[i].m_name, '/') == 0)
                            || isAbbreviation(name, 1, results[i].m_name) || isAbbreviation(name, 2, results[i].m_name)) {
                            splitFields(results[i].m_name, '|');
                            count = 0;
                        }
                    }
                } while (isLess(first, amount) & isDifferent(count, 0));
            }
        }
        if (m_abbreviation[0] && translateItemByAbbreviation(ColumnCountry, number)) {
            copyLitText(country, m_name, size);
            for (char character = *country; (isDifferent(character, 0) & isDifferent(character, '|')) && character != '/'; character = *country)
                country++;
            *country = 0;
        }
    }
    return m_name[0] != 0;
}

void CLwtCountryDetails::findCountrySet(short number)
{
    if (m_pool && m_iterator && !isNullLocation(&m_location) && m_iterator->position(&m_location, 0, 0)) {
        const CISLitLocation *parent = &m_iterator->m_district;
        CISLitLocation set = *parent;
        if (!isNullLocation(&set)) {
            CLwtColumns columns;
            columns.m_number = number;
            columns.m_type = ColumnSet;
            if (m_pool->prepare(&columns, 1)) {
                SLwtNameResult results[PageSize];
                int first = 0;
                int amount = getLitResultAmount(m_pool);
                if (amount > 0) {
                    int count;
                    do {
                        count = m_pool->find(first, first + PageSize - 1, 0, 0, (CISLitSearchMatch *)results, 0, 0, 0);
                        for (unsigned short i = 0; i < count; i++) {
                            if (isSameLocation(*(const CISLitLocation *)results[i].m_first, set)) {
                                copyLitText(m_set, results[i].m_name, TextSize);
                                count = 0;
                                break;
                            }
                        }
                        first += count;
                    } while (isLess(first, amount) & isDifferent(count, 0));
                }
            }
        } else {
            CLwtColumns columns;
            columns.m_number = number;
            columns.m_type = ColumnSet;
            if (m_pool->prepare(&columns, 1)) {
                SLwtNameResult sets[PageSize];
                int count = getLitResultAmount(m_pool);
                if ((short)count > PageSize)
                    count = PageSize;
                short i = count;
                columns.m_type = ColumnCountry;
                if (i > 0) {
                    if (m_pool->find(0, i - 1, 0, 0, (CISLitSearchMatch *)sets, 0, 0, 0) > 0) {
                        for (i--; i >= 0; i--) {
                            copyLitText(columns.m_columns[ColumnSet].m_text, sets[i].m_name, CISLitColumns::TextSize);
                            if (m_pool->prepare(&columns, 1)) {
                                SLwtNameResult results[PageSize];
                                CLwtTextQuery query(abbreviationFormat, CLwtTextQuery::LanguageSchema, (void *)m_4);
                                int first = 0;
                                int amount = getLitResultAmount(m_pool);
                                if (amount > 0) {
                                    int found;
                                    do {
                                        found = m_pool->find(first, first + PageSize - 1, 0, 0, (CISLitSearchMatch *)results, 0, (CISLitCodeTable *)&query, 0);
                                        for (unsigned short j = 0; j < found; j++) {
                                            const char *text = results[j].m_name;
                                            while (isDifferent(*text, 0) & isDifferent(*text, '|'))
                                                text++;
                                            if (*text == '|' && compareLitText(text + 1, m_abbreviation) == 0) {
                                                copyLitText(m_set, sets[i].m_name, TextSize);
                                                return;
                                            }
                                        }
                                        first += found;
                                    } while (isLess(first, amount) & isDifferent(found, 0));
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

int CLwtCountryDetails::handleRequest(CNavDataQueue *queue)
{
    int isFound = 0;
    SLwtCountryRequest *request = (SLwtCountryRequest *)getRequest(queue);
    SLwtCountryResult *result = (SLwtCountryResult *)getResultMessage(request, sizeof *result, SLwtCountryResult::Type);
    if (isSet(request) & isSet(result)) {
        result->m_isValid = 0;
        memset(result->m_set, 0, sizeof result->m_set + sizeof result->m_name + 4 * FieldSize + sizeof result->m_characters + sizeof result->m_statistics);
        if (m_pool && m_4) {
            reset();
            int isSpelling = request->m_flags & 1;
            int isCounting = request->m_flags >> 1 & 1;
            if (request->m_operation == SLwtCountryRequest::ResolveSet || request->m_operation == SLwtCountryRequest::ResolveCountry) {
                int column = request->m_operation != SLwtCountryRequest::ResolveSet;
                if (column == ColumnCountry || m_hasSets) {
                    if (findItemByName(request->m_columns.m_columns[column].m_text, column) && translateItemByAbbreviation(column, request->m_columns.m_number)) {
                        if (column == ColumnCountry && m_hasSets) {
                            findCountrySet(request->m_columns.m_number);
                            if (!m_set[0])
                                lwtTrace(lwtTraceInfo, countrySetNotFound);
                        }
                        fillResult(result);
                        isFound = 1;
                    }
                } else {
                    lwtTrace(lwtTraceInfo, noCountrySets);
                }
            } else if (request->m_operation == SLwtCountryRequest::ResolveAbbreviation) {
                if ((m_hasSets && findSetByAbbreviation(request->m_abbreviation, request->m_kind, request->m_columns.m_number))
                    || findByAbbreviation(request->m_abbreviation, request->m_kind, request->m_columns.m_number)) {
                    lwtTrace(lwtTraceInfo, abbreviationResolved);
                    isFound = 1;
                    fillResult(result);
                } else {
                    lwtTrace(lwtTraceInfo, abbreviationNotResolved);
                }
            } else {
                lwtTrace(lwtTraceInfo, unknownOperation, request->m_operation);
            }
            if (isFound) {
                if (isSpelling) {
                    CLwtSpellChars spellChars;
                    if (spellChars.openDatabase()) {
                        CISLitColumns columns = request->m_columns;
                        if (request->m_operation == SLwtCountryRequest::ResolveAbbreviation) {
                            copyLitText(columns.m_columns[ColumnSet].m_text, result->m_set, TextSize);
                            copyLitText(columns.m_columns[ColumnCountry].m_text, result->m_name, TextSize);
                            columns.m_type = columns.m_columns[ColumnCountry].m_text[0] || !m_hasSets;
                        }
                        isFound = spellChars.getSpellChars(&columns, result->m_characters, sizeof result->m_characters, isCounting ? result->m_statistics : 0,
                                                           isCounting ? sizeof result->m_statistics : 0);
                    }
                }
            }
            result->m_isValid = 1;
        }
        releaseResultMessage(request, sizeof *result);
    } else {
        lwtTrace(lwtTraceInfo, noResultMessage);
    }
    return isFound;
}
