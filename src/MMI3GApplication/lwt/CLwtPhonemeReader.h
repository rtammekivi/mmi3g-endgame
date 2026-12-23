#ifndef CLWTPHONEMEREADER_H
#define CLWTPHONEMEREADER_H

#pragma interface

#include "CISLitDatabaseIterator.h"
#include "lwtPosition.h"

struct CLwtPhonemeItem {
    enum { TextSize = 120, HeaderSize = 126, EmptySize = 128 };

    CLwtPhonemeItem *getNext() __asm__("FUN_08f1a80a");
    int getSize() const __asm__("FUN_08f1a82c");

    unsigned short m_type;
    unsigned short m_next;
    char m_text[TextSize];
    char m_phoneme[1];
};

struct SLwtPhonemeReply {
    enum { TextSize = 120, DetailSize = 256, PhonemeSize = 2048, MaximumSize = 2968 };

    void init() __asm__("FUN_08f0cbe2");

    int m_queue;
    int m_handle;
    int m_error;
    int m_type;
    SLwtPosition m_position;
    unsigned m_index;
    short m_language;
    char m_name[TextSize];
    char m_details[DetailSize];
    char m_typeText[TextSize];
    char m_groupText[TextSize];
    char m_categoryText[TextSize];
    CISLitLocation m_location;
    int m_amount;
    int m_isFound;
    int m_hasPhonemes;
    CLwtPhonemeItem m_items[1];
};

class CLwtPhonemeReader {
public:
    CLwtPhonemeReader(CISLitDatabaseIterator *iterator, const CISLitLocation &location);
    int read(CLwtPhonemeItem *item, unsigned size, int language) __asm__("FUN_08f1a860");
    int setTexts(SLwtPhonemeReply *reply, int country) __asm__("FUN_08f1a9b8");

private:
    CISLitDatabaseIterator *const m_iterator;
    CISLitLocation m_location;
};

#endif
