/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: ldiv=0x0804c214 memcpy=0x08049910 */
#pragma interface
#include "tmcStoredMessage.h"

struct ldiv_t {
    int quot;
    int rem;
};

extern "C" ldiv_t ldiv(long numerator, long denominator);

class CTmcTextTable;

struct STmcTextValues {
    int m_type;
    int m_value;
    short (*m_format)(int id, int value, char *text, int size, int language);
};

struct STmcTextValueSet {
    STmcTextValues m_values[6];
};

extern const STmcTextValueSet tmcEventValues __asm__("d_0942fa0c");
extern unsigned tmcMissingValues __asm__("d_09c9a254");

enum {
    TmcTextFarKilometres = 2290,
    TmcTextKilometres = 2289,
    TmcTextMiles = 2292,
    TmcTextHalfMiles = 2293,
    TmcTextFarMiles = 2294,
    TmcTextMinutes = 2295,
    TmcTextHour = 2296,
    TmcTextHours = 2297
};

CTmcTextTable *tmcTextTable() __asm__("FUN_08263fb0");
int navFormatText(CTmcTextTable *table, int id, char *text, short size, int language, const STmcTextValues *values, short count,
                  int flags) __asm__("FUN_08ea3628");
int navCopyText(CTmcTextTable *table, int id, char *text, short size, int language) __asm__("FUN_08ea36cc");
int tmcFormatText(int id, char *text, int size, int language, const STmcTextValues *values, int count, int flags) __asm__("FUN_0826407c");
int tmcCopyText(int id, char *text, int size, int language) __asm__("FUN_082640e8");
short tmcFormatKilometres(int id, int metres, char *text, int size, int language) __asm__("FUN_082645f4");
short tmcFormatMiles(int id, int metres, char *text, int size, int language) __asm__("FUN_08264750");
short tmcFormatYards(int id, int metres, char *text, int size, int language) __asm__("FUN_082646dc");
short tmcFormatMinutes(int id, int minutes, char *text, int size, int language) __asm__("FUN_0826484c");
unsigned short tmcEventTextId(const STmcEvent *event) __asm__("FUN_08264534");
int textLength(const char *text) __asm__("FUN_0804cc08");
char *copyText(char *to, const char *from, unsigned size) __asm__("FUN_08edb6a0");
int navPrint(char *text, int size, const char *format, ...) __asm__("FUN_08e85840");

static inline int hasBoth(const void *first, const void *second)
{
    return first && second;
}

static inline int isWanted(const void *text, int size)
{
    return text && size;
}

int tmcFormatText(int id, char *text, int size, int language, const STmcTextValues *values, int count, int flags)
{
    CTmcTextTable *table = tmcTextTable();
    int length = navFormatText(table, id, text, size, language, values, count, flags);
    if (length > 0)
        length--;
    else if (isWanted(text, size))
        *text = 0;
    return length;
}

int tmcCopyText(int id, char *text, int size, int language)
{
    CTmcTextTable *table = tmcTextTable();
    int length = navCopyText(table, id, text, size, language);
    return length - (length > 0);
}

unsigned short tmcEventTextId(const STmcEvent *event)
{
    if (event) {
        unsigned code = tmcEventTextCode(event->m_code);
        if (code - 2304 <= 255)
            return code + 293;
        if (code - 2048 <= 3)
            return code + 293;
        if (code - 1 <= 2046)
            return code + 100;
    }
    return 0;
}

short tmcFormatKilometres(int id, int metres, char *text, int size, int language)
{
    char format[40];
    metres /= 1000;
    if (metres > 100)
        return tmcCopyText(TmcTextFarKilometres, text, size, language);
    if (metres > 0) {
        int length = tmcCopyText(TmcTextKilometres, format, sizeof format, language);
        if (length <= 0)
            return length;
        return navPrint(text, size, format, metres);
    }
    return 0;
}

short tmcFormatMiles(int id, int metres, char *text, int size, int language)
{
    char format[40];
    if (metres > 100000)
        return tmcCopyText(TmcTextFarMiles, text, size, language);
    if (metres > 0) {
        ldiv_t miles = ldiv((unsigned)(metres * 407) >> 16, 10);
        switch (miles.rem) {
        case 8:
        case 9:
            miles.quot++;
            break;
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            if (tmcCopyText(TmcTextHalfMiles, format, sizeof format, language) > 0)
                return navPrint(text, size, format, miles.quot, 5);
            break;
        }
        int length = tmcCopyText(TmcTextMiles, format, sizeof format, language);
        if (length <= 0)
            return length;
        return navPrint(text, size, format, miles.quot);
    }
    return 0;
}

short tmcFormatMinutes(int id, int minutes, char *text, int size, int language)
{
    char format[40];
    int length = 0;
    if (minutes > 0) {
        if (minutes == 60) {
            length = tmcCopyText(TmcTextHour, format, sizeof format, language);
            if (length > 0) {
                tmcMissingValues &= ~2;
                return navPrint(text, size, format);
            }
        } else {
            int value = minutes;
            if (minutes < 60) {
                length = tmcCopyText(TmcTextMinutes, format, sizeof format, language);
            } else {
                length = tmcCopyText(TmcTextHours, format, sizeof format, language);
                value = minutes / 60;
            }
            if (length > 0) {
                tmcMissingValues &= ~2;
                length = navPrint(text, size, format, value);
            }
        }
    }
    return length;
}

int tmcFormatEvent(char *text, unsigned size, const char *prefix, const STmcEvent *event, int unit, unsigned *missing)
    __asm__("FUN_08264928");

int tmcFormatEvent(char *text, unsigned size, const char *prefix, const STmcEvent *event, int unit, unsigned *missing)
{
    if (hasBoth(event, text) && size) {
        STmcTextValueSet set = tmcEventValues;
        STmcTextValues *values = set.m_values;
        if ((unsigned)(unit - 2) <= 1) {
            values[0].m_format = tmcFormatMiles;
            values[2].m_format = tmcFormatYards;
        }
        values[0].m_value = event->m_length;
        values[2].m_value = event->m_quantifier;
        values[4].m_value = event->m_supplement;
        tmcMissingValues = 0;
        if (event->m_code < 2048 && event->m_quantifier)
            tmcMissingValues = 1;
        if (event->m_code < 2048 && event->m_supplement)
            tmcMissingValues |= 2;
        char *target = text;
        unsigned rest = size;
        unsigned length;
        if (prefix && *prefix) {
            copyText(text, prefix, size);
            target = text + (length = textLength(prefix));
            if (size < length)
                return textLength(text);
            rest = size - length;
        } else {
            length = 0;
        }
        int result = tmcFormatText(tmcEventTextId(event), target, rest, 0, values, 6, 0);
        if (result < 0) {
            *text = 0;
        } else {
            result += length;
            if (missing)
                *missing = tmcMissingValues;
        }
        return result;
    }
    return -1;
}
