#ifndef CSWDLVECTOR_HPP
#define CSWDLVECTOR_HPP

#include "framework/core/containers/THBVector.hpp"

#pragma interface

template <class T>
class CSwdlVector
{
private:
    THBVector<T> mVector;

public:
    CSwdlVector(Int32 capacity, Int32 increment);
    virtual ~CSwdlVector();
    CSwdlVector<T>& operator=(CSwdlVector<T> const& rhs);
    T& operator[](Int32 position);
    T const& operator[](Int32 position) const;
    Int32 getSize() const;
    Int32 find(T const& element) const;
    void append(T const& element);
    void clear();
    void shrink();
};

template <class T>
CSwdlVector<T>::CSwdlVector(Int32 capacity, Int32 increment)
    : mVector(capacity)
{
}

template <class T>
CSwdlVector<T>::~CSwdlVector()
{
}

template <class T>
CSwdlVector<T>& CSwdlVector<T>::operator=(CSwdlVector<T> const& rhs)
{
    mVector = rhs.mVector;
    return *this;
}

template <class T>
T& CSwdlVector<T>::operator[](Int32 position)
{
    return mVector.get(position);
}

template <class T>
T const& CSwdlVector<T>::operator[](Int32 position) const
{
    return mVector.get(position);
}

template <class T>
Int32 CSwdlVector<T>::getSize() const
{
    return mVector.size();
}

template <class T>
Int32 CSwdlVector<T>::find(T const& element) const
{
    return mVector.find(element);
}

template <class T>
void CSwdlVector<T>::append(T const& element)
{
    mVector.push_back(element);
}

template <class T>
void CSwdlVector<T>::clear()
{
    mVector.clear();
}

template <class T>
void CSwdlVector<T>::shrink()
{
    mVector.shrink();
}

#endif
