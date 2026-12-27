#include "swdl/CEmergencyImageManager.hpp"

SMetaInfoImage& SMetaInfoImage::operator=(SMetaInfoImage const& rhs)
{
    mName = rhs.mName;
    mAddress = rhs.mAddress;
    mSize = rhs.mSize;
    mType = rhs.mType;
    return *this;
}
