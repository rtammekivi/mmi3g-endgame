#ifndef CASWDLFPGAPERSISTENCEINFO_HPP
#define CASWDLFPGAPERSISTENCEINFO_HPP

#include "framework/core/base/HBTypes.h"

struct CASWDLFpgaPersistenceInfo
{
    char mMagic[10];
    UInt8 mVersion;
    char mVariant[5];
    char mHwIndex[3];
    char mRegion[20];
    UInt8 mStep;
    UInt8 mITHwIndex;
    bool mIgnoreRegionVariant;
    bool mLoop;
    UInt8 mRepeat;
    UInt32 mChecksum;

    CASWDLFpgaPersistenceInfo();
    static bool search(UInt32 address, CASWDLFpgaPersistenceInfo& info);
    UInt32 calculateChecksum() const;
    bool isValid() const;
};

#endif
