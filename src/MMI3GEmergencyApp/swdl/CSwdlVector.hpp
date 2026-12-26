#ifndef CSWDLVECTOR_HPP
#define CSWDLVECTOR_HPP

#include "framework/core/containers/THBVector.hpp"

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

#endif
