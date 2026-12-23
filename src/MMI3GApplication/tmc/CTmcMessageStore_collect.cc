/* cflags: -gcc=3.4 -Os -fno-loop-optimize -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CTmcMessageStore.h"

enum { eMaximumUseCount = 9999 };

int CTmcMessageStore::collect(int isAll)
{
    int isCollected = 0;
    unsigned offset;
    while ((offset = m_layout->m_deleted.m_first) != 0) {
        CTmcRecord *record = recordAt(offset);
        if (record->m_useCount - 1 <= eMaximumUseCount)
            break;
        m_layout->m_deleted.m_first = record->m_next;
        if (!record->m_next)
            m_layout->m_deleted.m_last = 0;
        releaseExtensions(record);
        append(&m_layout->m_free, offset);
        if (!isAll)
            return 1;
        isCollected = 1;
    }
    unsigned first = m_layout->m_deleted.m_first;
    if (!first)
        return isCollected;
    unsigned previous = first;
    CTmcRecord *last = recordAt(first);
    offset = last->m_next;
    CTmcRecord *record = recordAt(offset);
    while (offset) {
        unsigned next = record->m_next;
        if (record->m_useCount - 1 > eMaximumUseCount) {
            last->m_next = next;
            releaseExtensions(record);
            isCollected = 1;
            append(&m_layout->m_free, offset);
            if (!next) {
                m_layout->m_deleted.m_last = previous;
                return 1;
            }
            if (!isAll)
                return 1;
            offset = next;
            record = recordAt(offset);
        } else {
            last = record;
            previous = offset;
            offset = next;
            record = recordAt(offset);
        }
    }
    return isCollected;
}
