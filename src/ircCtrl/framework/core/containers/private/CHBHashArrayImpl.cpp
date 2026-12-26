#include "framework/core/containers/private/CHBHashArrayImpl.hpp"

CHBHashArrayImpl::CHBHashArrayImpl(UInt32 const nTableSize)
    : m_STOP(),
      m_pTable(0),
      m_pIterator(0),
      m_nTableSize(0),
      m_nTableSize1(0),
      m_nLowTable(0),
      m_nHighTable(0),
      m_nCount(0)
{
    init(nTableSize);
}

CHBHashArrayImpl::~CHBHashArrayImpl()
{
    destroy();
}

void CHBHashArrayImpl::clear()
{
    destroy();
    init(2);
}

void CHBHashArrayImpl::init(UInt32 const nTableSize)
{
    CHBHashArrayItem* p;
    CHBHashArrayItem* stop;
    m_nTableSize = nTableSize;
    m_nTableSize1 = nTableSize - 1;
    m_nLowTable = nTableSize > 1024 ? nTableSize >> 1 : 0;
    m_nHighTable = nTableSize * 2;
    m_pTable = new CHBHashArrayItem[m_nTableSize];
    stop = m_pTable + m_nTableSize;
    for (p = m_pTable; p < stop; ++p)
    {
        p->m_pSuccessorPair = 0;
    }
    m_nCount = 0;
}

void CHBHashArrayImpl::rehash(UInt32 const nTableSize)
{
    if (m_pTable != 0)
    {
        CHBHashArrayItem* pOldTable = m_pTable;
        UInt32 nOldTableSize = m_nTableSize;
        UInt32 nOldCount = m_nCount;
        init(nTableSize);
        m_nCount = nOldCount;
        CHBHashArrayItem* stop = pOldTable + nOldTableSize;
        for (CHBHashArrayItem* it = pOldTable; it < stop; ++it)
        {
            CHBHashArrayItem* old_r = it->m_pSuccessorPair;
            if (old_r != 0)
            {
                CHBHashArrayItem* old_p = it;
                do
                {
                    CHBHashArrayItem* p = tableEntryFor(old_p->m_key);
                    if (p->m_pSuccessorPair == 0)
                    {
                        p->m_key = old_p->m_key;
                        p->m_value = old_p->m_value;
                        p->m_pSuccessorPair = &m_STOP;
                    }
                    else
                    {
                        p->m_pSuccessorPair = new CHBHashArrayItem(old_p->m_key, old_p->m_value, p->m_pSuccessorPair);
                    }
                    if (old_p != it)
                    {
                        delete[] old_p;
                    }
                    old_p = old_r;
                    old_r = old_r->m_pSuccessorPair;
                } while (old_p != &m_STOP);
            }
        }
        delete[] pOldTable;
        pOldTable = 0;
    }
}

void CHBHashArrayImpl::destroy()
{
    if (m_pTable != 0)
    {
        for (UInt32 i = 0; i < m_nTableSize; ++i)
        {
            CHBHashArrayItem* p = m_pTable + i;
            if (p->m_pSuccessorPair != 0)
            {
                do
                {
                    clearKey(p->m_key);
                    clearValue(p->m_value);
                    CHBHashArrayItem* q = p;
                    p = p->m_pSuccessorPair;
                    if (q != m_pTable + i)
                    {
                        delete q;
                    }
                } while (p != &m_STOP);
            }
        }
        delete[] m_pTable;
        m_pTable = 0;
    }
}

CHBHashArrayItem* const CHBHashArrayImpl::tableEntryFor(CHBHashArrayItem::tType key) const
{
    return m_pTable + (hashFunction(key) & m_nTableSize1);
}

CHBHashArrayItem* const CHBHashArrayImpl::lookup(CHBHashArrayItem::tType key) const
{
    CHBHashArrayItem* q = tableEntryFor(key);
    if (q->m_pSuccessorPair == 0)
    {
        return 0;
    }
    const_cast<CHBHashArrayImpl*>(this)->m_STOP.m_key = key;
    if (keyTypeId() == 3)
    {
        while (q->m_key != key)
        {
            q = q->m_pSuccessorPair;
            if (q == &m_STOP)
            {
                return 0;
            }
        }
    }
    else
    {
        while (!equalKey(q->m_key, key))
        {
            q = q->m_pSuccessorPair;
            if (q == &m_STOP)
            {
                return 0;
            }
        }
    }
    return q == &m_STOP ? 0 : q;
}

CHBHashArrayItem* const CHBHashArrayImpl::insertAtPosition(CHBHashArrayItem* q, CHBHashArrayItem::tType key, CHBHashArrayItem::tType val)
{
    if (q != 0)
    {
        if (q->m_pSuccessorPair == 0)
        {
            q->m_key = key;
            q->m_value = val;
            q->m_pSuccessorPair = &m_STOP;
        }
        else
        {
            q->m_pSuccessorPair = new CHBHashArrayItem(key, val, q->m_pSuccessorPair);
            q = q->m_pSuccessorPair;
        }
    }
    return q;
}

CHBHashArrayItem* const CHBHashArrayImpl::fastInsert(CHBHashArrayItem::tType key, CHBHashArrayItem::tType val)
{
    CHBHashArrayItem* p = tableEntryFor(key);
    if (++m_nCount == m_nHighTable)
    {
        rehash(m_nHighTable);
        p = tableEntryFor(key);
    }
    copyKey(key);
    copyValue(val);
    return insertAtPosition(p, key, val);
}

CHBHashArrayItem* const CHBHashArrayImpl::firstItem() const
{
    if (m_pTable == 0)
    {
        return 0;
    }
    CHBHashArrayItem** pIt = const_cast<CHBHashArrayItem**>(&m_pIterator);
    *pIt = m_pTable;
    CHBHashArrayItem* q = *pIt;
    return q->m_pSuccessorPair != 0 ? q : nextItem(q);
}

CHBHashArrayItem* const CHBHashArrayImpl::nextItem(CHBHashArrayItem* const q) const
{
    if (q == 0 || m_pTable == 0)
    {
        return 0;
    }
    if (q->m_pSuccessorPair != 0 && q->m_pSuccessorPair != &m_STOP)
    {
        return q->m_pSuccessorPair;
    }
    CHBHashArrayItem* stop = m_pTable + m_nTableSize;
    while (m_pIterator < stop)
    {
        CHBHashArrayItem** pIt = const_cast<CHBHashArrayItem**>(&m_pIterator);
        ++*pIt;
        if (*pIt == stop)
        {
            return 0;
        }
        if ((*pIt)->m_pSuccessorPair != 0)
        {
            return *pIt;
        }
    }
    return 0;
}

CHBHashArrayItem::tType const& CHBHashArrayImpl::getKey(CHBHashArrayItem* const p) const
{
    return p->m_key;
}

CHBHashArrayItem::tType& CHBHashArrayImpl::getValue(CHBHashArrayItem* const p) const
{
    return p->m_value;
}

UInt32 const CHBHashArrayImpl::size() const
{
    return m_nCount;
}

UInt32 const CHBHashArrayImpl::capacity() const
{
    return m_nTableSize;
}
