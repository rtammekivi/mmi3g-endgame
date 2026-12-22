/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */
/* asmtree-syms: _ZN11CGdbLineRefC1Ev=0x08cadd54 _ZN17CGdbRefTableCacheC1Ev=0x08cad2fc */
#include "CGdbRefTableCache.h"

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
        m_entries[last].m_count = m_entries[previous].m_count;
    }
}
