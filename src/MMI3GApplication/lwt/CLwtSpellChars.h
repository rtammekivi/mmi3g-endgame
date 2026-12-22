#ifndef CLWTSPELLCHARS_H
#define CLWTSPELLCHARS_H

#pragma interface

#include "CISLitSearchPool.h"

class CLwtJobBase {
public:
    CLwtJobBase();
    virtual ~CLwtJobBase();
    virtual void handleRequest() = 0;

    int openDatabase() __asm__("FUN_08f0d9d8");

    int m_4;
    CISLitSearchPool *m_pool;
    CISLitDatabaseIterator *m_iterator;
};

class CLwtSpellChars : public CLwtJobBase {
public:
    CLwtSpellChars();
    virtual ~CLwtSpellChars();
    virtual void handleRequest();

    int openTexts() __asm__("FUN_08f1a254");
    int isUtf8() const __asm__("FUN_08f20770");
    int getSpellChars(CISLitColumns *columns, char *characters, unsigned size, char *statistics, unsigned statisticsSize) __asm__("FUN_08f1a35c");

    int m_isUtf8;
    int m_isCounting;
};

#endif
