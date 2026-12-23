#ifndef CLWTZIPCITYLIST_H
#define CLWTZIPCITYLIST_H

#pragma interface

#include "CLwtListReply.h"
#include "CLwtJobBase.h"
#include "CLwtTextQuery.h"

struct SLwtZIPCityRequest : public SLwtRequest {
    enum { TextSize = 120 };

    int m_16;
    CISLitColumns m_columns;
    int m_flags[2];
    char m_prefix[TextSize];
    unsigned m_maximum;
    int m_isBackward;
    char m_city[TextSize];
    char m_format[TextSize];
};

class CLwtZIPCityList : public CLwtJobBase {
public:
    enum { CodeAmount = 31, CodeSize = 16, MaximumAmount = 30, TextSize = 120 };
    enum { ColumnCode = 2, ColumnCity = 3 };

    CLwtZIPCityList();
    virtual ~CLwtZIPCityList();
    virtual int handleRequest(CNavDataQueue *queue) __asm__("FUN_08f0e348");

    int buildZIPList(CISLitColumns *columns) __asm__("FUN_08f0de4c");
    int addCities(CLwtListReply *reply, const char *city, const char *format, int &isComplete) __asm__("FUN_08f0e0e0");

private:
    CLwtColumns m_columns;
    char m_codes[CodeAmount][CodeSize];
    unsigned short m_amount;
    unsigned short m_index;
    int m_hasNext;
    int m_hasPrevious;
    char m_prefix[TextSize];
    int m_prefixSize;
    unsigned m_maximum;
    int m_isBackward;
    unsigned m_cityAmount;
};

#endif
