/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rerun-cse-after-loop -fno-cse-follow-jumps -fno-cse-skip-blocks */
#include "xacTrace.h"

typedef struct {
    const char *m_table;
    const char *m_entries;
    int m_count;
    int m_reserved[2];
} SXacTextIndex;

typedef struct {
    int m_text;
    int m_index;
} SXacTextIterator;

extern char g_firstTextMutex[] __asm__("d_09437b08");

int xacTextOfEntry(const SXacTextIndex *index, int entry) __asm__("FUN_082814ec");
const char *xacTextTable(void) __asm__("FUN_08281560");
const char *xacTextEntries(const char *table) __asm__("FUN_0828163c");
int xacCountTexts(const char *table) __asm__("FUN_08281664");
int xacFirstText(const int *text, SXacTextIterator *iterator) __asm__("FUN_08281754");

static inline int hasEntry(const SXacTextIndex *index, const SXacTextIterator *iterator)
{
    return index && iterator->m_index < index->m_count;
}

static inline int advance(const SXacTextIndex *index, SXacTextIterator *iterator)
{
    iterator->m_index++;
    return !hasEntry(index, iterator);
}

int xacFirstText(const int *text, SXacTextIterator *iterator)
{
    SXacTextIndex index;
    int first = 0;
    if (!text || !iterator)
        return -1;
    xacLock(g_firstTextMutex);
    index.m_table = xacTextTable();
    index.m_entries = xacTextEntries(index.m_table);
    if (index.m_entries) {
        index.m_count = xacCountTexts(index.m_table);
        iterator->m_text = *text;
        iterator->m_index = first;
        if (hasEntry(&index, iterator)) {
            do {
                if (xacTextOfEntry(&index, iterator->m_index) == iterator->m_text)
                    break;
                advance(&index, iterator);
            } while (hasEntry(&index, iterator));
        }
    }
    xacUnlock(g_firstTextMutex, 678);
    return 0;
}
