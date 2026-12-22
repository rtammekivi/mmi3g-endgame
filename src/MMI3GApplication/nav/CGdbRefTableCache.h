#ifndef CGDBREFTABLECACHE_H
#define CGDBREFTABLECACHE_H

#pragma interface

#include "CGdbLineRef.h"

struct SGdbRefTable {
    unsigned short m_tile;
    char m_kind;
    char m_3[17];
};

struct SGdbRefTableEntry {
    short m_id;
    short m_first;
    short m_count;
};

class CGdbRefTableCache {
public:
    CGdbRefTableCache();
    void clear() __asm__("FUN_08cad2cc");
    int findTable(int tile, int kind) __asm__("FUN_08cad348");
    void repeatLastEntry() __asm__("FUN_08cad548");

private:
    enum {
        TABLES = 6,
        ENTRIES = 6000,
        REFERENCES = 5000,
        SLOTS = 8
    };

    SGdbRefTable m_tables[TABLES];
    int m_tableCount;
    SGdbRefTableEntry m_entries[ENTRIES];
    unsigned short m_entryCount;
    CGdbLineRef m_references[REFERENCES];
    short m_referenceCount;
    int m_isEmpty;
    short m_slots[SLOTS];
};

#endif
