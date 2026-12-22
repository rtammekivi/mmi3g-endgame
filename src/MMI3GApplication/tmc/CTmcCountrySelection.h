#ifndef CTMCCOUNTRYSELECTION_H
#define CTMCCOUNTRYSELECTION_H

#include "CTmcTrackLocationTables.h"

struct STmcTableCode {
    unsigned char m_country;
    unsigned char m_table;
};

class CTmcCountrySelection {
public:
    int contains(int country, int table) __asm__("FUN_0826786e");
    int add(int country, int table) __asm__("FUN_082678b4");
    void select(const STmcPosition *position, int country, int distance) __asm__("FUN_08267930");

    int m_count;
    STmcTableCode m_codes[32];
};

class CTmcAmericanTables {
public:
    CTmcAmericanTables();

    int country(int table) const
    {
        int country = 0;
        if ((unsigned)(table - 1) <= 62)
            country = m_countries[table];
        return country;
    }

    int m_0;
    unsigned char m_countries[64];
};

#endif
