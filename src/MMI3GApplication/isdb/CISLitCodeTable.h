#ifndef CISLITCODETABLE_H
#define CISLITCODETABLE_H

#pragma interface

#include "CISLitDatabaseIterator.h"

class CISLitCodeTable {
public:
    enum { FormatSize = 120, KindSmall = 6000, KindLarge = 6001, SmallestEntry = 5 };

    const char *findTable(int country, int table, unsigned code, int *amount, unsigned *first, unsigned *last) __asm__("FUN_08cce094");
    int getCodes(int country, int table, int code, int maximum, int *codes) __asm__("FUN_08cce1a4");
    void format(const char *data, int size, char *text) const __asm__("FUN_08cce368");
    void formatEntry(const char *data, char *text) __asm__("FUN_08cce540");
    int convert(int country, int table, char *text) __asm__("FUN_08cce590");
    int findText(int country, int table, char *text) __asm__("FUN_08cce738");
    int findText(CISLitLocation location, char *text) __asm__("FUN_08cce738");
    int getText(int country, int table, int code, int size, char *text) __asm__("FUN_08cce860");

    const char *findEntry(int first, int second) const
    {
        if (m_iterator.m_firstTile == m_kind && (int)m_iterator.m_poiAmount > 4) {
            const char *data = getRecord();
            if (data && readShort(data) == first && readShort(data + 2) == second)
                return data;
        }
        return 0;
    }

    const char *getRecord() const
    {
        const char *data = m_iterator.m_blockHeader.m_text;
        data += (unsigned short)m_iterator.m_flagsPoi;
        return data;
    }

    static int isUnset(CISLitLocation location) { return location.m_block < 0; }
    static int isMissing(const void *data) { return data == 0; }
    static int isAtMost(int value, int limit) { return value <= limit; }
    static int isAbove(int value, int limit) { return value > limit; }

    static int readShort(const char *data) { return ((unsigned char)data[0] << 8) + (unsigned char)data[1]; }

    char m_format[FormatSize];
    int m_kind;
    CISLitDatabaseIterator m_iterator;
};

#endif
