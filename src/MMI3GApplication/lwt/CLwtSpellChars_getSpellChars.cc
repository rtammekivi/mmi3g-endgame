/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN14CISLitLocationC1Ev=0x0822c3c6 memcpy=0x08049910 sscanf=0x0804b4d8 __fpscr_values=0x09a61230 _ZN23CLitCharacterStatisticsC1EP22CISLitDatabaseIterator=0x092541d0 */
#include "CLitCharacterStatistics.h"
#include "CLwtSpellChars.h"
#include "lwtTracing.h"

extern "C" {
int sscanf(const char *text, const char *format, ...);
void *memcpy(void *target, const void *source, unsigned size);
}

int encodeUtf8(int character, char *text) __asm__("FUN_08cd039e");
int printText(char *text, int size, const char *format, ...) __asm__("FUN_08e85840");

extern const char formatColumn[] __asm__("s_09920b04");
extern const char charactersTooLong[] __asm__("s_09920b08");
extern const char formatCount[] __asm__("s_09920b54");
extern const char formatPercentage[] __asm__("s_09920b58");
extern const char statisticsTooLong[] __asm__("s_09920b60");

enum { CharacterAmount = 256, Utf8Size = 8, FirstReversedColumn = 8, LastReversedColumn = 18 };

static inline int isSet(const void *pointer)
{
    return pointer != 0;
}

static inline int isEqual(int first, int second)
{
    return first == second;
}

int CLwtSpellChars::getSpellChars(CISLitColumns *const columns, char *characters, unsigned size, char *statistics, unsigned statisticsSize)
{
    unsigned count = 0;
    unsigned sum = 0;
    CISLitSearch *search = 0;
    unsigned values[CharacterAmount];
    unsigned short code;
    CLitCharacterStatistics reader(m_iterator);
    unsigned short column;
    char text[Utf8Size];
    CISLitLocation location;
    column = 0xffff;
    if (characters
        && ((findName(&location, columns->m_columns[1].m_text) && m_pool->prepare(columns, 1) && (search = m_pool->getSearch()))
            || (!columns->m_columns[0].m_text[0] && !columns->m_columns[1].m_text[0]))) {
        if (isEqual(columns->m_type, 1) & isSet(columns->m_columns[1].m_text)) {
            column = 0;
        } else if (search) {
            column = search->getType();
        } else {
            location.reset();
            column = 0;
        }
        int isReversed = 0;
        if (columns->m_type >= FirstReversedColumn && columns->m_type <= LastReversedColumn) {
            isReversed = 1;
            sscanf(columns->m_columns[columns->m_type - 1].m_text, formatColumn, &column);
        }
        if (reader.open(&location, isReversed, column)) {
            char *character = characters;
            char *statistic = statistics;
            unsigned amount = reader.getAmount();
            unsigned i = 0;
            if (amount) {
                do {
                    values[i] = 0;
                    if (reader.getCharacter(i, &code, reinterpret_cast<int *>(&count)) && character < characters + size) {
                        if (m_isUtf8) {
                            unsigned length = encodeUtf8(code, text);
                            if (character + length < characters + size) {
                                memcpy(character, text, length);
                                character += length;
                            }
                        } else {
                            *character++ = code;
                        }
                        values[i] = count;
                        sum += count;
                    } else {
                        lwtTrace(lwtTraceInfo, charactersTooLong);
                        *characters = 0;
                        if (statistics)
                            *statistics = 0;
                    }
                } while (++i < amount);
            }
            if (isSet(statistics)) {
                for (unsigned i = 0; i < amount && statistic <= statistics + statisticsSize; i++) {
                    if (m_isCounting) {
                        statistic += printText(statistic, statistics + statisticsSize - statistic, formatCount, values[i]);
                    } else {
                        float percentage;
                        if (sum)
                            percentage = static_cast<float>(values[i]) / static_cast<float>(sum) * 100.0f;
                        else
                            percentage = 0.0f;
                        statistic += printText(statistic, statistics + statisticsSize - statistic, formatPercentage, percentage);
                    }
                }
                if (statistic > statistics + statisticsSize - 1) {
                    lwtTrace(lwtTraceInfo, statisticsTooLong);
                    *characters = 0;
                    *statistics = 0;
                }
            }
            if (character > characters + size)
                *(characters + size - 1) = 0;
            if (isSet(statistics) & isSet(statistic)) {
                if (statistic >= statistics + statisticsSize)
                    *(statistics + statisticsSize - 1) = 0;
            }
        }
    }
    return 0;
}
