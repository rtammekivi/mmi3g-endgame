/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN14CTmcRouteTableC1Ev=0x082667e8 _ZN11CTmcSegmentC1Ev=0x0826ef80 _ZN11CTmcSegmentD1Ev=0x08261ef4 memset=0x0804b7cc memcpy=0x08049910 */
#pragma interface
#include "tmcRoute.h"

extern "C" void *memset(void *target, int value, unsigned size);

int CTmcRouteList::next(int segment)
{
    if (segment < 0)
        return -1;
    if (m_table->isEmpty())
        return -1;
    if (segment == m_table->m_end)
        return -1;
    segment = CTmcRouteTable::following(segment);
    if (segment == m_table->m_end)
        return -1;
    return segment;
}

int CTmcRouteTable::previous(int index)
{
    if (isEmpty())
        return -1;
    if (index == m_first)
        return -1;
    index--;
    if (index < 0)
        index += 1024;
    return index;
}

CTmcRouteTable::CTmcRouteTable()
    : m_end(0), m_first(0), m_done(-1), m_dropped(0)
{
    m_tableCount = 0;
    memset(m_tables, 0, sizeof m_tables);
}

int CTmcRouteTable::firstPending()
{
    if (isEmpty())
        return -1;
    if (m_done < 0)
        return m_first;
    if (m_done == m_end)
        return -1;
    int index = following(m_done);
    if (index == m_end)
        return -1;
    return index;
}

void CTmcRouteTable::moveDone(int index)
{
    if (m_done < 0)
        return;
    if (index < 0 || isEmpty()) {
        m_done = -1;
        return;
    }
    for (int i = m_first; i != m_done && i != m_end; i = following(i)) {
        if (i == index) {
            m_done = i;
            return;
        }
    }
}

unsigned long long CTmcRouteTable::messages(int first, int last)
{
    unsigned long long result = 0;
    for (int i = first; i != m_end; i = following(i)) {
        result |= m_segments[i].m_messages;
        if (i == last)
            break;
    }
    return result;
}

unsigned long long CTmcRouteTable::messages()
{
    if (isEmpty())
        return 0;
    return messages(m_first, previous(m_end));
}

unsigned long long CTmcRouteTable::keep(unsigned long long messages)
{
    unsigned long long result = 0;
    for (int i = m_first; i != m_end; i = following(i)) {
        CTmcSegment *segment = &m_segments[i];
        segment->m_messages &= messages;
        result |= segment->m_messages;
    }
    return result;
}

void CTmcRouteTable::mark(int first, int last, int value)
{
    for (int i = first; i != m_end; i = following(i)) {
        m_segments[i].m_32 = value;
        if (i == last)
            break;
    }
}

int CTmcRouteTable::dropPassed(int position)
{
    int count = 0;
    int i;
    for (i = m_first; i != m_end; i = following(i)) {
        if (position > m_segments[i].m_end) {
            if (i == m_done)
                m_done = -1;
            count++;
        } else {
            break;
        }
    }
    if (count) {
        m_first = i;
        m_dropped += count;
        return 1;
    }
    return 0;
}

int CTmcRouteTable::hasTable(unsigned country, unsigned table)
{
    for (int i = m_tableCount - 1; i >= 0; i--) {
        if (country == m_tables[i].m_country && table == m_tables[i].m_table)
            return 1;
    }
    return 0;
}

int CTmcRouteTable::addTable(const CTmcSegment *segment)
{
    if (!hasTable(segment->m_road.m_country, segment->m_road.m_table)) {
        if (m_tableCount > 31)
            return 0;
        m_tables[m_tableCount].m_country = segment->m_road.m_country;
        m_tables[m_tableCount].m_table = segment->m_road.m_table;
        m_tableCount++;
    }
    return 1;
}

int CTmcRouteTable::add(const CTmcSegment *segment)
{
    int index = m_end;
    int next = following(index);
    if (next == m_first)
        return -1;
    if (!addTable(segment))
        return -2;
    m_segments[index] = *segment;
    m_end = next;
    return index;
}
