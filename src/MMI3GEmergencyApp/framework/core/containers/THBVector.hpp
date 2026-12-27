#ifndef THBVECTOR_HPP
#define THBVECTOR_HPP

#include "framework/core/base/HBCopy.hpp"
#include "framework/core/containers/private/CHBVectorBase.hpp"

template <class T>
class THBVector : private CHBVectorBase
{
public:
    THBVector();
    explicit THBVector(int capacity);
    THBVector(THBVector<T> const& rhs);
    ~THBVector();
    void setDummyElement(T const& dummy);
    Int32 find(T const& element) const;
    Int32 size() const;
    Int32 capacity() const;
    bool empty() const;
    void reserve(int capacity);
    T& front();
    T const& front() const;
    T& back();
    T const& back() const;
    void push_back(T const& element);
    void pop_back();
    void insert(int position, T const& element);
    void insert(int position, int number, T const* pElements);
    void erase(int position);
    void erase(int first, int last);
    void remove(T const& element);
    void clear();
    void shrink();
    void resize(int newSize, T const& element);
    T& get(int position);
    T const& get(int position) const;
    T& operator[](int position);
    T const& operator[](int position) const;
    THBVector<T>& operator=(THBVector<T> const& rhs);
    void swap(THBVector<T>& rhs);

private:
    T* mpContent;
    T mDummy;

    static T* allocate(int capacity) { return capacity != 0 ? new T[capacity] : 0; }
};

template <class T>
inline THBVector<T>::THBVector()
    : mpContent(0),
      mDummy()
{
}

template <class T>
THBVector<T>::THBVector(int capacity)
    : CHBVectorBase(capacity),
      mpContent(new T[getCapacity()]),
      mDummy()
{
}

template <class T>
THBVector<T>::THBVector(THBVector<T> const& rhs)
    : CHBVectorBase(rhs),
      mpContent(allocate(rhs.getCapacity())),
      mDummy(rhs.mDummy)
{
    if (getSize() != 0)
    {
        HB::copy(mpContent, rhs.mpContent, getSize());
    }
}

template <class T>
THBVector<T>::~THBVector()
{
    delete[] mpContent;
    mpContent = 0;
}

template <class T>
inline void THBVector<T>::setDummyElement(T const& dummy)
{
    mDummy = dummy;
}

template <class T>
Int32 THBVector<T>::find(T const& element) const
{
    Int32 result = -1;
    if (getSize() > 0)
    {
        result = getSize();
        while (--result != -1 && !(element == mpContent[result]))
        {
        }
    }
    return result;
}

template <class T>
inline Int32 THBVector<T>::size() const
{
    return getSize();
}

template <class T>
inline Int32 THBVector<T>::capacity() const
{
    return getCapacity();
}

template <class T>
inline bool THBVector<T>::empty() const
{
    return size() == 0;
}

template <class T>
void THBVector<T>::reserve(int capacity)
{
    if (getCapacity() < capacity)
    {
        T* pOldContent = mpContent;
        T* pNewContent = new T[capacity];
        if (getSize() > 0 && mpContent != 0)
        {
            HB::copy(pNewContent, mpContent, getSize());
        }
        mpContent = pNewContent;
        setCapacity(capacity);
        delete[] pOldContent;
    }
}

template <class T>
inline T& THBVector<T>::front()
{
    return get(0);
}

template <class T>
inline T const& THBVector<T>::front() const
{
    return get(0);
}

template <class T>
inline T& THBVector<T>::back()
{
    return get(getSize() - 1);
}

template <class T>
inline T const& THBVector<T>::back() const
{
    return get(getSize() - 1);
}

template <class T>
void THBVector<T>::push_back(T const& element)
{
    insert(getSize(), element);
}

template <class T>
void THBVector<T>::pop_back()
{
    erase(getSize() - 1);
}

template <class T>
inline void THBVector<T>::insert(int position, T const& element)
{
    insert(position, 1, &element);
}

template <class T>
void THBVector<T>::insert(int position, int number, T const* pElements)
{
#line 699
    if (checkInsert(position, pElements, __LINE__))
    {
        int newSize = getSize() + number;
        if (getCapacity() < newSize)
        {
            int newCapacity = calcNewCapacity(newSize);
            T* pNewContent = new T[newCapacity];
            if (getSize() > 0)
            {
                HB::copy(pNewContent, mpContent, position);
                HB::copy(pNewContent + position + number, mpContent + position, getSize() - position);
            }
            delete[] mpContent;
            mpContent = pNewContent;
            setCapacity(newCapacity);
        }
        else
        {
            for (Int32 i = getSize(); i-- > position;)
            {
                mpContent[i + number] = mpContent[i];
            }
        }
        HB::copy(&mpContent[position], pElements, number);
        setSize(newSize);
    }
}

template <class T>
inline void THBVector<T>::erase(int position)
{
    erase(position, position);
}

template <class T>
void THBVector<T>::erase(int first, int last)
{
#line 757
    if (checkErase(first, last, __LINE__))
    {
        int source = last + 1;
        int dest = first;
        while (source < getSize())
        {
            mpContent[dest++] = mpContent[source++];
        }
        setSize(getSize() + (first - last) - 1);
    }
}

template <class T>
void THBVector<T>::remove(T const& element)
{
    Int32 position = find(element);
    if (position >= 0)
    {
        erase(position);
    }
}

template <class T>
inline void THBVector<T>::clear()
{
    resize(0, T());
}

template <class T>
void THBVector<T>::shrink()
{
    if (getSize() < getCapacity())
    {
        T* pOldContent = mpContent;
        T* pNewContent = 0;
        if (getSize() > 0)
        {
            pNewContent = new T[getSize()];
            HB::copy(pNewContent, mpContent, getSize());
        }
        mpContent = pNewContent;
        setCapacity(getSize());
        delete[] pOldContent;
    }
}

template <class T>
void THBVector<T>::resize(int newSize, T const& element)
{
#line 794
    if (checkResize(newSize, __LINE__))
    {
        if (getSize() < newSize)
        {
            if (getCapacity() < newSize)
            {
                int newCapacity = calcNewCapacity(newSize);
                reserve(newCapacity);
            }
            for (int i = getSize(); i < newSize; ++i)
            {
                mpContent[i] = element;
            }
        }
        setSize(newSize);
    }
}

template <class T>
T& THBVector<T>::get(int position)
{
#line 829
    if (checkGet(position, __LINE__))
    {
        return mpContent[position];
    }
    return mDummy;
}

template <class T>
T const& THBVector<T>::get(int position) const
{
#line 850
    if (checkGet(position, __LINE__))
    {
        return mpContent[position];
    }
    return mDummy;
}

template <class T>
inline T& THBVector<T>::operator[](int position)
{
    return get(position);
}

template <class T>
inline T const& THBVector<T>::operator[](int position) const
{
    return get(position);
}

template <class T>
THBVector<T>& THBVector<T>::operator=(THBVector<T> const& rhs)
{
    if (this != &rhs)
    {
        THBVector<T> copy(rhs);
        swap(copy);
    }
    return *this;
}

template <class T>
void THBVector<T>::swap(THBVector<T>& rhs)
{
    CHBVectorBase::swap(rhs);
    T* pContent = mpContent;
    mpContent = rhs.mpContent;
    rhs.mpContent = pContent;
}

typedef THBVector<UInt16> CHBUInt16Vector;
typedef THBVector<UInt32> CHBUInt32Vector;

#endif
