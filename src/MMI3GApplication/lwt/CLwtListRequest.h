#ifndef CLWTLISTREQUEST_H
#define CLWTLISTREQUEST_H

#pragma interface

#include "CLwtSpellChars.h"

struct CLwtListItem {
    enum { TextSize = 120 };

    char m_text[TextSize];
    int m_number;
};

class CLwtListRequest : public CLwtJobBase {
public:
    enum { ItemAmount = 30 };

    CLwtListRequest();
    virtual ~CLwtListRequest();
    virtual int handleRequest(CNavDataQueue *queue);

    int request(CISLitColumns *columns, int isFirst, int mode) __asm__("FUN_08f1f168");
    const char *getText(unsigned short index) const __asm__("FUN_08f221dc");
    int getNumber(unsigned short index) const __asm__("FUN_08f221fe");

    CLwtListItem m_items[ItemAmount];
    short m_first;
    short m_amount;
    int m_3740[2];
};

#endif
