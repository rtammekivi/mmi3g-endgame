#ifndef CSPEMERGENCYSWDLDEVCTRLSTUB_HPP
#define CSPEMERGENCYSWDLDEVCTRLSTUB_HPP

#include "framework/core/tscontainers/CHBString.hpp"

class CSPEmergencySwdlDevCtrlStub
{
private:
    Int32 mData[29];
    CHBString mImageName;
    Int32 mData2[8];
    Int32 mFileAccessDuration;
    Int32 mData1[15];

public:
    CSPEmergencySwdlDevCtrlStub();
    virtual ~CSPEmergencySwdlDevCtrlStub();
    virtual void connect(void* pMessage);
    virtual UInt32 getServiceID() const;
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
    virtual void setFileAccessDuration(Int32 seconds);
    virtual void startUpdate(UInt8 const& hwIndex, UInt8 const& hwVariant) = 0;
    virtual void sendFinished(bool const& success);
    virtual void onConnected(void* pMessage);
    virtual void onDisconnected(void* pMessage);
    CHBString const& getImageName() const { return mImageName; }
    Int32 const& getFileAccessDuration() const { return mFileAccessDuration; }
};

#endif
