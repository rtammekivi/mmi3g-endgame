#ifndef CASWDLEMERGENCYSOURCE_HPP
#define CASWDLEMERGENCYSOURCE_HPP

#include "framework/core/containers/THBVector.hpp"
#include "framework/core/oswrapper/HBOSTypes.hpp"
#include "swdl/CASWDLFileAccess.hpp"
#include "swdl/CSWDLMountEvent.hpp"
#include "swdl/CSwdlString.hpp"
#include "swdl/CSwdlTimer.hpp"
#include "swdl/CSwdlVector.hpp"

enum ESwdlMedium
{
    MEDIUM_NONE = 0,
    MEDIUM_NFS = 1,
    MEDIUM_CD = 2,
    MEDIUM_USB = 3,
    MEDIUM_SD1 = 4,
    MEDIUM_SD2 = 5,
    MEDIUM_CIFS = 6,
    MEDIUM_DIRECTORY = 7
};

class ISwdlMountListener
{
public:
    ISwdlMountListener();
    virtual ~ISwdlMountListener();
    virtual void onMounted(bool success) = 0;
    virtual void onUnmounted(bool success) = 0;
};

class CASWDLEmergencySource : public CSWDLMountEventClient, public CSwdlTimerListener
{
private:
    enum EState
    {
        STATE_IDLE = 0,
        STATE_FAILED = 8
    };

    enum EMassStorageClass
    {
        MASS_STORAGE_USB = 8,
        MASS_STORAGE_SDC = 441
    };

    CHBString mServer;
    CHBString mCurrentServer;
    CHBString mNfsPath;
    bool mIsNfs;
    CHBString mDirectory;
    HBOSTypes::ThreadContextID mThreadID;
    ISwdlMountListener* mpListener;
    ESwdlMedium mMedium;
    CSwdlString mPath;
    THBVector<CHBString> mServers;
    Int32 mServerIndex;
    CSwdlString mReleasePath;
    CSwdlString mRootPath;
    EState mState;
    bool mIsActive;
    Int32 mID;
    CSwdlTimer mTimer;
    CSwdlTimer mCifsTimer;
    UInt32 mSubDir;
    UInt32 mStep;
    UInt32 mMaxSubDir;
    CASWDLFileAccess* mpFileAccess;
    bool mIsMedialauncherRunning;
    CHBString mCifsHost;
    CHBString mCifsPassword;
    CHBString mCifsUser;
    CHBString mCifsShare;
    CHBString mCifsMountPoint;
    UInt32 mCifsMounts;
    bool mIsCdMounted;

    static CHBString sDirectory;
    static CHBString sMountThreadName;
    static CHBString sNfsServer;
    static CHBString sNfsPath;

    CHBString getNfsPath();
    bool getMedialauncherMountPoint(EMassStorageClass storageClass, CHBString& mountPoint, bool isFirst);
    bool getSdcardMountPoint(CHBString& mountPoint, bool isFirst);
    bool getUsbMountPoint(CHBString& mountPoint);
    void setRootPath(CSwdlString const& path);
    void mountCd();
    CHBString getNextServer();
    CHBString getFirstServer();
    CHBString getIpOfNfsServer();
    void notify(bool isAvailable);
    void onMediumMounted(CHBString mountPoint);

public:
    CASWDLEmergencySource(ISwdlMountListener* pListener);
    virtual ~CASWDLEmergencySource();
    virtual void processEvent(CSWDLMountEvent const& event);
    virtual void onTimer(CHBTimerEvent const& event);
    void setFileAccess(CASWDLFileAccess* pFileAccess);
    void setPath(CSwdlString const& path);
    void setUseSubDirs(UInt32 subDir);
    bool parse(CSwdlVector<CSwdlString> const& lines);
    void mount(ESwdlMedium const& medium);
    ESwdlMedium const& getMedium() const { return mMedium; }
};

#endif
