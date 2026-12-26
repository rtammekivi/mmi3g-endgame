#ifndef CHBTHREADSAFEREFCOUNTER_HPP
#define CHBTHREADSAFEREFCOUNTER_HPP

#include "framework/core/oswrapper/HBAtomic.hpp"

class CHBThreadSafeRefCounter
{
private:
    UInt32 mRefCount;

public:
    CHBThreadSafeRefCounter();
    virtual ~CHBThreadSafeRefCounter();
    CHBThreadSafeRefCounter(CHBThreadSafeRefCounter const& other);
    CHBThreadSafeRefCounter& operator=(CHBThreadSafeRefCounter const& other);
    void addReference();
    virtual void lastReferenceRemoved() = 0;
    void removeReference();
    UInt32 getRefCount();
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

inline void CHBThreadSafeRefCounter::addReference()
{
    HBAtomic::increment(mRefCount);
}

inline void CHBThreadSafeRefCounter::removeReference()
{
    if (!HBAtomic::testDecrement(mRefCount))
    {
        lastReferenceRemoved();
    }
}

inline UInt32 CHBThreadSafeRefCounter::getRefCount()
{
    return mRefCount;
}

#endif
