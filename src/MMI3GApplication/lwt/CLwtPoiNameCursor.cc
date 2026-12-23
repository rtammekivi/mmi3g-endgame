/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZTV17CLwtPoiNameCursor=0x0992288c _ZN22CLwtPoiCategorieCursorC2Ev=0x08f1bcfc _ZN22CLwtPoiCategorieCursorD2Ev=0x08f1bd14 _ZN17CLwtPoiNameCursorC1EP17CLwtPoiResultList=0x08f25688 */
#include "CLwtPoiNameCursor.h"

CLwtPoiNameCursor::CLwtPoiNameCursor(CLwtPoiResultList *list)
    : m_list(list), m_first(NoEntry), m_last(NoEntry), m_index(NoEntry)
{
}

int CLwtPoiNameCursor::open(const char *text)
{
    m_last = NoEntry;
    m_index = NoEntry;
    m_first = m_list->select(text, 1);
    if (m_first >= 0) {
        m_last = m_list->findLast(text, m_first, 1);
        if (m_last >= 0)
            m_index = m_first;
    }
    return m_last != NoEntry;
}

CLwtPoiCategorie *CLwtPoiNameCursor::getNext()
{
    const char *name = 0;
    if (m_index != NoEntry && m_index <= m_last) {
        name = m_list->getSortedEntries()[m_index]->m_name;
        m_index++;
    }
    return (CLwtPoiCategorie *)name;
}

CLwtPoiCategorie *CLwtPoiNameCursor::getPrevious()
{
    const char *name = 0;
    if (m_index >= 0 && m_index <= m_last) {
        name = m_list->getSortedEntries()[m_index]->m_name;
        m_index--;
    }
    return (CLwtPoiCategorie *)name;
}

void CLwtPoiNameCursor::moveToFirst()
{
    m_index = m_first;
}

void CLwtPoiNameCursor::moveToLast()
{
    m_index = m_last;
}

int CLwtPoiNameCursor::getAmount()
{
    return m_last >= m_first && m_first >= 0 ? m_last - m_first + 1 : 0;
}
