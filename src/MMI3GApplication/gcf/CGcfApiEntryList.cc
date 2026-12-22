/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/gcf -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 _ZN7CHBListI12CGcfApiEntryE6removeEii=0x08f70d9c */
#include "CHBList.h"

struct CGcfApiEntry {
    int m_0[5];
};

template <> void CHBList<CGcfApiEntry>::remove(int first, int last)
{
    if (!hbListCheckRemove(this, first, last, 779))
        return;
    int to = first;
    int from = last + 1;
    while (from < m_count)
        m_data[to++] = m_data[from++];
    m_count += first - last - 1;
}
