#ifndef CHBBINARYSEMAPHORE_HPP
#define CHBBINARYSEMAPHORE_HPP

#include "framework/core/oswrapper/HBOSTypes.hpp"

class CHBBinarySemaphore
{
private:
    HBOSTypes::SEMHANDLE mSemHandle;

public:
    CHBBinarySemaphore(bool isAvailable, bool isProcessShareable);
    ~CHBBinarySemaphore();
    void lock();
    bool lock(bool wait);
    void unlock();

private:
    CHBBinarySemaphore(CHBBinarySemaphore const&);
    CHBBinarySemaphore& operator=(CHBBinarySemaphore const&);
    bool lock(HBOSTypes::WaitTimeout timeout);
};

#endif
