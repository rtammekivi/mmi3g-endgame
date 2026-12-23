#ifndef CLWTSDSDATACOLLECTORSTRLIST_H
#define CLWTSDSDATACOLLECTORSTRLIST_H

#pragma interface

#include "CISLitDatabaseIterator.h"
#include "CLwtSDSDataCollector.h"

class CLwtSDSDataCollectorStrList : public CLwtSDSDataCollectorBase {
public:
    enum { LanguageAmount = 4, LanguageSize = 8, BufferSize = 1024, UnusedBits = 2 };

    CLwtSDSDataCollectorStrList(int amount, const char *items, CISLitDatabaseIterator *iterator, int size, int isLatin1);
    virtual ~CLwtSDSDataCollectorStrList();
    virtual int getData(int type, char *buffer, int size) __asm__("FUN_08f21964");
    virtual int moveToFirst() __asm__("FUN_08f21c88");
    virtual int moveToNext() __asm__("FUN_08f21cb4");

    int addLanguage(const char *language) __asm__("FUN_08f21d0c");

protected:
    const char *m_items;
    const char *m_item;
    CISLitDatabaseIterator *m_iterator;
    int m_size;
    int m_isLatin1;
    int m_amount;
    int m_index;
    unsigned m_languageAmount;
    char m_languages[LanguageAmount][LanguageSize];
};

class CLwtSDSDataCollectorStrListML : public CLwtSDSDataCollectorStrList {
public:
    enum { ItemSize = 1024, NoType = -1 };

    CLwtSDSDataCollectorStrListML(int amount, const char *items, CISLitDatabaseIterator *iterator, int size, int isLatin1);
    virtual ~CLwtSDSDataCollectorStrListML();
    virtual int getData(int type, char *buffer, int size) __asm__("FUN_08f216dc");

private:
    unsigned m_partAmount;
    unsigned m_part;
    char m_separator;
    int m_type;
    const char *m_position;
    char m_text[ItemSize];
};

#endif
