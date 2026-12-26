#ifndef CSPEMERGENCYSWDLDEVCTRLCLIENTBASE_HPP
#define CSPEMERGENCYSWDLDEVCTRLCLIENTBASE_HPP

#include "framework/core/base/HBError.hpp"
#include "framework/core/tscontainers/CHBString.hpp"

class CSPEmergencySwdlDevCtrlProxy;

enum EHBAttributeState
{
    ATTRIBUTE_INVALID = 0,
    ATTRIBUTE_UNKNOWN = 1,
    ATTRIBUTE_VALID = 2
};

enum ESwdlAttribute
{
    ATTRIBUTE_ERROR = 0xc0000000,
    ATTRIBUTE_PROGRESS = 0xc0000001,
    ATTRIBUTE_PHASE = 0xc0000002,
    ATTRIBUTE_IMAGE_INDEX = 0xc0000003,
    ATTRIBUTE_MAX_IMAGES = 0xc0000004,
    ATTRIBUTE_IMAGE_NAME = 0xc0000005,
    ATTRIBUTE_DEVICE_NAME = 0xc0000006,
    ATTRIBUTE_RELEASE_VERSION = 0xc0000007,
    ATTRIBUTE_REGION = 0xc0000009,
    ATTRIBUTE_VARIANT = 0xc000000a,
    ATTRIBUTE_FILE_ACCESS_STATUS = 0xc000000b,
    ATTRIBUTE_FILE_ACCESS_TYPE = 0xc000000c,
    ATTRIBUTE_FILE_ACCESS_NAME = 0xc000000d,
    ATTRIBUTE_FILE_ACCESS_DURATION = 0xc000000e
};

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
    virtual void onMessage(void* pMessage);
    virtual void onPhase(Int32 const& phase, EHBAttributeState const& state) = 0;
    virtual void onError(Int32 const& error, EHBAttributeState const& state) = 0;
    virtual void onProgress(UInt8 const& progress, EHBAttributeState const& state) = 0;
    virtual void onImageIndex(UInt8 const& index, EHBAttributeState const& state) = 0;
    virtual void onMaxImages(UInt8 const& images, EHBAttributeState const& state) = 0;
    virtual void onImageName(CHBString const& name, EHBAttributeState const& state) = 0;
    virtual void onDeviceName(CHBString const& name, EHBAttributeState const& state) = 0;
    virtual void onReleaseVersion(UInt32 const& version, EHBAttributeState const& state) = 0;
    virtual void onReserved(Int32 const& value, EHBAttributeState const& state);
    virtual void onRegion(CHBString const& region, EHBAttributeState const& state) = 0;
    virtual void onVariant(CHBString const& variant, EHBAttributeState const& state) = 0;
    virtual void onFileAccessStatus(bool const& isBlocked, EHBAttributeState const& state) = 0;
    virtual void onFileAccessType(bool const& isOpen, EHBAttributeState const& state) = 0;
    virtual void onFileAccessName(CHBString const& name, EHBAttributeState const& state) = 0;
    virtual void onFileAccessDuration(Int32 const& seconds, EHBAttributeState const& state) = 0;
    virtual void onStarted(Int32 result);
    virtual void onFinished(bool success) = 0;
    virtual void onRequestError(Int32 error);
    virtual void onServiceAvailable(UInt32 serviceID);
    virtual void onServiceUnavailable(UInt32 serviceID);
    void setNotification(UInt32 attribute, bool enable);
    Int32 startUpdate(UInt8 hwSample, UInt8 hwVariant);
};

class CSPEmergencySwdlDevCtrlProxy
{
public:
    Int32 startUpdate(CSPEmergencySwdlDevCtrlClientBase* pClient, UInt8 hwSample, UInt8 hwVariant);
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
