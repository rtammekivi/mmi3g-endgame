#ifndef CSWDLFLASHHANDLE_HPP
#define CSWDLFLASHHANDLE_HPP

#include "framework/core/base/HBTypes.h"

class CSwdlFlashHandle
{
private:
    enum EState
    {
        CLOSED = 0,
        OPEN = 1,
        SHARED = 2
    };

    EState mState;
    Int32 mHandle;

public:
    bool set(Int32 handle);
    Int32 get() const;
    bool isOpen() const;
};

#endif
