#ifndef CTMCSERVICETABLE_H
#define CTMCSERVICETABLE_H

#pragma interface
#include "tmcLogic.h"

struct STmcServiceEntry {
    int isUsed() const { return m_key != 0; }
    int revoke() __asm__("FUN_0826e744");

    int m_time;
    unsigned m_key;
    unsigned char m_next;
    unsigned char m_country;
    unsigned char m_table;
    char m_service;
    char m_number;
    char m_encryption;
    char m_zone;
    unsigned char m_data[5];
};

class CTmcServiceTable {
public:
    CTmcServiceTable();

    void open(STmcServiceEntry *entries, int isNew) __asm__("FUN_0826e684");
    void reset() __asm__("FUN_0826e648");
    void clear() __asm__("FUN_0826e3d4");
    int isChain(char *used, int index) __asm__("FUN_0826e432");
    int isConsistent(unsigned index) __asm__("FUN_0826e49c");
    int verify() __asm__("FUN_0826e56c");
    unsigned find(unsigned key) __asm__("FUN_0826e6ec");
    int clearEntry(unsigned index) __asm__("FUN_0826e7a8");
    int remove(unsigned index) __asm__("FUN_0826e858");
    int removeOldest(unsigned index) __asm__("FUN_0826e980");
    unsigned allocate(unsigned key) __asm__("FUN_0826e9f8");

    static unsigned hash(unsigned key)
    {
        key ^= key >> 8;
        key ^= key >> 4;
        return (key & 15) + 1;
    }

    STmcServiceEntry *entry(unsigned index)
    {
        if (isBoth(m_entries != 0, index != 0) && index <= 63)
            return &m_entries[index];
        return 0;
    }

    STmcServiceEntry *m_entries;
};

#endif
