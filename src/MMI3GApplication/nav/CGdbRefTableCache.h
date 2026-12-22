#ifndef CGDBREFTABLECACHE_H
#define CGDBREFTABLECACHE_H

#pragma interface

#include "CGdbLineRefUpdates.h"

struct SGdbRefTable {
    unsigned short m_tile;
    char m_kind;
    int m_isComplete;
    int m_isSorted;
    unsigned short m_firstEntry;
    unsigned short m_endEntry;
    unsigned short m_firstReference;
};

struct SGdbRefTableEntry {
    unsigned short m_id;
    unsigned short m_first;
    unsigned short m_end;
};

class CGdbRefTableCache {
public:
    CGdbRefTableCache();
    void clear() __asm__("FUN_08cad2cc");
    int findTable(int tile, int kind) __asm__("FUN_08cad348");
    int startTable(int tile, int kind, int isReset) __asm__("FUN_08cad388");
    void finishTable() __asm__("FUN_08cad614");
    void addEntry(unsigned id) __asm__("FUN_08cad4ac");
    void addReference(const CGdbLineRef &reference) __asm__("FUN_08cad594");
    int findReferences(unsigned id, int kind, CGdbLineRef *references, int size) __asm__("FUN_08cad6c4");
    void repeatLastEntry() __asm__("FUN_08cad548");

private:
    enum {
        TABLES = 6,
        ENTRIES = 6000,
        REFERENCES = 5000,
        SLOTS = 8
    };

    int findEntry(const SGdbRefTable &table, unsigned id) const;

    SGdbRefTable m_tables[TABLES];
    int m_tableCount;
    SGdbRefTableEntry m_entries[ENTRIES];
    unsigned short m_entryCount;
    CGdbLineRef m_references[REFERENCES];
    unsigned short m_referenceCount;
    int m_isEmpty;
    short m_slots[SLOTS];
};

#endif
