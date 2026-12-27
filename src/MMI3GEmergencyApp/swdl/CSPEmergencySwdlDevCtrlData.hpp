#ifndef CSPEMERGENCYSWDLDEVCTRLDATA_HPP
#define CSPEMERGENCYSWDLDEVCTRLDATA_HPP

#include "framework/core/stream/HBStreamable.hpp"
#include "framework/core/tscontainers/CHBString.hpp"

enum ESwdlPhase
{
    SWDL_PHASE_NONE = 0
};

enum ESwdlError
{
    SWDL_ERROR_NONE = 0
};

struct SEmergencySwdlDevCtrlResponse
{
    ESwdlPhase mPhase;
    ESwdlError mError;
    UInt8 mProgress;
    UInt8 mImageIndex;
    UInt8 mMaxImages;
    CHBString mImageName;
    CHBString mDeviceName;
    UInt32 mReleaseVersion;
    CHBString mReserved;
    CHBString mRegion;
    CHBString mVariant;
    bool mFileAccessStatus;
    bool mFileAccessType;
    CHBString mFileAccessName;
    UInt32 mFileAccessDuration;
    bool mSuccess;

    SEmergencySwdlDevCtrlResponse();
    SEmergencySwdlDevCtrlResponse(SEmergencySwdlDevCtrlResponse const& rhs);
    SEmergencySwdlDevCtrlResponse(IHBIStream const& stream);
    ~SEmergencySwdlDevCtrlResponse();
    ESwdlPhase const& getPhase() const { return mPhase; }
    ESwdlError const& getError() const { return mError; }
    UInt8 const& getProgress() const { return mProgress; }
    UInt8 const& getImageIndex() const { return mImageIndex; }
    UInt8 const& getMaxImages() const { return mMaxImages; }
    CHBString const& getImageName() const { return mImageName; }
    CHBString const& getDeviceName() const { return mDeviceName; }
    UInt32 const& getReleaseVersion() const { return mReleaseVersion; }
    CHBString const& getReserved() const { return mReserved; }
    CHBString const& getRegion() const { return mRegion; }
    CHBString const& getVariant() const { return mVariant; }
    bool const& getFileAccessStatus() const { return mFileAccessStatus; }
    bool const& getFileAccessType() const { return mFileAccessType; }
    CHBString const& getFileAccessName() const { return mFileAccessName; }
    UInt32 const& getFileAccessDuration() const { return mFileAccessDuration; }
    bool const& isSuccess() const { return mSuccess; }
    void setPhase(ESwdlPhase const& phase) { mPhase = phase; }
    void setError(ESwdlError const& error) { mError = error; }
    void setProgress(UInt8 const& progress) { mProgress = progress; }
    void setImageIndex(UInt8 const& index) { mImageIndex = index; }
    void setMaxImages(UInt8 const& images) { mMaxImages = images; }
    void setImageName(CHBString const& name) { mImageName = name; }
    void setDeviceName(CHBString const& name) { mDeviceName = name; }
    void setReleaseVersion(UInt32 const& version) { mReleaseVersion = version; }
    void setReserved(CHBString const& value) { mReserved = value; }
    void setRegion(CHBString const& region) { mRegion = region; }
    void setVariant(CHBString const& variant) { mVariant = variant; }
    void setFileAccessStatus(bool const& isBlocked) { mFileAccessStatus = isBlocked; }
    void setFileAccessType(bool const& isRead) { mFileAccessType = isRead; }
    void setFileAccessName(CHBString const& name) { mFileAccessName = name; }
    void setFileAccessDuration(UInt32 const& seconds) { mFileAccessDuration = seconds; }
    void setSuccess(bool const& success) { mSuccess = success; }
};

struct SEmergencySwdlDevCtrlRequest
{
    UInt8 mHwIndex;
    UInt8 mHwVariant;

    SEmergencySwdlDevCtrlRequest() {}
    SEmergencySwdlDevCtrlRequest(UInt8 hwIndex, UInt8 hwVariant)
        : mHwIndex(hwIndex),
          mHwVariant(hwVariant)
    {
    }
    SEmergencySwdlDevCtrlRequest(IHBIStream const& stream);
    void setHwIndex(UInt8 const& hwIndex) { mHwIndex = hwIndex; }
    void setHwVariant(UInt8 const& hwVariant) { mHwVariant = hwVariant; }
};

IHBIStream const& operator>>(IHBIStream const& stream, UInt32& input);
IHBOStream& operator<<(IHBOStream& stream, UInt32 const& output);
IHBIStream const& operator>>(IHBIStream const& stream, CHBString& input);
IHBOStream& operator<<(IHBOStream& stream, CHBString const& output);
IHBIStream const& operator>>(IHBIStream const& stream, SEmergencySwdlDevCtrlResponse& input);
IHBOStream& operator<<(IHBOStream& stream, SEmergencySwdlDevCtrlResponse const& output);
IHBIStream const& operator>>(IHBIStream const& stream, SEmergencySwdlDevCtrlRequest& input);
IHBOStream& operator<<(IHBOStream& stream, SEmergencySwdlDevCtrlRequest const& output);

#endif
