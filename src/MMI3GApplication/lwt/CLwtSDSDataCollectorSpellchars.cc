/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN24CLwtSDSDataCollectorBaseC2Ev=0x08f20780 _ZN14CLwtSpellCharsC1Ev=0x08f1a1dc _ZN30CLwtSDSDataCollectorSpellcharsC1EP13CISLitColumnsii=0x08f20810 _ZTV30CLwtSDSDataCollectorSpellchars=0x099219ac memset=0x0804b7cc strncpy=0x0804b1ac strlen=0x0804cc08 memcpy=0x08049910 */
#pragma interface

#include "CLwtLitAccess.h"
#include "CLwtSDSDataCollector.h"
#include "CLwtSpellChars.h"
#include "lwtTracing.h"

extern "C" {
void *memset(void *target, int value, unsigned size);
char *strncpy(char *target, const char *source, unsigned size);
unsigned strlen(const char *text);
void *memcpy(void *target, const void *source, unsigned size);
}
int getUtf8Length(const char *text) __asm__("FUN_08e7e2a4");

extern const char typeNotSupported[] __asm__("s_09921a00");

class CLwtSDSDataCollectorSpellchars : public CLwtSDSDataCollectorBase {
public:
    enum { TextSize = 2048, CharacterSize = 11, StatisticsSize = 32, CharacterAmount = 256 };

    CLwtSDSDataCollectorSpellchars(CISLitColumns *columns, int hasStatistics, int isFirst);
    virtual ~CLwtSDSDataCollectorSpellchars();
    virtual int getData(int type, char *buffer, int size) __asm__("FUN_08f20920");
    virtual int moveToFirst() __asm__("FUN_08f209a4");
    virtual int moveToNext() __asm__("FUN_08f20af8");

private:
    CISLitColumns *m_columns;
    int m_hasStatistics;
    int m_isFirst;
    CLwtSpellChars m_job;
    const char *m_position;
    const char *m_statisticsPosition;
    char m_characters[TextSize];
    char m_statistics[TextSize];
    char m_character[CharacterSize];
    char m_statistic[StatisticsSize];
};

CLwtSDSDataCollectorSpellchars::CLwtSDSDataCollectorSpellchars(CISLitColumns *columns, int hasStatistics, int isFirst)
    : m_columns(columns), m_hasStatistics(hasStatistics), m_isFirst(isFirst), m_position(0), m_statisticsPosition(0)
{
    memset(m_characters, 0, sizeof m_characters);
    memset(m_statistics, 0, sizeof m_statistics);
    memset(m_character, 0, sizeof m_character);
    memset(m_statistic, 0, sizeof m_statistic);
    m_job.openTexts();
}

int CLwtSDSDataCollectorSpellchars::getData(int type, char *buffer, int size)
{
    int length = 0;
    if (buffer) {
        *buffer = 0;
        switch (type) {
        case ColumnText:
            strncpy(buffer, m_character, sizeof m_character);
            break;
        case ColumnStatistics:
            if (!m_isFirst)
                strncpy(buffer, m_statistic, sizeof m_statistic);
            break;
        default:
            lwtTrace(lwtTraceInfo, typeNotSupported, type);
            break;
        }
        length = strlen(buffer);
    }
    return length;
}

int CLwtSDSDataCollectorSpellchars::moveToNext()
{
    int hasNext = 0;
    memset(m_character, 0, sizeof m_character);
    memset(m_statistic, 0, sizeof m_statistic);
    if (m_position && *m_position) {
        unsigned length = getUtf8Length(m_position);
        if (length <= 8) {
            char *character = m_character;
            *character++ = '"';
            if (*m_position == '"')
                *character++ = '\\';
            memcpy(character, m_position, length);
            character[length] = '"';
            m_position += length;
        }
        if (*m_character) {
            if (m_hasStatistics && m_statisticsPosition && *m_statisticsPosition) {
                unsigned i = 0;
                while (*m_statisticsPosition != ',') {
                    m_statistic[i++] = *m_statisticsPosition++;
                    if (i >= sizeof m_statistic)
                        break;
                    if (!*m_statisticsPosition)
                        break;
                }
                if (*m_statisticsPosition == ',')
                    m_statisticsPosition++;
            }
            hasNext = 1;
        }
    }
    return hasNext;
}
