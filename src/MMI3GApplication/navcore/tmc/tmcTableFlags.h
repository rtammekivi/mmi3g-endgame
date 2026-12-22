#ifndef TMCTABLEFLAGS_H
#define TMCTABLEFLAGS_H

enum { TMC_MAX_TABLES = 32 };

typedef struct TmcTableFlags {
    short m_country;
    short m_table;
    unsigned m_flags;
} TmcTableFlags;

typedef struct TmcTableList {
    unsigned m_count;
    TmcTableFlags m_tables[TMC_MAX_TABLES];
} TmcTableList;

typedef int (*TmcFlagsFilter)(unsigned flags, unsigned newFlags);
typedef int (*TmcTableFilter)(const TmcTableFlags *table);

unsigned tmcUsedFlags(const TmcTableList *list, unsigned index) __asm__("FUN_0825889c");
void tmcAddTableFlags(TmcTableList *list, int country, int table, unsigned flags) __asm__("FUN_082587f4");
unsigned tmcTableFlags(const TmcTableList *list, int country, int table) __asm__("FUN_08258860");
unsigned tmcUnusedFlags(const TmcTableList *list, unsigned count, unsigned mask) __asm__("FUN_08258900");
int tmcCountUsedFlags(const TmcTableList *list, unsigned count, unsigned mask) __asm__("FUN_08258970");
int tmcCountUnusedFlags(const TmcTableList *list, unsigned count, unsigned mask) __asm__("FUN_082589e4");
int tmcGetTableFlags(const TmcTableList *list, unsigned index, TmcTableFlags *table) __asm__("FUN_08258a68");
unsigned tmcSetTableFlags(TmcTableList *list, int country, int table, unsigned flags, TmcFlagsFilter filter)
    __asm__("FUN_08258a8e");
int tmcFilterTables(TmcTableList *list, TmcTableFilter filter) __asm__("FUN_08258b3a");

#endif
