/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fcheck-new -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN14CLwtPoiPendingC1Ev=0x08f2c444 _ZN17CLwtPoiPendingSetC1Ejj=0x08f2c824 _ZZNK17CLwtPoiPendingSet8getValueEiE5empty=0x09d669b8 _ZGVZNK17CLwtPoiPendingSet8getValueEiE5empty=0x09d669b0 _ZTV17CLwtPoiPendingSet=0x0992331c _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c */
#include "CLwtPoiPendingSet.h"

CLwtPoiPendingSet::CLwtPoiPendingSet(unsigned capacity, unsigned bucketAmount)
    : m_capacity(capacity), m_bucketAmount(bucketAmount), m_entries(new CLwtPoiPendingEntry[capacity]), m_buckets(new int[bucketAmount])
{
}

void CLwtPoiPendingSet::clear()
{
    m_amount = 0;
    for (unsigned i = 0; i < m_bucketAmount; i++)
        m_buckets[i] = NoEntry;
}

const CLwtPoiPending &CLwtPoiPendingSet::getValue(int index) const
{
    static CLwtPoiPending empty;
    if (index >= 0 && index < (int)m_amount)
        return m_entries[index].m_value;
    return empty;
}

unsigned CLwtPoiPendingSet::getBucket(const CLwtPoiPending &value) const
{
    return value.getHash() % m_bucketAmount;
}

int CLwtPoiPendingSet::find(const CLwtPoiPending &value) const
{
    int index = m_buckets[getBucket(value)];
    while (index != NoEntry) {
        if (m_entries[index].m_value == value)
            break;
        index = m_entries[index].m_next;
    }
    return index;
}

int CLwtPoiPendingSet::add(const CLwtPoiPending &value)
{
    int isKnown = 1;
    if (find(value) == NoEntry) {
        if (m_amount < m_capacity) {
            unsigned bucket = getBucket(value);
            m_entries[m_amount].m_value = value;
            m_entries[m_amount].m_next = m_buckets[bucket];
            m_buckets[bucket] = m_amount;
            m_amount++;
        } else {
            isKnown = 0;
        }
    }
    return isKnown;
}
