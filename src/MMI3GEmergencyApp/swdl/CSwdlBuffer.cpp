#include "swdl/CSwdlFlash.hpp"

CSwdlBuffer::~CSwdlBuffer()
{
    if (mIsArray)
    {
        if (mpData != 0)
        {
            delete[] mpData;
            mpData = 0;
        }
    }
    else
    {
        if (mpData != 0)
        {
            delete mpData;
            mpData = 0;
        }
    }
}
