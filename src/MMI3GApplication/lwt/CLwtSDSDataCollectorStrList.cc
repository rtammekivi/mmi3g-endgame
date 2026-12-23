/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN24CLwtSDSDataCollectorBaseC2Ev=0x08f20780 _ZTV27CLwtSDSDataCollectorStrList=0x09921d08 _ZN27CLwtSDSDataCollectorStrListC2EiPKcP22CISLitDatabaseIteratorii=0x08f21818 _ZN27CLwtSDSDataCollectorStrListC1EiPKcP22CISLitDatabaseIteratorii=0x08f2187c memset=0x0804b7cc strlen=0x0804cc08 */
#include "CLwtSDSDataCollectorStrList.h"
extern "C" unsigned strlen(const char *text);


CLwtSDSDataCollectorStrList::CLwtSDSDataCollectorStrList(int amount, const char *items, CISLitDatabaseIterator *iterator, int size, int isLatin1)
    : m_items(items), m_item(0), m_iterator(iterator), m_size(size), m_languageAmount(0), m_languages()
{
    m_isLatin1 = isLatin1;
    m_amount = amount < 0 ? 0 : amount;
    m_index = 0;
}

int CLwtSDSDataCollectorStrList::moveToNext()
{
    int hasNext = 0;
    if (m_index < m_amount && m_item && m_items) {
        m_index++;
        m_item += strlen(m_item) + 1;
        if (m_item < m_items + m_size && *m_item)
            hasNext = 1;
    }
    return hasNext;
}

