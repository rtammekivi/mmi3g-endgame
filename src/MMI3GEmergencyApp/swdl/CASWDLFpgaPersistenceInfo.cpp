#include <stdio.h>
#include <string.h>

#include "framework/core/base/HBError.hpp"
#include "swdl/CASWDLFpgaPersistenceInfo.hpp"
#include "swdl/CSwdlFlash.hpp"

static CASWDLFpgaPersistenceInfo sInfo;

CASWDLFpgaPersistenceInfo::CASWDLFpgaPersistenceInfo()
    : mVersion(1),
      mStep(0),
      mITHwIndex(0),
      mIgnoreRegionVariant(false),
      mLoop(false),
      mRepeat(0),
      mChecksum(0)
{
    memset(mHwIndex, 0, sizeof(mHwIndex));
    memset(mVariant, 0, sizeof(mVariant));
    memset(mRegion, 0, sizeof(mRegion));
    strcpy(mMagic, "@SWDL V1@");
}

bool CASWDLFpgaPersistenceInfo::search(UInt32 address, CASWDLFpgaPersistenceInfo& info)
{
    CSwdlFlash flash;
    UInt8 buffer[10000];
    if (flash.access(CSwdlFlash::READ, address, sizeof(buffer), buffer) != 0)
    {
#line 130
        doCheapAssert(__LINE__, HB_SOURCE_FILE);
        return false;
    }
    UInt32 i;
    for (i = 0; i < sizeof(buffer) - sizeof(info); ++i)
    {
        printf("scan for info: %x: %.2x %.2x %.2x %.2x %.2x\n", address + i, buffer[i], buffer[i + 1], buffer[i + 2],
            buffer[i + 3], buffer[i + 4]);
        if (memcmp(&buffer[i], info.mMagic, sizeof(info.mMagic)) == 0)
        {
            memcpy(&info, &buffer[i], sizeof(info));
            break;
        }
    }
    bool isFound = i < sizeof(buffer);
    printf("searchInfo %d\n", isFound);
    return isFound;
}

UInt32 CASWDLFpgaPersistenceInfo::calculateChecksum() const
{
    CSwdlCrc32 crc(true);
    UInt8 const* pData = reinterpret_cast<UInt8 const*>(this);
    for (UInt32 i = sizeof(*this) - sizeof(mChecksum); i != 0; --i)
    {
        crc.add(*pData++);
    }
    return crc.getValue();
}

bool CASWDLFpgaPersistenceInfo::isValid() const
{
    return strcmp(mMagic, "@SWDL V1@") == 0 && mVersion == 1 && calculateChecksum() == mChecksum;
}
