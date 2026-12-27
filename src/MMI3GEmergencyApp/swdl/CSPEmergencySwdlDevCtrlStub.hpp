#ifndef CSPEMERGENCYSWDLDEVCTRLSTUB_HPP
#define CSPEMERGENCYSWDLDEVCTRLSTUB_HPP

#include "swdl/CHBStubBase.hpp"
#include "swdl/CSPEmergencySwdlDevCtrlEvents.hpp"
#include "swdl/CSPEmergencySwdlDevCtrlTypes.hpp"

class CSPEmergencySwdlDevCtrlStub : public CHBStubBase
{
private:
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
    EHBAttributeState mPhaseState;
    EHBAttributeState mErrorState;
    EHBAttributeState mProgressState;
    EHBAttributeState mImageIndexState;
    EHBAttributeState mMaxImagesState;
    EHBAttributeState mImageNameState;
    EHBAttributeState mDeviceNameState;
    EHBAttributeState mReleaseVersionState;
    EHBAttributeState mReservedState;
    EHBAttributeState mRegionState;
    EHBAttributeState mVariantState;
    EHBAttributeState mFileAccessStatusState;
    EHBAttributeState mFileAccessTypeState;
    EHBAttributeState mFileAccessNameState;
    EHBAttributeState mFileAccessDurationState;

    void sendBusy(SServiceNotification const& notification);
    bool acceptRequest(SServiceNotification& notification, UInt32 request, Int32 requestID);
    void processRequest(CSPEmergencySwdlDevCtrlRequestEvent const& event);
    void processSubscription(CHBServiceRequestEvent const& event);
    CSPEmergencySwdlDevCtrlResponseEvent* createResponse(SServiceNotification const& notification);
    void notify(UInt32 attribute);

public:
    CSPEmergencySwdlDevCtrlStub();
    virtual ~CSPEmergencySwdlDevCtrlStub();
    virtual void connect(void* pMessage);
    virtual CHBVersion getVersion() const;
    virtual void setPhase(Int32 const& phase);
    virtual void setError(Int32 const& error);
    virtual void setProgress(UInt8 progress);
    virtual void setImageIndex(UInt8 index);
    virtual void setMaxImages(UInt8 images);
    virtual void setImageName(CHBString const& name);
    virtual void setDeviceName(CHBString const& name);
    virtual void setReleaseVersion(UInt32 version);
    virtual void setReserved(CHBString const& value);
    virtual void setRegion(CHBString const& region);
    virtual void setVariant(CHBString const& variant);
    virtual void setFileAccessStatus(bool isBlocked);
    virtual void setFileAccessType(bool isRead);
    virtual void setFileAccessName(CHBString const& name);
    virtual void setFileAccessDuration(UInt32 seconds);
    virtual void startUpdate(UInt8 const& hwIndex, UInt8 const& hwVariant) = 0;
    virtual void sendFinished(bool const& success);
    virtual void onSubscribed(UInt32 const& attribute);
    virtual void onUnsubscribed(UInt32 const& attribute);
    CHBString const& getImageName() const { return mImageName; }
    UInt32 const& getFileAccessDuration() const { return mFileAccessDuration; }
};

#endif
