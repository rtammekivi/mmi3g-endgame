#ifndef CLWTGETDETAILS_H
#define CLWTGETDETAILS_H

#pragma interface

#include "CLwtJobBase.h"

struct SLwtCoordinates {
    int m_x;
    int m_y;
};

struct SLwtDetailsRequest : public SLwtRequest {
    enum { CategoryShift = 5, IdentifierShift = 10, TextSize = 120 };

    int m_16;
    CISLitColumns m_columns;
    unsigned m_flags;
    int m_116c;
    char m_texts[132];
    char m_identifier[TextSize];
};

struct SLwtDetailsResult : public SLwtResult {
    enum { Type = 3 };

    CISLitColumns m_columns;
};

class CLwtGetDetails : public CLwtJobBase {
public:
    CLwtGetDetails(CISLitColumns *columns) __asm__("FUN_08f07270");
    virtual ~CLwtGetDetails();
    virtual int handleRequest(CNavDataQueue *queue) __asm__("FUN_08f0ce60");

    unsigned rateMatch(const char *name, const char *text) __asm__("FUN_08f0cc38");
    void alterCityPosition(SLwtCoordinates *position) __asm__("FUN_08f0cc94");

private:
    CISLitColumns *m_columns;
};

#endif
