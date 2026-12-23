/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN12CLwtIndexSetC1Ejj=0x08f27a0c _ZTV12CLwtIndexSet=0x09922bc4 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c */
#include "CLwtIndexSet.h"

CLwtIndexSet::CLwtIndexSet(unsigned capacity, unsigned bucketAmount)
    : m_capacity(capacity), m_bucketAmount(bucketAmount), m_entries(new CLwtIndexSetEntry[capacity]), m_buckets(new int[bucketAmount])
{
}

void CLwtIndexSet::clear()
{
    m_amount = 0;
    for (unsigned i = 0; i < m_bucketAmount; i++)
        m_buckets[i] = NoEntry;
}

unsigned CLwtIndexSet::getBucket(const int &value) const
{
    return getHash(value) % m_bucketAmount;
}

int CLwtIndexSet::find(const int &value) const
{
    int index = m_buckets[getBucket(value)];
    while (index != NoEntry) {
        if (m_entries[index].m_value == value)
            break;
        index = m_entries[index].m_next;
    }
    return index;
}

int CLwtIndexSet::add(const int &value)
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
