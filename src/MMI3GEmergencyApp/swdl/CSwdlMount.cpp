#include "swdl/CASWDLMountWorker.hpp"

CSwdlMount::CSwdlMount(CHBString const& source, CHBString const& mountPoint, Int32 flags, Int32 type,
    CHBString const& options)
    : mSource(source),
      mMountPoint(mountPoint),
      mFlags(flags),
      mType(type),
      mOptions(options)
{
    if (mType == NFS)
    {
        mOptions = "ver3";
    }
}

CSwdlMount::~CSwdlMount()
{
}

char const* CSwdlMount::getTypeName() const
{
    static char const* const sTypeNames[] = {"qnx4", "cd", "fat16", "fat32", "ext2", "dos", "ifs", "cifs", "nfs"};
    char const* pName = "";
    if (static_cast<UInt32>(mType) < sizeof(sTypeNames) / sizeof(sTypeNames[0]))
    {
        pName = sTypeNames[mType];
    }
    return pName;
}

CSwdlMount::CSwdlMount(CSwdlMount const& mount)
    : mSource(mount.mSource),
      mMountPoint(mount.mMountPoint),
      mFlags(mount.mFlags),
      mType(mount.mType),
      mOptions(mount.mOptions)
{
}
