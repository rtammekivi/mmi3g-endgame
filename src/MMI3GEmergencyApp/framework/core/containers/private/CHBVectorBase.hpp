#ifndef CHBVECTORBASE_HPP
#define CHBVECTORBASE_HPP

#include "framework/core/base/HBTypes.h"

class CHBVectorBase
{
public:
    CHBVectorBase();
    explicit CHBVectorBase(Int32 capacity);
    CHBVectorBase(CHBVectorBase const& rhs);
    void swap(CHBVectorBase& rhs);
    Int32 getSize() const;
    void setSize(Int32 size);
    Int32 getCapacity() const;
    void setCapacity(Int32 capacity);
    bool checkInsert(Int32 position, void const* pElements, UInt32 lineNr) const;
    bool checkErase(Int32 first, Int32 last, UInt32 lineNr) const;
    bool checkResize(Int32 newSize, UInt32 lineNr) const;
    bool checkGet(Int32 position, UInt32 lineNr) const;
    Int32 calcNewCapacity(Int32 minCapacity) const;

protected:
    ~CHBVectorBase();

private:
    Int32 mSize;
    Int32 mCapacity;
};

inline CHBVectorBase::CHBVectorBase()
    : mSize(0),
      mCapacity(0)
{
}

inline CHBVectorBase::CHBVectorBase(CHBVectorBase const& rhs)
    : mSize(rhs.mSize),
      mCapacity(rhs.mCapacity)
{
}

inline CHBVectorBase::~CHBVectorBase()
{
}

inline Int32 CHBVectorBase::getSize() const
{
    return mSize;
}

inline void CHBVectorBase::setSize(Int32 size)
{
    mSize = size;
}

inline Int32 CHBVectorBase::getCapacity() const
{
    return mCapacity;
}

inline void CHBVectorBase::setCapacity(Int32 capacity)
{
    mCapacity = capacity;
}

#endif
