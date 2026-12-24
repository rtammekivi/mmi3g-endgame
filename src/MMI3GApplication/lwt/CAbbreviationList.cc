/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
#include "CAbbreviationList.h"

void CAbbreviationList::clear()
{
    m_amount = 0;
    m_3404 = 0;
    m_country[0] = 0;
    for (unsigned i = 0; i < EntryAmount; i++)
        m_entries[i].clear();
}
