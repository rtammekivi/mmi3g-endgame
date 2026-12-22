/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CGdbLineRefC1Ev=0x08cadd54 _ZN17CGdbRefTableCacheC1Ev=0x08cad2fc */
#include "../hb/CGHydraServer.h"
#include "CGdbRefTableCache.h"
#include "gdbCheck.h"

extern const CGTraceInfo startTableInfo __asm__("d_0981d9cc");
extern const CGTraceInfo finishTableInfo __asm__("d_0981d9d8");
extern const char unknownTableCondition[] __asm__("s_0981d8f4");
extern const char restartText[] __asm__("s_0981d904");
extern const char sortedCondition[] __asm__("s_0981d97c");
extern const char unsortedText[] __asm__("s_0981d9a4");

void CGdbRefTableCache::clear()
{
    m_tableCount = 0;
    m_entryCount = 0;
    m_referenceCount = 0;
    for (int i = 0; i < SLOTS; i++)
        m_slots[i] = -1;
}

CGdbRefTableCache::CGdbRefTableCache()
{
    m_isEmpty = 1;
    clear();
}

int CGdbRefTableCache::findTable(int tile, int kind)
{
    for (int i = m_tableCount - 1; i >= 0; i--) {
        if (m_tables[i].m_tile == tile && m_tables[i].m_kind == kind)
            return i;
    }
    return -1;
}

void CGdbRefTableCache::repeatLastEntry()
{
    unsigned count = m_entryCount;
    if (count > 1 && !m_isEmpty) {
        unsigned previous = count - 2;
        unsigned last = count - 1;
        m_entries[last].m_first = m_entries[previous].m_first;
        m_entries[last].m_end = m_entries[previous].m_end;
    }
}

int CGdbRefTableCache::startTable(int tile, int kind, int isReset)
{
    if (isReset) {
        clear();
    } else {
        int oldIndex = findTable(tile, kind);
        GDB_CHECK_LEVEL(4, oldIndex < 0, &startTableInfo, 55, unknownTableCondition, (restartText, tile, kind, oldIndex, m_tableCount));
        if (oldIndex >= 0 || m_tableCount >= TABLES || m_entryCount >= ENTRIES - 1200 || m_referenceCount >= REFERENCES - 1000)
            clear();
    }
    if (m_tableCount >= TABLES)
        return 0;
    int index = m_tableCount;
    m_tableCount = index + 1;
    SGdbRefTable &table = m_tables[index];
    table.m_tile = tile;
    table.m_kind = kind;
    table.m_isComplete = 0;
    table.m_isSorted = 1;
    table.m_firstEntry = m_entryCount;
    table.m_endEntry = m_entryCount;
    table.m_firstReference = m_referenceCount;
    m_isEmpty = 0;
    return 1;
}

void CGdbRefTableCache::finishTable()
{
    if (static_cast<unsigned>(m_tableCount - 1) < TABLES) {
        m_tables[m_tableCount - 1].m_isComplete = m_isEmpty ^ 1;
        m_tables[m_tableCount - 1].m_endEntry = m_entryCount;
        GDB_CHECK_LEVEL(4, m_tables[m_tableCount - 1].m_isSorted, &finishTableInfo, 162, sortedCondition, (unsortedText));
    }
    m_isEmpty = 1;
}

void CGdbRefTableCache::addEntry(unsigned id)
{
    if (!m_isEmpty) {
        if (m_entryCount < ENTRIES) {
            int index = m_entryCount;
            m_entries[index].m_id = id;
            m_entries[index].m_first = m_referenceCount;
            m_entries[index].m_end = m_referenceCount;
            if (index > 0 && m_entries[index - 1].m_id > id && m_tableCount > 0 && m_tableCount < TABLES
                && m_entryCount > m_tables[m_tableCount - 1].m_firstEntry)
                m_tables[m_tableCount - 1].m_isSorted = 0;
            m_entryCount++;
        } else {
            m_isEmpty = 1;
        }
    }
}
