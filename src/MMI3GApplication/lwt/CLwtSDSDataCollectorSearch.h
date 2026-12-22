#ifndef CLWTSDSDATACOLLECTORSEARCH_H
#define CLWTSDSDATACOLLECTORSEARCH_H

#pragma interface

#include "CISLitSearch.h"
#include "CLwtSDSDataCollector.h"

class CLwtSDSDataCollectorSearch : public CLwtSDSDataCollectorBase {
public:
    enum { PhonemeSize = 256, PhonemeFlags = 373, BufferSize = 1024 };

    CLwtSDSDataCollectorSearch(CISLitSearch *search, const char *separator, int isLatin1);
    virtual ~CLwtSDSDataCollectorSearch();
    virtual int getData(int type, char *buffer, int size) __asm__("FUN_08f22b4c");
    virtual int moveToFirst() __asm__("FUN_08f22a48");
    virtual int moveToNext() __asm__("FUN_08f22a98");

private:
    CISLitSearch *m_search;
    const char *m_text;
    char m_phoneme[PhonemeSize];
    CISLitLocation m_location;
    CISLitLocation m_first;
    int m_isLatin1;
    const char *m_separator;
};

#endif
