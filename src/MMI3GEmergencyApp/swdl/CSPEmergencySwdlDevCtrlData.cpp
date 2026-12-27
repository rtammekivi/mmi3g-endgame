#include "swdl/CSPEmergencySwdlDevCtrlData.hpp"

__attribute__((noinline)) static IHBIStream const& operator>>(IHBIStream const& stream, bool& input)
{
    stream.read(&input, sizeof(input));
    return stream;
}

__attribute__((noinline)) static IHBOStream& operator<<(IHBOStream& stream, bool const& output)
{
    stream.write(&output, sizeof(output));
    return stream;
}

__attribute__((noinline)) static IHBIStream const& operator>>(IHBIStream const& stream, ESwdlPhase& input)
{
    stream.read(&input, sizeof(input));
    return stream;
}

__attribute__((noinline)) static IHBOStream& operator<<(IHBOStream& stream, ESwdlPhase const& output)
{
    stream.write(&output, sizeof(output));
    return stream;
}

__attribute__((noinline)) static IHBIStream const& operator>>(IHBIStream const& stream, ESwdlError& input)
{
    stream.read(&input, sizeof(input));
    return stream;
}

__attribute__((noinline)) static IHBOStream& operator<<(IHBOStream& stream, ESwdlError const& output)
{
    stream.write(&output, sizeof(output));
    return stream;
}

SEmergencySwdlDevCtrlResponse::SEmergencySwdlDevCtrlResponse()
{
}

SEmergencySwdlDevCtrlResponse::SEmergencySwdlDevCtrlResponse(SEmergencySwdlDevCtrlResponse const& rhs)
{
    mPhase = rhs.mPhase;
    mError = rhs.mError;
    mProgress = rhs.mProgress;
    mImageIndex = rhs.mImageIndex;
    mMaxImages = rhs.mMaxImages;
    mImageName = rhs.mImageName;
    mDeviceName = rhs.mDeviceName;
    mReleaseVersion = rhs.mReleaseVersion;
    mReserved = rhs.mReserved;
    mRegion = rhs.mRegion;
    mVariant = rhs.mVariant;
    mFileAccessStatus = rhs.mFileAccessStatus;
    mFileAccessType = rhs.mFileAccessType;
    mFileAccessName = rhs.mFileAccessName;
    mFileAccessDuration = rhs.mFileAccessDuration;
    mSuccess = rhs.mSuccess;
}

SEmergencySwdlDevCtrlResponse::~SEmergencySwdlDevCtrlResponse()
{
}

IHBIStream const& operator>>(IHBIStream const& stream, SEmergencySwdlDevCtrlResponse& input)
{
    stream >> input.mPhase;
    stream >> input.mError;
    stream >> input.mProgress;
    stream >> input.mImageIndex;
    stream >> input.mMaxImages;
    stream >> input.mImageName;
    stream >> input.mDeviceName;
    stream >> input.mReleaseVersion;
    stream >> input.mReserved;
    stream >> input.mRegion;
    stream >> input.mVariant;
    stream >> input.mFileAccessStatus;
    stream >> input.mFileAccessType;
    stream >> input.mFileAccessName;
    stream >> input.mFileAccessDuration;
    stream >> input.mSuccess;
    return stream;
}

SEmergencySwdlDevCtrlResponse::SEmergencySwdlDevCtrlResponse(IHBIStream const& stream)
{
    stream >> *this;
}

IHBOStream& operator<<(IHBOStream& stream, SEmergencySwdlDevCtrlResponse const& output)
{
    stream << output.mPhase;
    stream << output.mError;
    stream << output.mProgress;
    stream << output.mImageIndex;
    stream << output.mMaxImages;
    stream << output.mImageName;
    stream << output.mDeviceName;
    stream << output.mReleaseVersion;
    stream << output.mReserved;
    stream << output.mRegion;
    stream << output.mVariant;
    stream << output.mFileAccessStatus;
    stream << output.mFileAccessType;
    stream << output.mFileAccessName;
    stream << output.mFileAccessDuration;
    stream << output.mSuccess;
    return stream;
}

IHBIStream const& operator>>(IHBIStream const& stream, SEmergencySwdlDevCtrlRequest& input)
{
    stream >> input.mHwIndex;
    stream >> input.mHwVariant;
    return stream;
}

SEmergencySwdlDevCtrlRequest::SEmergencySwdlDevCtrlRequest(IHBIStream const& stream)
{
    stream >> *this;
}

IHBOStream& operator<<(IHBOStream& stream, SEmergencySwdlDevCtrlRequest const& output)
{
    stream << output.mHwIndex;
    stream << output.mHwVariant;
    return stream;
}
