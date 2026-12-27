#ifndef CSWDLLOCK_HPP
#define CSWDLLOCK_HPP

#include "framework/core/oswrapper/CHBMutex.hpp"

class CSwdlLock
{
private:
    CHBMutex& mMutex;

public:
    CSwdlLock(CHBMutex& mutex);
    virtual ~CSwdlLock();
};

#endif
