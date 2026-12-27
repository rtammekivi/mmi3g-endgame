#ifndef THBHASHARRAY_HPP
#define THBHASHARRAY_HPP

#include "framework/core/containers/private/CHBHashArrayImpl.hpp"
#include "framework/core/containers/private/HBGenericPtr.hpp"

template <class K, class V>
class THBHashArray : private CHBHashArrayImpl
{
private:
    V m_xValueType;
public:
    THBHashArray(V const& valUndefined);
    THBHashArray(V const& valUndefined, UInt32 nTableSize);
    THBHashArray<K, V>& operator=(THBHashArray<K, V> const& rhs);
    THBHashArray(THBHashArray<K, V> const& rhs);
    virtual ~THBHashArray();
    V const& operator[](K const& key) const;
    V& operator[](K const& key);
    bool const insert(K const& key, V const& val);
    bool const isDefined(K const& key) const;
    bool const remove(K const& key);
    void clear();
    UInt32 const size() const;
    CHBHashArrayItem* const getItem(K const& key) const;
    CHBHashArrayItem* const firstItem() const;
    CHBHashArrayItem* const nextItem(CHBHashArrayItem* pCurrentItem) const;
    K const& getKey(CHBHashArrayItem* pCurrentItem) const;
    V& getValue(CHBHashArrayItem* pCurrentItem) const;
    UInt32 const capacity() const;
protected:
    virtual UInt32 hashFunction(CHBHashArrayItem::tType key) const;
    virtual bool equalKey(CHBHashArrayItem::tType xKey, CHBHashArrayItem::tType yKey) const;
    virtual void clearKey(CHBHashArrayItem::tType& key) const;
    virtual void clearValue(CHBHashArrayItem::tType& val) const;
    virtual void copyKey(CHBHashArrayItem::tType& key) const;
    virtual void copyValue(CHBHashArrayItem::tType& val) const;
    virtual Int32 keyTypeId() const;
private:
    THBHashArray();
    bool const operator==(THBHashArray<K, V> const& rhs) const;
    bool const operator!=(THBHashArray<K, V> const& rhs) const;
};

template <class K, class V>
inline UInt32 THBHashArray<K, V>::hashFunction(CHBHashArrayItem::tType key) const
{
    return hash(HBGenericPtr::getConstRef(static_cast<K const*>(0), key));
}

template <class K, class V>
inline bool THBHashArray<K, V>::equalKey(CHBHashArrayItem::tType xKey, CHBHashArrayItem::tType yKey) const
{
    return HBGenericPtr::getConstRef(static_cast<K const*>(0), xKey)
        == HBGenericPtr::getConstRef(static_cast<K const*>(0), yKey);
}

template <class K, class V>
inline void THBHashArray<K, V>::clearKey(CHBHashArrayItem::tType& key) const
{
    HBGenericPtr::clear(HBGenericPtr::getRef(static_cast<K const*>(0), key));
}

template <class K, class V>
inline void THBHashArray<K, V>::clearValue(CHBHashArrayItem::tType& val) const
{
    HBGenericPtr::clear(HBGenericPtr::getRef(static_cast<V const*>(0), val));
}

template <class K, class V>
inline void THBHashArray<K, V>::copyKey(CHBHashArrayItem::tType& key) const
{
    key = HBGenericPtr::copy(HBGenericPtr::getConstRef(static_cast<K const*>(0), key));
}

template <class K, class V>
inline void THBHashArray<K, V>::copyValue(CHBHashArrayItem::tType& val) const
{
    val = HBGenericPtr::copy(HBGenericPtr::getConstRef(static_cast<V const*>(0), val));
}

template <class K, class V>
inline Int32 THBHashArray<K, V>::keyTypeId() const
{
    return HBGenericPtr::getTypeId(static_cast<K const*>(0));
}

template <class K, class V>
inline THBHashArray<K, V>::THBHashArray(V const& valUndefined, UInt32 nTableSize)
    : CHBHashArrayImpl(nTableSize), m_xValueType(valUndefined)
{
}

template <class K, class V>
inline THBHashArray<K, V>::~THBHashArray()
{
    clear();
}

template <class K, class V>
inline V& THBHashArray<K, V>::operator[](K const& key)
{
    CHBHashArrayItem* it = CHBHashArrayImpl::lookup(HBGenericPtr::cast(key));
    if (it == 0)
    {
        CHBHashArrayItem::tType ptr = HBGenericPtr::cast(m_xValueType);
        it = CHBHashArrayImpl::fastInsert(HBGenericPtr::cast(key), ptr);
    }
    return HBGenericPtr::getRef(static_cast<V const*>(0), CHBHashArrayImpl::getValue(it));
}

template <class K, class V>
inline bool const THBHashArray<K, V>::insert(K const& key, V const& val)
{
    bool bRet = isDefined(key);
    (*this)[key] = val;
    return !bRet;
}

template <class K, class V>
inline bool const THBHashArray<K, V>::isDefined(K const& key) const
{
    return CHBHashArrayImpl::lookup(HBGenericPtr::cast(key)) != 0;
}

template <class K, class V>
inline void THBHashArray<K, V>::clear()
{
    CHBHashArrayImpl::clear();
}

template <class K, class V>
inline CHBHashArrayItem* const THBHashArray<K, V>::firstItem() const
{
    return CHBHashArrayImpl::firstItem();
}

template <class K, class V>
inline CHBHashArrayItem* const THBHashArray<K, V>::nextItem(CHBHashArrayItem* pCurrentItem) const
{
    return CHBHashArrayImpl::nextItem(pCurrentItem);
}

template <class K, class V>
inline K const& THBHashArray<K, V>::getKey(CHBHashArrayItem* pCurrentItem) const
{
    return HBGenericPtr::getConstRef(static_cast<K const*>(0), CHBHashArrayImpl::getKey(pCurrentItem));
}

template <class K, class V>
inline V& THBHashArray<K, V>::getValue(CHBHashArrayItem* pCurrentItem) const
{
    return HBGenericPtr::getRef(static_cast<V const*>(0), CHBHashArrayImpl::getValue(pCurrentItem));
}

#endif
