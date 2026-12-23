#ifndef CLWTSDSDATACOLLECTORSPELLCHARS_H
#define CLWTSDSDATACOLLECTORSPELLCHARS_H

#pragma interface

#include "CLwtSDSDataCollector.h"
#include "CLwtSpellChars.h"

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

#endif
