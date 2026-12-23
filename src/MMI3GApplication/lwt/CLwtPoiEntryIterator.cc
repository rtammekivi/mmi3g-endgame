/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: strlen=0x0804cc08 */
#include "CLwtPoiSearchResult.h"

extern "C" unsigned strlen(const char *text);

CLwtPoiResultEntry *CLwtPoiEntryIterator::getNext()
{
    CLwtPoiResultEntry *entry = 0;
    if (m_position >= 0 && m_position < m_amount) {
        entry = m_isSorted ? m_sorted[m_position] : m_entries + m_position;
        m_position += m_step;
    }
    return entry;
}

short CLwtPoiEntryIterator::find(const char *name, int isSorted, int isExact)
{
    short position = 0;
    start(0, 1, isSorted);
    if (isExact) {
        CLwtPoiResultEntry *entry;
        while ((entry = getNext()) && compareLitText(entry->m_name, name) != 0)
            position++;
    } else {
        unsigned short size = strlen(name);
        CLwtPoiResultEntry *entry;
        while ((entry = getNext()) && compareLitText(entry->m_name, name, size) != 0)
            position++;
    }
    return position == m_amount ? -1 : position;
}
