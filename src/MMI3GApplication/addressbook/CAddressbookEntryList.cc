/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN17CAddressbookEntryC1Ev=0x085bf2b0 _ZdaPv=0x0807e79c _Znaj=0x0807e760 */
#include "CAddressbookEntry.h"

void copyEntries(CAddressbookEntry *to, const CAddressbookEntry *from, int count) __asm__("FUN_08880564");

class CAddressbookEntryList {
public:
    void reserve(int capacity) __asm__("FUN_088805d8");

private:
    int m_count;
    int m_capacity;
    CAddressbookEntry *m_items;
};

void CAddressbookEntryList::reserve(int capacity)
{
    if (m_capacity < capacity) {
        CAddressbookEntry *old = m_items;
        CAddressbookEntry *items = new CAddressbookEntry[capacity];
        if (m_count > 0 && m_items != 0)
            copyEntries(items, m_items, m_count);
        m_items = items;
        m_capacity = capacity;
        delete[] old;
    }
}
