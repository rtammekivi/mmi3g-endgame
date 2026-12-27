/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rerun-cse-after-loop -fno-cse-follow-jumps -fno-cse-skip-blocks */
#include "xacTrace.h"

typedef struct {
    const char *m_table;
    const char *m_entries;
    int m_count;
} SXacCountryIndex;

typedef struct {
    int m_country;
    int m_index;
} SXacCountryIterator;

extern char g_firstCountryMutex[] __asm__("d_0945af50");

int xacCountryOfEntry(const SXacCountryIndex *index, int entry) __asm__("FUN_08285cd8");
const char *xacCountryTable(void) __asm__("FUN_08285d4c");
const char *xacCountryEntries(const char *table) __asm__("FUN_08285e28");
int xacCountCountryTexts(const char *table) __asm__("FUN_08285e50");
int xacFirstCountryText(const int *country, SXacCountryIterator *iterator) __asm__("FUN_08285f40");

static inline int hasEntry(const SXacCountryIndex *index, const SXacCountryIterator *iterator)
{
    return index && iterator->m_index < index->m_count;
}

static inline int advance(const SXacCountryIndex *index, SXacCountryIterator *iterator)
{
    iterator->m_index++;
    return !hasEntry(index, iterator);
}

int xacFirstCountryText(const int *country, SXacCountryIterator *iterator)
{
    SXacCountryIndex index;
    if (!country || !iterator)
        return -1;
    int first = 0;
    xacLock(g_firstCountryMutex);
    index.m_table = xacCountryTable();
    index.m_entries = xacCountryEntries(index.m_table);
    if (index.m_entries) {
        index.m_count = xacCountCountryTexts(index.m_table);
        iterator->m_country = *country;
        iterator->m_index = first;
        if (hasEntry(&index, iterator)) {
            do {
                if (xacCountryOfEntry(&index, iterator->m_index) == iterator->m_country)
                    break;
                advance(&index, iterator);
            } while (hasEntry(&index, iterator));
        }
    }
    xacUnlock(g_firstCountryMutex, 396);
    return 0;
}
