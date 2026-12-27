#ifndef CHBVERSION_HPP
#define CHBVERSION_HPP

#include "framework/core/base/HBTypes.h"

class CHBVersion
{
public:
    static CHBVersion const invalid;

private:
    UInt16 mMajor;
    UInt16 mMinor;
    UInt16 mPatch;

public:
    CHBVersion();
    CHBVersion(UInt16 majorNumber, UInt16 minorNumber);
    CHBVersion(UInt16 majorNumber, UInt16 minorNumber, UInt16 patchNumber);
    CHBVersion(CHBVersion const& other);
    ~CHBVersion();
    bool const isValid() const;
    bool const isCompatible(CHBVersion const& other) const;
    UInt16 const getMajor() const;
    UInt16 const getMinor() const;
    UInt16 const getPatch() const;
    CHBVersion& operator=(CHBVersion const& other);
    bool const operator==(CHBVersion const& other) const;
    bool const operator!=(CHBVersion const& other) const;
    bool const operator<(CHBVersion const& other) const;
    bool const operator>(CHBVersion const& other) const;
};

inline UInt16 const CHBVersion::getMajor() const
{
    return mMajor;
}

inline UInt16 const CHBVersion::getMinor() const
{
    return mMinor;
}

inline UInt16 const CHBVersion::getPatch() const
{
    return mPatch;
}

#endif
