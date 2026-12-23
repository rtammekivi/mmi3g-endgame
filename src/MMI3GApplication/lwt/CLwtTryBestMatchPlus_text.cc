/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: strncpy=0x0804b1ac */
#include "CLwtTryBestMatchPlus.h"
#include "lwtTracing.h"

extern "C" char *strncpy(char *target, const char *source, unsigned size);

enum { CharacterDigit = 4, CharacterAlphanumeric = 7, EncodingLatin1 = 2, EncodingUtf8 = 4 };

extern const unsigned char characterTypes[] __asm__("d_098758f5");
extern const char notLatin1[] __asm__("s_0991ef04");
extern const char notUtf8[] __asm__("s_0991ef3c");

class CTextNormalizer {
public:
    void initialize(int encoding, int mode) __asm__("FUN_08277a90");
    int convert(const char *source, char *target, int size) __asm__("FUN_08e7e25c");

private:
    int m_values[4];
};

int decodeUtf8Text(const char *source, unsigned *target, int size) __asm__("FUN_08e7e694");
int encodeLatin1(const unsigned *source, char *target, int size) __asm__("FUN_08e7e848");
int decodeLatin1(const char *source, unsigned *target, int size) __asm__("FUN_08e7e7dc");
int encodeUtf8Text(const unsigned *source, char *target, int size) __asm__("FUN_08e7e708");
void simplifyText(const char *source, char *target, int size) __asm__("FUN_08277e44");

static inline int isDifferent(int first, int second)
{
    return first != second;
}

static inline int isEqual(int first, int second)
{
    return first == second;
}

static inline int isAtMost(int value, int maximum)
{
    return value <= maximum;
}

static inline int isNull(const void *pointer)
{
    return pointer == 0;
}

static inline int isInside(unsigned char value, unsigned char amount)
{
    return value <= amount;
}

static inline int isLetter(char character)
{
    return isInside(character - 'A', 25) | isInside(character - 'a', 25);
}

static inline int isDigit(int character)
{
    return *(character + characterTypes) >> 2 & 1;
}

int CLwtTryBestMatchPlus::isList(const char *text)
{
    if (text) {
        while (isDifferent(*text, 0) & isDifferent(*text, ','))
            text++;
        return *text == ',';
    }
    return 0;
}

void CLwtTryBestMatchPlus::splitCountryCode(char *text, char **country, char **name)
{
    if (isNull(country) | isNull(name))
        return;
    if (!text || !*text) {
        *country = *name = 0;
        return;
    }
    char *end = text;
    while (isDifferent(*end, 0) & isDifferent(*end, '-'))
        end++;
    char *first = text;
    char *second = end;
    if (*end == '-') {
        *end = 0;
        first = end;
        second = text;
        if (isLetter(*text)) {
            first++;
        } else {
            first = text;
            second = end;
        }
    }
    while (*second == ' ')
        second++;
    end = second;
    while (isDifferent(*end, 0) & isDifferent(*end, ' '))
        end++;
    if (*end == ' ')
        *end = 0;
    while (isEqual(*first, ' ') | isEqual(*first, '-'))
        first++;
    *name = first;
    *country = second;
}

void CLwtTryBestMatchPlus::normalizeDialCode(char *text)
{
    if (text) {
        const char *source = text;
        char *target = text;
        char *plus = 0;
        for (; *source; source++) {
            if (!plus && *source == '+') {
                plus = target;
                *target++ = *source;
            } else if (isDigit((unsigned char)*source)) {
                *target++ = *source;
            }
        }
        *target = 0;
        if (plus != text)
            *text = 0;
    }
}

void CLwtTryBestMatchPlus::convertText(char *target, const char *source, int size)
{
    if (isNull(target) | isAtMost(size, 0))
        return;
    if (!source) {
        *target = 0;
        return;
    }
    if (m_isUtf8Interface == 1) {
        if (!m_isUtf8Database) {
            unsigned text[TextSize];
            if (decodeUtf8Text(source, text, TextSize) == -1 || encodeLatin1(text, (char *)source, TextSize) == -1)
                lwtTrace(lwtTraceInfo, notLatin1, source);
        }
    } else if (m_isUtf8Interface == 0) {
        if (m_isUtf8Database == 1) {
            unsigned text[TextSize];
            if (decodeLatin1(source, text, TextSize) == -1 || encodeUtf8Text(text, (char *)source, TextSize) == -1)
                lwtTrace(lwtTraceInfo, notUtf8, source);
        }
    }
    if (m_isUtf8Database == 0) {
        CTextNormalizer normalizer;
        normalizer.initialize(EncodingLatin1, 1);
        normalizer.convert(source, target, TextSize);
    } else if (m_isUtf8Database == 1) {
        CTextNormalizer normalizer;
        normalizer.initialize(EncodingUtf8, 1);
        normalizer.convert(source, target, TextSize);
    }
    char *start = target;
    while (*target)
        target++;
    do {
        *target-- = 0;
    } while (target >= start && *target == ' ');
}

void CLwtTryBestMatchPlus::normalizeRequest(const CISLitColumns *columns)
{
    char text[TextSize];
    char *country;
    char *name;
    convertText(m_instance->m_request.m_columns[ColumnCountry].m_text, columns->m_columns[ColumnCountry].m_text, TextSize);
    copyLitText(m_instance->m_request.m_columns[ColumnCity].m_text, columns->m_columns[ColumnCity].m_text, TextSize);
    convertText(m_instance->m_request.m_columns[ColumnPostalCode].m_text, columns->m_columns[ColumnPostalCode].m_text, TextSize);
    strncpy(text, m_instance->m_request.m_columns[ColumnPostalCode].m_text, TextSize);
    simplifyText(text, m_instance->m_request.m_columns[ColumnPostalCode].m_text, TextSize);
    convertText(m_instance->m_request.m_columns[ColumnStreet].m_text, columns->m_columns[ColumnStreet].m_text, TextSize);
    strncpy(text, m_instance->m_request.m_columns[ColumnStreet].m_text, TextSize);
    simplifyText(text, m_instance->m_request.m_columns[ColumnStreet].m_text, TextSize);
    convertText(m_instance->m_request.m_columns[ColumnHouseNumber].m_text, columns->m_columns[ColumnHouseNumber].m_text, TextSize);
    splitCountryCode(m_instance->m_request.m_columns[ColumnCity].m_text, &country, &name);
    copyLitText(m_instance->m_request.m_columns[ColumnCountry].m_text,
                m_instance->m_request.m_columns[ColumnCountry].m_text[0] ? m_instance->m_request.m_columns[ColumnCountry].m_text : country, TextSize);
    copyLitText(m_instance->m_request.m_columns[ColumnCity].m_text, name, TextSize);
    if (!m_instance->m_request.m_columns[ColumnCountry].m_text[0]) {
        copyLitText(m_instance->m_request.m_columns[ColumnCountry].m_text, columns->m_columns[ColumnCountryCode].m_text, TextSize);
        normalizeDialCode(m_instance->m_request.m_columns[ColumnCountry].m_text);
    }
    if (!m_instance->m_request.m_columns[ColumnCountry].m_text[0]) {
        copyLitText(m_instance->m_request.m_columns[ColumnCountry].m_text, columns->m_columns[ColumnDialCode].m_text, TextSize);
        normalizeDialCode(m_instance->m_request.m_columns[ColumnCountry].m_text);
    }
    if (!m_instance->m_request.m_columns[ColumnCountry].m_text[0])
        getCountryFromCarPosition(m_instance->m_request.m_columns[ColumnCountry].m_text);
    splitHouseNumber(&m_instance->m_request);
}
