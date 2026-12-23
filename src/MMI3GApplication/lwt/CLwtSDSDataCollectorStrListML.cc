/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN27CLwtSDSDataCollectorStrListC2EiPKcP22CISLitDatabaseIteratorii=0x08f21818 _ZTV29CLwtSDSDataCollectorStrListML=0x09921c9c _ZN29CLwtSDSDataCollectorStrListMLC1EiPKcP22CISLitDatabaseIteratorii=0x08f2168c __udivsi3_i4=0x0804a33c */
#include "CLwtSDSDataCollectorStrList.h"
#include "lwtTracing.h"

extern const char noSourceItem[] __asm__("s_09921cb8");

CLwtSDSDataCollectorStrListML::CLwtSDSDataCollectorStrListML(int amount, const char *items, CISLitDatabaseIterator *iterator, int size, int isLatin1)
    : CLwtSDSDataCollectorStrList(amount, items, iterator, size, isLatin1), m_partAmount(2), m_part(0), m_separator('-'), m_type(NoType)
{
    m_position = 0;
    *m_text = 0;
}

int CLwtSDSDataCollectorStrListML::getData(int type, char *buffer, int size)
{
    int length = 0;
    if (m_type == NoType || (!m_part && type == m_type)) {
        m_type = type;
        m_position = m_item;
    }
    if (m_position && m_type == type) {
        unsigned maximum = ItemSize - 2;
        unsigned i = 0;
        *m_text = 0;
        while (*m_position && *m_position != m_separator) {
            m_text[i++] = *m_position++;
            if (i > maximum)
                break;
        }
        m_text[i] = 0;
        if (*m_position == m_separator)
            m_position++;
        m_part = (m_part + 1) % m_partAmount;
    }
    if (*m_text) {
        const char *item = m_item;
        m_item = m_text;
        length = CLwtSDSDataCollectorStrList::getData(type, buffer, size);
        m_item = item;
    } else {
        lwtTrace(lwtTraceInfo, noSourceItem, m_part);
    }
    return length;
}
