#ifndef CLWTPHONEMEREADER_H
#define CLWTPHONEMEREADER_H

#pragma interface

#include "CISLitDatabaseIterator.h"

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
    int m_values[197];
    int m_hasPhonemes;
    CLwtPhonemeItem m_items[1];
};

class CLwtPhonemeReader {
public:
    int read(CLwtPhonemeItem *item, unsigned size, int language) __asm__("FUN_08f1a860");
    int setTexts(SLwtPhonemeReply *reply, int country) __asm__("FUN_08f1a9b8");

private:
    CISLitDatabaseIterator *m_iterator;
    CISLitLocation m_location;
};

#endif
