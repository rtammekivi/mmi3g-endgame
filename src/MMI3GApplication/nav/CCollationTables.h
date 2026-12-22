#ifndef CCOLLATIONTABLES_H
#define CCOLLATIONTABLES_H

#pragma interface

inline unsigned swapCollationLong(unsigned value)
{
    __asm__("swap.b %0, %0;"
            "swap.w %0, %0;"
            "swap.b %0, %0;" : "=r"(value) : "0"(value));
    return value;
}

inline short swapCollationShort(short value)
{
    __asm__("swap.b %0, %0;" : "=r"(value) : "0"(value));
    return value;
}

struct CCollationTableHeader {
    char m_reserved[20];
    short m_type;
    char m_22[6];
    unsigned m_lastCharacter;
    int m_32;
    unsigned m_dataOffset;
    short m_entrySize;
    short m_levelAmount;
};

struct CCollationTable {
    const char *m_data;
    int m_number;
    short m_type;
    int m_lastCharacter;
    int m_dataOffset;
    short m_entrySize;
    short m_levelAmount;
};

class CCollationTables {
public:
    enum { TableAmount = 5 };
    enum { TableFlags = 1, TableWeights = 2, TableCases = 3, TableOtherCases = 4 };

    CCollationTables();
    ~CCollationTables();
    void clear() __asm__("FUN_08e80790");
    int prepare() __asm__("FUN_08e807dc");
    int open(const char *flags, const char *weights, const char *cases, const char *upperCases) __asm__("FUN_08e80864");
    int isOpen() const __asm__("FUN_08e80890");
    const char *find(unsigned table, int character) const __asm__("FUN_08e808a0");
    int getType(unsigned table) const __asm__("FUN_08e8093c");

    int m_isOpen;
    CCollationTable m_tables[TableAmount];
};

class CCollationTablePool {
public:
    enum { SlotAmount = 4, CurrentSlot = -1 };

    int isUsed(unsigned slot) __asm__("FUN_08e804c4");
    int allocate() __asm__("FUN_08e804e8");
    CCollationTables *getTables() __asm__("FUN_08e8054c");
    void close(int slot) __asm__("FUN_08e805a8");
    int open(const char *flags, const char *weights, const char *cases, const char *upperCases) __asm__("FUN_08e80624");
    CCollationTables *getOpenTables(int slot) __asm__("FUN_08e806a8");
};

CCollationTablePool *getCollationTablePool() __asm__("FUN_08e80710");

#endif
