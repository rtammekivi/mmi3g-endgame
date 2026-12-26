#include "framework/core/base/CHBVersion.hpp"

CHBVersion const CHBVersion::invalid(0, 0, 0);

CHBVersion::CHBVersion(UInt16 const majorNumber, UInt16 const minorNumber)
    : mMajor(majorNumber),
      mMinor(minorNumber),
      mPatch(0)
{
}

CHBVersion::CHBVersion(UInt16 const majorNumber, UInt16 const minorNumber, UInt16 const patchNumber)
    : mMajor(majorNumber),
      mMinor(minorNumber),
      mPatch(patchNumber)
{
}

CHBVersion::CHBVersion(CHBVersion const& other)
    : mMajor(other.getMajor()),
      mMinor(other.getMinor()),
      mPatch(other.getPatch())
{
}

CHBVersion::~CHBVersion()
{
}
