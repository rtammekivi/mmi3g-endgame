/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
#include "CPersistencePresCtrl.h"

struct CSessionCompare {
    int operator()(const int &left, const int &right) const
    {
        if (left > right)
            return 1;
        if (right > left)
            return -1;
        return 0;
    }
};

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
