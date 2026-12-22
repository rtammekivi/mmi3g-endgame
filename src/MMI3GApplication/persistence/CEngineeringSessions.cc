/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
#include "CPersistencePresCtrl.h"

struct CSessionCompare {
    int operator()(const int &left, const int &right) const
    {
        if (left > right)
            return -1;
        return right > left;
    }
};

int lowerBound(const int *items, int count, const int &value, const CSessionCompare &compare) __asm__("FUN_088f40d0");

int lowerBound(const int *items, int count, const int &value, const CSessionCompare &compare)
{
    int first = 0;
    while (count > 0) {
        int size = count / 2;
        if (compare(items[first + size], value) > 0) {
            size++;
            first += size;
            size = count - size;
        }
        count = size;
    }
    return first;
}

int CEngineeringSessions::indexOf(const int &session) const
{
    int index = find(session);
    if (index >= m_count || CSessionCompare()(at(index), session) != 0)
        index = -1;
    return index;
}

bool CEngineeringSessions::add(const int &session)
{
    bool added = false;
    int index = find(session);
    if (m_allowDuplicates || index >= m_count || CSessionCompare()(at(index), session) != 0) {
        insert(index, 1, &session);
        added = true;
    }
    return added;
}
