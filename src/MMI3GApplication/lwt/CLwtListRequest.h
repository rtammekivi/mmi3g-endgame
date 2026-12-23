#ifndef CLWTLISTREQUEST_H
#define CLWTLISTREQUEST_H

#pragma interface

#include "CLwtSpellChars.h"

struct CLwtListItem {
    enum { TextSize = 120 };

    char m_text[TextSize];
    int m_number;
};

class CLwtListReply;

class CLwtListRequest : public CLwtJobBase {
public:
    enum { ItemAmount = 30 };

    CLwtListRequest();
    virtual ~CLwtListRequest();
    virtual int handleRequest(CNavDataQueue *queue) __asm__("FUN_08f1f338");

    int prepare(const CISLitColumns *columns) __asm__("FUN_08f1ee08");
    int select(const CISLitColumns *columns, const CISLitSearchResult *results, unsigned amount, int isReset, int isBackward) __asm__("FUN_08f1ef58");
    void readItems(const CISLitSearchResult *results, unsigned amount, short country) __asm__("FUN_08f1f054");
    int addItem(const CLwtListItem *item, CLwtListReply *reply) __asm__("FUN_08f1f28c");
    int request(CISLitColumns *columns, int isReset, int isBackward) __asm__("FUN_08f1f168");
    const char *getText(unsigned short index) const __asm__("FUN_08f221dc");
    int getNumber(unsigned short index) const __asm__("FUN_08f221fe");

    CLwtListItem m_items[ItemAmount];
    short m_first;
    short m_amount;
    int m_hasPrevious;
    int m_hasNext;
};

#endif
