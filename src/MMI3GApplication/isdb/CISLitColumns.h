#ifndef CISLITCOLUMNS_H
#define CISLITCOLUMNS_H

#pragma interface

#include "CISLitReader.h"

class CISLitColumns {
public:
    enum { ColumnAmount = 34, FirstAttribute = 7, TextSize = 120 };

    CISLitColumns();
    int isSorted() const __asm__("FUN_08ccb52c");
    int isAttribute() const __asm__("FUN_08ccb530");
    int getValueIndex() const __asm__("FUN_08ccb53c");
    int getNameIndex() const __asm__("FUN_08ccdba0");
    void reset() __asm__("FUN_08ccdbdc");
    int isText() const __asm__("FUN_08ccdc94");
    int getLastUsed(int amount) const __asm__("FUN_08ccdd00");
    int getSearchType(unsigned column) const __asm__("FUN_08ccdd2c");
    const CISLitArea *getArea(int column) const __asm__("FUN_08ccde0c");
    int getNextColumn(int column) const __asm__("FUN_08ccded8");
    void moveSeparator(int column) __asm__("FUN_08ccdf5c");

    unsigned m_type;
    short m_number;
    int m_isStreet;
    int m_firstIndex;
    CISLitColumnText m_columns[ColumnAmount];
    int m_lastType;
    char m_text[256];
    short m_side;
    short m_level;
    char m_separator;
    char m_mode;
    CISLitArea m_areas[3];
};

#endif
