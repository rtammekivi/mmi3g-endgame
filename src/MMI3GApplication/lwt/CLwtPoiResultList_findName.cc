/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
#include "CLwtPoiSearchResult.h"

CLwtPoiResultEntry *CLwtPoiResultList::findName(const char *name, int isSorted) const
{
    CLwtPoiResultEntry *found = 0;
    if (isSorted) {
        for (unsigned short i = 0; i < m_amount; i++) {
            if (!compareLitText(name, m_sorted[i]->m_name))
                found = m_sorted[i];
        }
    } else {
        for (unsigned short i = 0; i < m_amount; i++) {
            if (!compareLitText(name, m_entries[i].m_name))
                found = &m_entries[i];
        }
    }
    return found;
}
