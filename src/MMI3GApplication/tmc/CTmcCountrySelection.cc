/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN18CTmcAmericanTablesC1Ev=0x08267458 _ZN17CTmcTableIteratorC1Ev=0x082585d4 memset=0x0804b7cc strncmp=0x0804b0cc __movstrSI12_i4=0x0804d180 */
#pragma interface
#include "CTmcCountrySelection.h"
#include "tmcTrace.h"

extern const char textUnitedStates[] __asm__("s_0942fd8c");
extern const char textCanada[] __asm__("s_0942fd90");
extern const char textMexico[] __asm__("s_0942fd94");
extern const char textAddCountry[] __asm__("s_0942ff8c");
extern const char textAddPosition[] __asm__("s_0942ffd0");
extern const char textAddArea[] __asm__("s_09430018");

extern "C" void *memset(void *destination, int value, unsigned size);
extern "C" int strncmp(const char *left, const char *right, unsigned size);
unsigned dbmTableAttributes(int table, int country) __asm__("FUN_08eaae50");
int tmcCountryByName(const char *name) __asm__("FUN_0827cde4");
int tmcTableContains(int country, int table, const STmcPosition *position) __asm__("FUN_08275f74");
int tmcTableTouches(int country, int table, const STmcPosition *minimum, const STmcPosition *maximum) __asm__("FUN_08275f48");

CTmcAmericanTables::CTmcAmericanTables()
{
    memset(m_countries, 0, sizeof(m_countries));
    CTmcTableIterator tables;
    while (tables.next()) {
        const STmcTableRecord *record = &tables.m_record;
        if (strncmp(record->m_name, textUnitedStates, 2) == 0 || strncmp(record->m_name, textCanada, 2) == 0
            || strncmp(record->m_name, textMexico, 2) == 0)
            m_countries[record->m_table] = record->m_country;
    }
}

int CTmcCountrySelection::contains(int country, int table)
{
    if (m_count) {
        for (int i = 0; i < m_count; i++) {
            if (m_codes[i].m_country == country && m_codes[i].m_table == table)
                return 1;
        }
    }
    return 0;
}

int CTmcCountrySelection::add(int country, int table)
{
    int isAdded = 0;
    if (m_count != 32 && !contains(country, table)) {
        unsigned attributes = dbmTableAttributes(table, country);
        if (((attributes >> 1) & 1) && ((attributes >> 2) & 1)) {
            m_codes[m_count].m_country = country;
            m_codes[m_count].m_table = table;
            m_count++;
            isAdded = 1;
        }
    }
    return isAdded;
}

void CTmcCountrySelection::select(const STmcPosition *position, int country, int distance)
{
    CTmcTableIterator tables;
    if (country && !position->m_x && !position->m_y) {
        tables.rewind();
        while (tables.next()) {
            const STmcTableRecord *record = &tables.m_record;
            if (tmcCountryByName(record->m_name) == country && add(record->m_country, record->m_table))
                navTrace(&tmcInfo, textAddCountry, country, record->m_country, record->m_table);
        }
    }
    if (position->m_x || position->m_y) {
        tables.rewind();
        while (tables.next()) {
            const STmcTableRecord *record = &tables.m_record;
            if (record->m_isRegional && record->m_minimumX <= position->m_x && record->m_maximumX >= position->m_x
                && record->m_minimumY <= position->m_y && record->m_maximumY >= position->m_y
                && (!country || tmcCountryByName(record->m_name) == country)
                && tmcTableContains(record->m_country, record->m_table, position) == 1
                && add(record->m_country, record->m_table))
                navTrace(&tmcInfo, textAddPosition, position->m_x, position->m_y, record->m_country, record->m_table);
        }
        if (distance > 0) {
            int offset = distance * 7 / 8;
            STmcPosition minimum = *position;
            STmcPosition maximum = *position;
            tmcMovePosition(&minimum, -offset, -offset);
            tmcMovePosition(&maximum, offset, offset);
            tables.rewind();
            while (tables.next()) {
                const STmcTableRecord *record = &tables.m_record;
                if (record->m_isRegional && tmcTableTouches(record->m_country, record->m_table, &minimum, &maximum) == 1
                    && add(record->m_country, record->m_table))
                    navTrace(&tmcInfo, textAddArea, position->m_x, position->m_y, distance, record->m_country, record->m_table);
            }
        }
    }
}
