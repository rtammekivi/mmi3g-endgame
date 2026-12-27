#ifndef CSPEMERGENCYSWDLDEVCTRLCLIENTBASE_HPP
#define CSPEMERGENCYSWDLDEVCTRLCLIENTBASE_HPP

#include "framework/core/base/HBError.hpp"
#include "framework/core/tscontainers/CHBString.hpp"
#include "swdl/CSPEmergencySwdlDevCtrlProxy.hpp"

void onServiceNotImplemented();

class CHBClientBase
{
private:
    Int32 mData[3];

public:
    CHBClientBase();
    virtual ~CHBClientBase();
};

class CHBServiceListener
{
public:
    CHBServiceListener();
    virtual ~CHBServiceListener();
    virtual void onServiceAvailable(UInt32 serviceID) = 0;
    virtual void onServiceUnavailable(UInt32 serviceID) = 0;
};

class CSPEmergencySwdlDevCtrlClientBase : public CHBClientBase, public CHBServiceListener
{
private:
    CSPEmergencySwdlDevCtrlProxy* mpProxy;
    Int32 mRequestID;

public:
    CSPEmergencySwdlDevCtrlClientBase(char const* pName);
    virtual ~CSPEmergencySwdlDevCtrlClientBase();
    virtual void onMessage(CHBServiceNotificationEvent const& event);
    virtual void onPhase(Int32 const& phase, EHBAttributeState const& state);
    virtual void onError(Int32 const& error, EHBAttributeState const& state);
    virtual void onProgress(UInt8 const& progress, EHBAttributeState const& state);
    virtual void onImageIndex(UInt8 const& index, EHBAttributeState const& state);
    virtual void onMaxImages(UInt8 const& images, EHBAttributeState const& state);
    virtual void onImageName(CHBString const& name, EHBAttributeState const& state);
    virtual void onDeviceName(CHBString const& name, EHBAttributeState const& state);
    virtual void onReleaseVersion(UInt32 const& version, EHBAttributeState const& state);
    virtual void onReserved(CHBString const& value, EHBAttributeState const& state);
    virtual void onRegion(CHBString const& region, EHBAttributeState const& state);
    virtual void onVariant(CHBString const& variant, EHBAttributeState const& state);
    virtual void onFileAccessStatus(bool const& isBlocked, EHBAttributeState const& state);
    virtual void onFileAccessType(bool const& isOpen, EHBAttributeState const& state);
    virtual void onFileAccessName(CHBString const& name, EHBAttributeState const& state);
    virtual void onFileAccessDuration(UInt32 const& seconds, EHBAttributeState const& state);
    virtual void onRequestRejected(UInt32 type, Int32 const& error);
    virtual void onFinished(bool success);
    virtual void onRequestError(Int32 error);
    virtual void onServiceAvailable(UInt32 serviceID);
    virtual void onServiceUnavailable(UInt32 serviceID);
    void setNotification(UInt32 attribute, bool enable);
    Int32 startUpdate(UInt8 hwSample, UInt8 hwVariant);
};

inline Int32 CSPEmergencySwdlDevCtrlClientBase::startUpdate(UInt8 hwSample, UInt8 hwVariant)
{
#line 522
    if (mpProxy == 0)
    {
        doCheapAssert(__LINE__, HB_SOURCE_FILE);
        return 0;
    }
    return mpProxy->startUpdate(this, hwSample, hwVariant);
}

#endif
