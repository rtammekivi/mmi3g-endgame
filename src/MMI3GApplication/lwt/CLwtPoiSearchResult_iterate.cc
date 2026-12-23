/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
#include "CLwtPoiSearchResult.h"

CLwtPoiResultEntry *CLwtPoiSearchResult::getNext()
{
    CLwtPoiResultEntry *entry = 0;
    if (m_selected >= 0 && m_selected < m_first) {
        if (m_mode)
            entry = m_list->getSortedEntries()[m_selected];
        else
            entry = &m_list->getEntries()[m_selected];
        m_selected++;
    }
    return entry;
}

CLwtPoiResultEntry *CLwtPoiSearchResult::getPrevious()
{
    CLwtPoiResultEntry *entry = 0;
    if (m_selected >= 0 && m_selected < m_first) {
        if (m_mode)
            entry = m_list->getSortedEntries()[m_selected];
        else
            entry = &m_list->getEntries()[m_selected];
        m_selected--;
    }
    return entry;
}

void CLwtPoiSearchResult::moveToFirst()
{
    m_selected = m_result;
}

void CLwtPoiSearchResult::moveToLast()
{
    m_selected = m_first - 1;
}
