#ifndef CHBTHREADSAFEREFCOUNTER_HPP
#define CHBTHREADSAFEREFCOUNTER_HPP

#include "framework/core/oswrapper/HBAtomic.hpp"

class CHBThreadSafeRefCounter
{
private:
    UInt32 mRefCount;

public:
    CHBThreadSafeRefCounter();
    virtual ~CHBThreadSafeRefCounter() = 0;
    CHBThreadSafeRefCounter(CHBThreadSafeRefCounter const& other);
    CHBThreadSafeRefCounter& operator=(CHBThreadSafeRefCounter const& other);
    __attribute__((noinline)) void addReference()
    {
        HBAtomic::increment(mRefCount);
    }
    virtual void lastReferenceRemoved() = 0;
    void removeReference();
    __attribute__((noinline)) UInt32 getRefCount()
    {
        return mRefCount;
    }
};

inline CHBThreadSafeRefCounter::CHBThreadSafeRefCounter()
    : mRefCount(0)
{
}

inline CHBThreadSafeRefCounter::CHBThreadSafeRefCounter(CHBThreadSafeRefCounter const&)
    : mRefCount(0)
{
}

inline CHBThreadSafeRefCounter& CHBThreadSafeRefCounter::operator=(CHBThreadSafeRefCounter const&)
{
    return *this;
}

inline void CHBThreadSafeRefCounter::removeReference()
{
    if (!HBAtomic::testDecrement(mRefCount))
    {
        lastReferenceRemoved();
    }
}

#endif
