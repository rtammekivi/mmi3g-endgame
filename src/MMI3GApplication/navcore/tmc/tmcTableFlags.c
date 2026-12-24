/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "tmcTableFlags.h"

int countBits(const void *data, unsigned size, unsigned limit) __asm__("FUN_08edb590");

void tmcAddTableFlags(TmcTableList *list, int country, int table, unsigned flags)
{
    unsigned i;
    for (i = 0; i < list->m_count; i++) {
        if (list->m_tables[i].m_country == country && list->m_tables[i].m_table == table) {
            list->m_tables[i].m_flags |= flags;
            return;
        }
    }
    if (list->m_count < TMC_MAX_TABLES) {
        list->m_tables[list->m_count].m_country = country;
        list->m_tables[list->m_count].m_table = table;
        list->m_tables[list->m_count].m_flags = flags;
        list->m_count++;
    }
}

unsigned tmcTableFlags(const TmcTableList *list, int country, int table)
{
    unsigned i;
    for (i = 0; i < list->m_count; i++) {
        if (list->m_tables[i].m_country == country && list->m_tables[i].m_table == table)
            return list->m_tables[i].m_flags;
    }
    return 0;
}

unsigned tmcUnusedFlags(const TmcTableList *list, unsigned count, unsigned mask)
{
    unsigned result = 0;
    unsigned i;
    for (i = 0; i < list->m_count && i < count; i++)
        result |= (tmcUsedFlags(list, i) & list->m_tables[i].m_flags) ^ list->m_tables[i].m_flags;
    return result & mask;
}

int tmcCountUsedFlags(const TmcTableList *list, unsigned count, unsigned mask)
{
    int result = 0;
    unsigned i;
    for (i = 0; i < list->m_count && i < count; i++) {
        const unsigned flags = tmcUsedFlags(list, i) & mask;
        result += countBits(&flags, sizeof(flags), -1);
    }
    return result;
}

int tmcCountUnusedFlags(const TmcTableList *list, unsigned count, unsigned mask)
{
    int result = 0;
    unsigned i;
    for (i = 0; i < list->m_count && i < count; i++) {
        const unsigned flags = ((tmcUsedFlags(list, i) & list->m_tables[i].m_flags) ^ list->m_tables[i].m_flags) & mask;
        result += countBits(&flags, sizeof(flags), -1);
    }
    return result;
}

int tmcGetTableFlags(const TmcTableList *list, unsigned index, TmcTableFlags *table)
{
    if (index < list->m_count) {
        *table = list->m_tables[index];
        return 1;
    }
    return 0;
}

unsigned tmcSetTableFlags(TmcTableList *list, int country, int table, unsigned flags,
                          TmcFlagsFilter filter)
{
    unsigned i;
    for (i = 0; i < list->m_count; i++) {
        if (list->m_tables[i].m_country == country && list->m_tables[i].m_table == table) {
            const unsigned oldFlags = list->m_tables[i].m_flags;
            if (filter && !filter(oldFlags, flags))
                return 0;
            list->m_tables[i].m_flags = flags;
            return oldFlags;
        }
    }
    if (filter && !filter(0, flags))
        return 0;
    if (list->m_count < TMC_MAX_TABLES) {
        list->m_tables[list->m_count].m_country = country;
        list->m_tables[list->m_count].m_table = table;
        list->m_tables[list->m_count].m_flags = flags;
        list->m_count++;
    }
    return 0;
}

int tmcFilterTables(TmcTableList *list, TmcTableFilter filter)
{
    int result;
    unsigned i;
    if (!filter)
        return 0;
    result = 0;
    i = 0;
    while (i < list->m_count) {
        if (!filter(&list->m_tables[list->m_count - 1])) {
            list->m_count--;
            result = 1;
        } else if (!filter(&list->m_tables[i])) {
            list->m_count--;
            list->m_tables[i] = list->m_tables[list->m_count];
            i++;
            result = 1;
        } else {
            i++;
        }
    }
    return result;
}

typedef struct TmcRangeKey {
    char m_reserved0;
    unsigned char m_country;
    unsigned char m_table;
    char m_reserved3[3];
    char m_byTable;
    char m_reserved7;
    union {
        unsigned m_range;
        struct {
            unsigned short m_first;
            unsigned short m_last;
        };
    };
} TmcRangeKey;

typedef struct TmcRangeSource {
    int m_value;
    int m_reserved4;
    TmcTableList m_tables;
} TmcRangeSource;

int tmcKeyCovers(const TmcRangeSource *source, const TmcRangeKey *key) __asm__("FUN_082564fc");

int tmcKeyCovers(const TmcRangeSource *source, const TmcRangeKey *const key)
{
    if (key->m_byTable == 1)
        return (int)tmcTableFlags(&source->m_tables, key->m_country, key->m_table) > 0;
    if (key->m_range == 0xffff0000)
        return 1;
    if (key->m_last >= source->m_value && source->m_value >= key->m_first)
        return 1;
    return 0;
}
