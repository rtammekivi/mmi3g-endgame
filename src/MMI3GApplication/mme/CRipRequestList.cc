/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 */
#include "CGMmeRipImpl.h"

int hbListAssert(int condition, int line) __asm__("FUN_08c7b6ec");
int hbListCheckRemove(const void *list, int first, int last, int line) __asm__("FUN_08084924");

CGMmeRipRequest *CRipRequestList::removeFirst()
{
    CGMmeRipRequest *request = 0;
    if (m_count > 0) {
        request = m_first;
        m_first = request->m_next;
        if (!m_first)
            m_last = 0;
        m_count--;
        request->m_next = 0;
    }
    return request;
}

void CRipRequestList::append(CGMmeRipRequest *request)
{
    if (!request && !hbListAssert(1, 190))
        return;
    if (!m_count) {
        m_first = request;
        m_last = request;
    } else {
        m_last->m_next = request;
        m_last = request;
    }
    m_count++;
    if (m_last->m_next)
        hbListAssert(1, 207);
    m_last->m_next = (CGMmeRipRequest *)-1;
}

void CRipSyncJobList::remove(int first, int last)
{
    if (!hbListCheckRemove(this, first, last, 779))
        return;
    int j = first;
    for (int i = last + 1; i < m_count;)
        m_data[j++] = m_data[i++];
    m_count += first - last - 1;
}
