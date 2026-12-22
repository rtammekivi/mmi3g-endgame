/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "tmcMessageIds.h"

int tmcLowerBound(const int *first, int count, const int &value, const CTmcIdCompare &compare)
{
    int pos = 0;
    while (count > 0) {
        int half = count / 2;
        int next = half;
        if (compare.compare(first[pos + half], value) > 0) {
            next++;
            count -= next;
            pos += next;
            next = count;
        }
        count = next;
    }
    return pos;
}

int CTmcMessageIds::insert(const int &id)
{
    int inserted = 0;
    int pos = find(id);
    if (m_multi || pos >= m_count || CTmcIdCompare().compare((*this)[pos], id) != 0) {
        insert(pos, 1, &id);
        inserted = 1;
    }
    return inserted;
}

int CTmcMessageIds::indexOf(const int &id) const
{
    int pos = find(id);
    if (pos >= m_count || CTmcIdCompare().compare((*this)[pos], id) != 0)
        pos = -1;
    return pos;
}
