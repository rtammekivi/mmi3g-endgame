#ifndef THBPTRVECTOR_HPP
#define THBPTRVECTOR_HPP

#include "framework/core/containers/THBVector.hpp"

template <class T>
class THBPtrVector
{
private:
    THBVector<void*> mVector;

public:
    THBPtrVector();
    explicit THBPtrVector(int capacity);
    THBPtrVector(THBPtrVector<T> const& rhs);
    ~THBPtrVector();
    Int32 find(T* elem) const;
    void replace(int pos, T* elem);
    Int32 size() const;
    Int32 capacity() const;
    bool empty() const;
    void reserve(int newCapacity);
    T* front();
    T* back();
    void push_back(T* elem);
    void pop_back();
    void insert(int pos, T* elem);
    void erase(int pos);
    void erase(int first, int last);
    void remove(T* elem);
    void clear();
    void resize(int newSize, T* elem);
    T* get(int pos);
    T* const get(int pos) const;
    T* operator[](int pos);
    T const* operator[](int pos) const;
};

template <class T>
inline THBPtrVector<T>::THBPtrVector()
{
    mVector.setDummyElement(0);
}

template <class T>
inline THBPtrVector<T>::THBPtrVector(int capacity)
    : mVector(capacity)
{
    mVector.setDummyElement(0);
}

template <class T>
inline THBPtrVector<T>::THBPtrVector(THBPtrVector<T> const& rhs)
    : mVector(rhs.mVector)
{
}

template <class T>
inline THBPtrVector<T>::~THBPtrVector()
{
}

template <class T>
inline Int32 THBPtrVector<T>::find(T* elem) const
{
    return mVector.find(elem);
}

template <class T>
inline void THBPtrVector<T>::replace(int pos, T* elem)
{
    mVector[pos] = elem;
}

template <class T>
inline Int32 THBPtrVector<T>::size() const
{
    return mVector.size();
}

template <class T>
inline Int32 THBPtrVector<T>::capacity() const
{
    return mVector.capacity();
}

template <class T>
inline bool THBPtrVector<T>::empty() const
{
    return mVector.empty();
}

template <class T>
inline void THBPtrVector<T>::reserve(int newCapacity)
{
    mVector.reserve(newCapacity);
}

template <class T>
inline T* THBPtrVector<T>::front()
{
    return static_cast<T*>(mVector.front());
}

template <class T>
inline T* THBPtrVector<T>::back()
{
    return static_cast<T*>(mVector.back());
}

template <class T>
inline void THBPtrVector<T>::push_back(T* elem)
{
    mVector.push_back(elem);
}

template <class T>
inline void THBPtrVector<T>::pop_back()
{
    mVector.pop_back();
}

template <class T>
inline void THBPtrVector<T>::insert(int pos, T* elem)
{
    mVector.insert(pos, elem);
}

template <class T>
inline void THBPtrVector<T>::erase(int pos)
{
    mVector.erase(pos);
}

template <class T>
inline void THBPtrVector<T>::erase(int first, int last)
{
    mVector.erase(first, last);
}

template <class T>
inline void THBPtrVector<T>::remove(T* elem)
{
    mVector.remove(elem);
}

template <class T>
inline void THBPtrVector<T>::clear()
{
    mVector.clear();
}

template <class T>
inline void THBPtrVector<T>::resize(int newSize, T* elem)
{
    mVector.resize(newSize, elem);
}

template <class T>
inline T* THBPtrVector<T>::get(int pos)
{
    return static_cast<T*>(mVector.get(pos));
}

template <class T>
inline T* const THBPtrVector<T>::get(int pos) const
{
    return static_cast<T*>(mVector.get(pos));
}

template <class T>
inline T* THBPtrVector<T>::operator[](int pos)
{
    return get(pos);
}

template <class T>
inline T const* THBPtrVector<T>::operator[](int pos) const
{
    return get(pos);
}

#endif
