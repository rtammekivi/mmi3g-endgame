#ifndef CHBHASHARRAYIMPL_HPP
#define CHBHASHARRAYIMPL_HPP

#include "framework/core/base/HBTypes.h"

class CHBHashArrayItem
{
    friend class CHBHashArrayImpl;

public:
    typedef void* tType;
private:
    tType m_key;
    tType m_value;
    CHBHashArrayItem* m_pSuccessorPair;
protected:
    __attribute__((noinline)) CHBHashArrayItem(tType key, tType value, CHBHashArrayItem* pSuccessorPair)
        : m_key(key), m_value(value), m_pSuccessorPair(pSuccessorPair)
    {
    }
    __attribute__((noinline)) CHBHashArrayItem()
        : m_key(0), m_value(0), m_pSuccessorPair(0)
    {
    }
};

class CHBHashArrayImpl
{
private:
    CHBHashArrayItem m_STOP;
    CHBHashArrayItem* m_pTable;
    CHBHashArrayItem* m_pIterator;
    UInt32 m_nTableSize;
    UInt32 m_nTableSize1;
    UInt32 m_nLowTable;
    UInt32 m_nHighTable;
    UInt32 m_nCount;
protected:
    virtual UInt32 hashFunction(CHBHashArrayItem::tType key) const = 0;
    virtual Int32 keyTypeId() const = 0;
    virtual bool equalKey(CHBHashArrayItem::tType xKey, CHBHashArrayItem::tType yKey) const = 0;
    virtual void clearKey(CHBHashArrayItem::tType& key) const = 0;
    virtual void clearValue(CHBHashArrayItem::tType& val) const = 0;
    virtual void copyKey(CHBHashArrayItem::tType& key) const = 0;
    virtual void copyValue(CHBHashArrayItem::tType& val) const = 0;
    CHBHashArrayImpl(UInt32 nTableSize);
    CHBHashArrayImpl(CHBHashArrayImpl const& rhs);
    CHBHashArrayImpl& operator=(CHBHashArrayImpl const& rhs);
    virtual ~CHBHashArrayImpl();
    void clear();
    CHBHashArrayItem* const lookup(CHBHashArrayItem::tType key) const;
    CHBHashArrayItem* const fastInsert(CHBHashArrayItem::tType key, CHBHashArrayItem::tType value);
    bool const remove(CHBHashArrayItem::tType key);
    void removeItem(CHBHashArrayItem* pCurrentItem);
    CHBHashArrayItem::tType const& getKey(CHBHashArrayItem* pCurrentItem) const;
    CHBHashArrayItem::tType& getValue(CHBHashArrayItem* pCurrentItem) const;
    UInt32 const size() const;
    UInt32 const capacity() const;
    CHBHashArrayItem* const firstItem() const;
    CHBHashArrayItem* const nextItem(CHBHashArrayItem* pCurrentItem) const;
private:
    CHBHashArrayItem* const tableEntryFor(CHBHashArrayItem::tType key) const;
    void init(UInt32 nTableSize);
    void rehash(UInt32 nTableSize);
    void destroy();
    CHBHashArrayItem* const insertAtPosition(CHBHashArrayItem* pPosition, CHBHashArrayItem::tType key, CHBHashArrayItem::tType value);
};

#endif
