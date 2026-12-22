/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: strcpy=0x08048cd0 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN14CISLitLocationC1Eit=0x08c9e3b0 _ZN12CISLitSearchD1Ev=0x08cd1734 _ZN16CISLitSearchSlotC1EP14CISLitDatabase=0x08ccd97c */
#include "CISLitSearchPool.h"

extern "C" char *strcpy(char *target, const char *source);
extern const char s_noName[] __asm__("s_09827a80");
extern const char s_comma[] __asm__("s_09827a84");
extern const char s_noPrefix[] __asm__("s_09827aa0");

void CISLitSearchSlot::open(const char *name)
{
    m_reserved[0] = 0;
    m_isUsed = 1;
    m_isActive = 1;
    m_isKept = 0;
    m_prefix[0] = 0;
    strcpy(m_name, name ? name : s_noPrefix);
    m_first.reset();
    m_last.reset();
}

CISLitSearchPool::CISLitSearchPool(CISLitDatabase *database)
{
    m_database = database;
    for (int i = 0; i < SlotAmount; i++)
        m_slots[i] = 0;
    strcpy(m_separator, s_comma);
}

void CISLitSearchPool::clear()
{
    for (int i = 0; i < SlotAmount; i++)
        delete m_slots[i];
    m_database = 0;
}

CISLitSearchSlot *CISLitSearchPool::openSlot(const char *name)
{
    int i;
    for (i = 0; i < SlotAmount && m_slots[i]; i++) {
        if (m_slots[i] && !m_slots[i]->m_isUsed) {
            m_slots[i]->open(name);
            return m_slots[i];
        }
    }
    if (i < SlotAmount) {
        m_slots[i] = new CISLitSearchSlot(m_database);
        m_slots[i]->open(name);
        return m_slots[i];
    }
    return 0;
}

CISLitSearchSlot *CISLitSearchPool::getActive() const
{
    CISLitSearchSlot *active = 0;
    for (int i = 0; i < SlotAmount && m_slots[i] && m_slots[i]->m_isUsed; i++) {
        if (m_slots[i]->m_isActive) {
            if (active)
                return 0;
            active = m_slots[i];
        }
    }
    return active;
}

int CISLitSearchPool::getResultAmount() const
{
    CISLitSearchSlot *active = getActive();
    if (active)
        return active->m_search.m_lastIndex;
    int amount = 0;
    for (int i = 0; i < SlotAmount && m_slots[i] && m_slots[i]->m_isUsed; i++) {
        if (m_slots[i]->m_isActive)
            amount += m_slots[i]->m_reserved[1];
    }
    return amount;
}

int CISLitSearchPool::isRootOpen() const
{
    for (int i = 0; i < SlotAmount && m_slots[i] && m_slots[i]->m_isUsed; i++) {
        if (m_slots[i]->m_isActive && m_slots[i]->m_search.isRootOpen())
            return 1;
    }
    return 0;
}

CISLitDecodeTree *CISLitSearchPool::getTree() const
{
    CISLitSearchSlot *active = getActive();
    return active ? active->m_search.m_tree : 0;
}

int CISLitSearchPool::findOne(int index, int isExact, const char *text, int *isMore, void *results, void *context)
{
    return find(index, index, isExact, text, isMore, results, 0, context) == 1;
}

CISLitDatabaseIterator *CISLitSearchPool::openIterator()
{
    CISLitSearchSlot *slot = m_slots[0];
    if (!slot)
        slot = openSlot(s_noName);
    return slot ? &slot->m_search.m_textIterator : 0;
}

int CISLitSearchPool::getLowestValue(CISLitDatabaseIterator *iterator)
{
    if (!iterator) {
        iterator = openIterator();
        if (!iterator)
            return 0;
    }
    CISLitLocation location(0, 0);
    if (iterator->position(&location, 0, 0) == 1)
        return iterator->m_lowestValue;
    return 0;
}

int CISLitSearchPool::getHighestValue(CISLitDatabaseIterator *iterator)
{
    if (!iterator) {
        iterator = openIterator();
        if (!iterator)
            return 0;
    }
    CISLitLocation location(0, 0);
    if (iterator->position(&location, 0, 0) == 1)
        return iterator->m_highestValue;
    return 0;
}

