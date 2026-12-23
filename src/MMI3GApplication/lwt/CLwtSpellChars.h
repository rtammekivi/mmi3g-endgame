#ifndef CLWTSPELLCHARS_H
#define CLWTSPELLCHARS_H

#pragma interface

#include "CLwtJobBase.h"

class CLwtSpellChars : public CLwtJobBase {
public:
    CLwtSpellChars();
    virtual ~CLwtSpellChars();
    virtual int openDatabase() __asm__("FUN_08f1a254");
    virtual int handleRequest(CNavDataQueue *queue) __asm__("FUN_08f1a724");

    int findName(CISLitLocation *location, const char *text) __asm__("FUN_08f1a290");
    int isUtf8() const __asm__("FUN_08f20770");
    int getSpellChars(CISLitColumns *columns, char *characters, unsigned size, char *statistics, unsigned statisticsSize) __asm__("FUN_08f1a35c");

    int m_isUtf8;
    int m_isCounting;
};

#endif
