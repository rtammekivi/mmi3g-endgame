#ifndef CEMERGENCYONOFFDEVCTRL_HPP
#define CEMERGENCYONOFFDEVCTRL_HPP

#include "framework/core/oswrapper/HBOSTypes.hpp"
#include "onoff/COnOffIPC.hpp"
#include "onoff/COnOffIPCClient.hpp"
#include "onoff/IEmergencyDisplay.hpp"
#include "swdl/CSPEmergencySwdlDevCtrlClientBase.hpp"
#include "swdl/CSwdlString.hpp"
#include "swdl/CSwdlTimer.hpp"

class CHBComponentThread
{
private:
    Int32 mData[4];

public:
    CHBComponentThread();
    virtual ~CHBComponentThread();
};

class CHBRootServiceStub
{
private:
    Int32 mData[46];

public:
    CHBRootServiceStub();
    virtual ~CHBRootServiceStub();
    virtual void connect(void* pMessage);
    virtual void disconnect(void* pMessage);
    virtual void processMessage(void* pMessage);
    virtual void sendAttribute(UInt32 attribute);
    virtual void updateAttribute(UInt32 attribute);
    virtual void processRequest(void* pMessage);
    virtual void addNotification(void* pMessage);
    virtual void removeNotification(void* pMessage);
    virtual void clearNotifications(void* pMessage);
    virtual void clearAllNotifications(void* pMessage);
    virtual void getAttribute(void* pMessage);
};

class CEmergencyOnOffDevCtrl : public CHBComponentThread, public CHBRootServiceStub, public CSwdlTimerListener,
    public CSPEmergencySwdlDevCtrlClientBase, public COnOffIPCClient
{
private:
    SOnOffIpcCommand mCommand;
    CSwdlTimer mIpcTimer;
    CSwdlTimer mShutdownTimer;
    CSwdlTimer mResetTimer;
    HBOSTypes::ThreadContextID mIpcThread;
    bool mUpdateSucceeded;
    bool mUpdateStarted;
    IEmergencyDisplay* mpDisplay;
    CHBString mDeviceName;
    UInt8 mMaxImages;
    UInt8 mImageIndex;
    CHBString mImageName;
    UInt32 mReleaseVersion;
    CHBString mRegion;
    CHBString mVariant;
    bool mFileAccessBlocked;
    CHBString mFileAccessName;
    bool mFileAccessOpen;
    Int32 mFileAccessDuration;
    Int32 mReserved0;
    Int32 mReserved1;
    bool mAppFpgaValid;
    bool mEmergencyFpgaValid;
    bool mShutdownInitiated;
    bool mUpdateFailed;
    CIpcDevice mIpc;

public:
    CEmergencyOnOffDevCtrl(CHBString const& threadName);
    virtual ~CEmergencyOnOffDevCtrl();
    virtual void start();
    virtual void onFinished(bool success);
    virtual void onDeviceName(CHBString const& name, EHBAttributeState const& state);
    virtual void onMaxImages(UInt8 const& images, EHBAttributeState const& state);
    virtual void onImageIndex(UInt8 const& index, EHBAttributeState const& state);
    virtual void onError(Int32 const& error, EHBAttributeState const& state);
    virtual void onImageName(CHBString const& name, EHBAttributeState const& state);
    virtual void onReleaseVersion(UInt32 const& version, EHBAttributeState const& state);
    virtual void onPhase(Int32 const& phase, EHBAttributeState const& state);
    virtual void onProgress(UInt8 const& progress, EHBAttributeState const& state);
    virtual void onRegion(CHBString const& region, EHBAttributeState const& state);
    virtual void onVariant(CHBString const& variant, EHBAttributeState const& state);
    virtual void onFileAccessStatus(bool const& isBlocked, EHBAttributeState const& state);
    virtual void onFileAccessType(bool const& isOpen, EHBAttributeState const& state);
    virtual void onFileAccessName(CHBString const& name, EHBAttributeState const& state);
    virtual void onFileAccessDuration(Int32 const& seconds, EHBAttributeState const& state);
    virtual void onTimer(UInt32 timerID);
    virtual void processEvent(COnOffIPCEvent const& event);

private:
    void checkFpgas();
    void showImage();
    void sendCommand();
    bool isDeveloperMode();
    void printDeveloperMode();
    void showShutdown();
    void startEfsDriver();
    void countUpdate(CSwdlString const& fileName);
    void writeResult();
    void enableWatchdog();
    void disableWatchdog();
    void enableNotifications();
};

HBOSTypes::ThreadContextID startOnOffIpcThread(char const* pName);
UInt32 getFpgaVersion(UInt32 address);
UInt32 getFpgaRelease(UInt32 address);

#endif
