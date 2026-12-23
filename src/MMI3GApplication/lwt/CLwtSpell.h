#ifndef CLWTSPELL_H
#define CLWTSPELL_H

#pragma interface

#include "CLwtJobBase.h"

struct SLwtColumnsRequest : public SLwtRequest {
    int m_16;
    CISLitColumns m_columns;
};

struct SLwtSpellReply : public SLwtResult {
    enum { Type = 2, CharacterAmount = 256, TextSize = 120 };

    void init(int isUtf8) __asm__("FUN_08f0d5de");

    unsigned short m_characters[CharacterAmount];
    unsigned short m_amount;
    char m_text[TextSize];
    int m_isComplete;
    int m_isUtf8;
};

class CLwtSpell : public CLwtJobBase {
public:
    CLwtSpell() __asm__("FUN_08f0724c");
    virtual ~CLwtSpell();
    virtual int handleRequest(CNavDataQueue *queue) __asm__("FUN_08f0d60c");
};

#endif
