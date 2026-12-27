#ifndef CSPEMERGENCYSWDLDEVCTRLPROXY_HPP
#define CSPEMERGENCYSWDLDEVCTRLPROXY_HPP

#include "swdl/CHBProxyBase.hpp"
#include "swdl/CSPEmergencySwdlDevCtrlEvents.hpp"

class CHBServiceListener;

class CSPEmergencySwdlDevCtrlProxy : public CHBProxyBase
{
    friend class CSPEmergencySwdlDevCtrlClientBase;

private:
    Int32 mPhase;
    Int32 mError;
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
    EHBAttributeState mSuccessState;
    bool mSuccess;
    Int32 mLastError;

    static SHBProxyInfo const& getInfo();
    CSPEmergencySwdlDevCtrlRequestEvent* createRequest(UInt32 request);

public:
    CSPEmergencySwdlDevCtrlProxy(char const* pName, UInt32 instance);
    virtual ~CSPEmergencySwdlDevCtrlProxy();
    static CSPEmergencySwdlDevCtrlProxy* attach(char const* pName, CHBServiceListener* pListener);
    static CHBProxyBase* create(char const* pName, UInt32 instance);
    void detach(CHBClientBase* pClient);
    void removeListener(CHBServiceListener* pListener);
    Int32 startUpdate(CHBClientBase* pClient, UInt8 hwSample, UInt8 hwVariant);
    virtual void handleMessage(CSPEmergencySwdlDevCtrlResponseEvent const& event);
};

#endif
