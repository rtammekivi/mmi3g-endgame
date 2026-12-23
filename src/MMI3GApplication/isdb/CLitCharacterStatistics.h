#ifndef CLITCHARACTERSTATISTICS_H
#define CLITCHARACTERSTATISTICS_H

#pragma interface

#include "CISLitDatabaseIterator.h"

class CLitCharacterStatistics {
public:
    CLitCharacterStatistics(CISLitDatabaseIterator *iterator) __asm__("FUN_092541d0");
    int open(const CISLitLocation *location, int isReversed, int column) __asm__("FUN_092541f8");
    int getAmount() const __asm__("FUN_0925446c");
    int getCharacter(int index, unsigned short *character, int *count) const __asm__("FUN_092544ac");

private:
    enum {
        FirstTable = 10000,
        LastTable = 11099,
        ReversedOffset = 100,
        HeaderSize = 6,
        EntrySize = 6
    };

    int getSize() const { return m_iterator->m_poiAmount; }
    static int readShort(const unsigned char *data)
    {
        int value = *data++;
        return (value << 8) + *data;
    }

    CISLitDatabaseIterator *m_iterator;
    CISLitLocation m_first;
    CISLitLocation m_location;
    CISLitLocation m_table;
};

#endif
