/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "CCollationTables.h"

extern int usedCollationSlots[] __asm__("d_09a5b260");
extern int currentCollationSlot __asm__("d_09a5b270");

void CCollationTablePool::close(int slot)
{
    if (!isUsed(slot))
        return;
    usedCollationSlots[slot] = 0;
    getTables()[slot].clear();
    if (currentCollationSlot == slot) {
        for (slot = 0; slot < SlotAmount; slot++) {
            if (usedCollationSlots[slot]) {
                currentCollationSlot = slot;
                return;
            }
        }
        currentCollationSlot = CurrentSlot;
    }
}

int CCollationTablePool::open(const char *flags, const char *weights, const char *cases, const char *upperCases)
{
    int slot = allocate();
    if (slot == -1)
        return -1;
    if (!getTables()[slot].open(flags, weights, cases, upperCases)) {
        close(slot);
        return -1;
    }
    currentCollationSlot = slot;
    return slot;
}

CCollationTables *CCollationTablePool::getOpenTables(int slot)
{
    if (slot == CurrentSlot)
        slot = currentCollationSlot;
    if (!isUsed(slot))
        return 0;
    if (!getTables()[slot].isOpen())
        return 0;
    return &getTables()[slot];
}

int openCollationTables(const char *flags, const char *weights, const char *cases, const char *upperCases)
    __asm__("FUN_08e8074c");

int openCollationTables(const char *flags, const char *weights, const char *cases, const char *upperCases)
{
    return getCollationTablePool()->open(flags, weights, cases, upperCases);
}

void CCollationTables::clear()
{
    m_isOpen = 0;
    for (int index = 0; index < TableAmount; index++)
        m_tables[index].m_data = 0;
}

int CCollationTables::prepare()
{
    if (!m_tables[1].m_data || !m_tables[2].m_data || !m_tables[3].m_data || !m_tables[4].m_data) {
        clear();
        return 0;
    }
    for (int index = 1; index < TableAmount; index++) {
        const CCollationTableHeader *header = (const CCollationTableHeader *)m_tables[index].m_data;
        m_tables[index].m_number = index;
        m_tables[index].m_type = swapCollationShort(header->m_type);
        m_tables[index].m_lastCharacter = swapCollationLong(header->m_lastCharacter);
        m_tables[index].m_dataOffset = swapCollationLong(header->m_dataOffset);
        m_tables[index].m_entrySize = swapCollationShort(header->m_entrySize);
        m_tables[index].m_levelAmount = swapCollationShort(header->m_levelAmount);
    }
    m_isOpen = 1;
    return 1;
}

int CCollationTables::open(const char *flags, const char *weights, const char *cases, const char *upperCases)
{
    m_tables[1].m_data = flags;
    m_tables[2].m_data = weights;
    m_tables[3].m_data = cases;
    m_tables[4].m_data = upperCases;
    if (!prepare())
        return 0;
    return 1;
}

const char *CCollationTables::find(unsigned table, int character) const
{
    if (table < 1 || table > 4)
        return 0;
    const char *data = m_tables[table].m_data;
    if (!data)
        return 0;
    if (character < 0)
        return 0;
    if (character > m_tables[table].m_lastCharacter)
        return 0;
    const char *level = data + m_tables[table].m_dataOffset;
    if (m_tables[table].m_levelAmount == 3) {
        unsigned offset = swapCollationLong(((const unsigned *)level)[(unsigned char)((unsigned)character >> 16)]);
        if (!offset)
            return 0;
        level = data + offset;
    }
    if (m_tables[table].m_levelAmount > 1) {
        unsigned offset = swapCollationLong(((const unsigned *)level)[(unsigned char)(character >> 8)]);
        if (!offset)
            return 0;
        level = m_tables[table].m_data + offset;
    }
    return level + (unsigned char)character * m_tables[table].m_entrySize;
}

int CCollationTables::getType(unsigned table) const
{
    if (table < 1 || table > 4)
        return -1;
    if (!m_tables[table].m_data)
        return -1;
    return m_tables[table].m_type;
}
