#ifndef CEMERGENCYSWDLDEVCTRL_HPP
#define CEMERGENCYSWDLDEVCTRL_HPP

#include "onoff/CEmergencyOnOffDevCtrl.hpp"
#include "swdl/CASWDLEmergencySource.hpp"
#include "swdl/CASWDLFileAccess.hpp"
#include "swdl/CASWDLEmergencyProcessFileAccessEvent.hpp"
#include "swdl/CASWDLFpgaPersistenceInfo.hpp"
#include "swdl/CEmergencyImageManager.hpp"
#include "swdl/CASWDLMetaInfo.hpp"
#include "swdl/CASWDLScriptManager.hpp"
#include "swdl/CSPEmergencySwdlDevCtrlStub.hpp"
#include "swdl/CSwdlFlash.hpp"
#include "swdl/CASWDLEmergencySourceEvent.hpp"
#include "swdl/CSwdlProgress.hpp"

class CEmergencySwdlDevCtrl : public CHBComponentThread, public CSPEmergencySwdlDevCtrlStub, public ISwdlMountListener,
    public ISwdlFileAccessListener, public CGProgressCtrl, public CASWDLEmergencySourceEventClient, public CSwdlTimerListener
{
public:
    enum EStep
    {
        STEP_NONE = 0,
        STEP_ERASE = 1,
        STEP_PROGRAM = 2,
        STEP_VERIFY = 3
    };

private:
    CASWDLFpgaPersistenceInfo mInfo;
    CSwdlString mMetaInfoPath;
    CSwdlVector<SMetaInfoImage> mImages;
    UInt8 mImageIndex;
    HBOSTypes::ThreadContextID mFlashThread;
    bool mUseUpdateFile;
    CSwdlString mUpdateFileName;
    bool mIsMetaInfoRead;
    CSwdlString mReserved0;
    Int32 mFileRequest;
    Int32 mFileHandle;
    CASWDLEmergencyProcessFileAccessEvent* mpFileAccessEvent;
    UInt32 mFileSize;
    UInt32 mImageAddress;
    UInt8* mpBuffer;
    UInt32 mBufferSize;
    CASWDLEmergencySource mSource;
    CEmergencyImageManager* mpImageManager;
    EStep mStep;
    bool mIsFlashing;
    bool mIsErased;
    bool mIsFileRead;
    bool mIsFpgaUpdate;
    UInt32 mFirstWord;
    UInt8 mHwVariant;
    CSwdlVector<ESwdlMedium> mMedia;
    UInt8 mMediumIndex;
    bool mUseDefaultInfo;
    bool mInitFpga;
    bool mEraseOrphanedHeaders;
    CSwdlTimer mFileTimer;
    CSwdlTimer mFileAccessTimer;
    CSwdlTimer mScriptTimer;
    UInt32 mBytesRead;
    CASWDLScriptManager* mpScriptManager;
    CSwdlVector<CSwdlString> mUpdateLines;
    Int32 mReserved1;
    bool mIsRegionValid;
    Int32 mSubDirIndex;

    static CSwdlString sUpdateFileName;
    static CSwdlString sDeviceName;
    static CHBString sFlashThreadName;
    static CHBMutex sMetaInfoMutex;
    static CASWDLFileAccess* spFileAccess;
    static CASWDLMetaInfo* spMetaInfo;
    static UInt8 sHwIndex;

public:
    CEmergencySwdlDevCtrl();
    virtual ~CEmergencySwdlDevCtrl();
    virtual CHBVersion getVersion() const;
    virtual void startUpdate(UInt8 const& hwIndex, UInt8 const& hwVariant);
    virtual void onTimer(CHBTimerEvent const& event);
    virtual void processEvent(CASWDLEmergencySourceEvent const& event);
    virtual void onFinished();
    virtual void onProgress(SSwdlProgress const& progress);
    virtual void onMounted(bool success);
    virtual void onUnmounted(bool success);
    virtual void onOpened(UInt32 size);
    virtual void onRead(Int32 requestID, UInt32 count);
    virtual void onFileError(Int32 error, Int32 code, CSwdlString const& fileName);
    static CASWDLMetaInfo* getMetaInfo();
    static CSwdlString getSourcePath();
    static CSwdlString getDeviceName();
    static UInt8 getHwIndex();
    static CSwdlVector<UInt32> getBlockedIDs();
    static CSwdlString getUpdateType(CSwdlString const& image);

private:
    bool isFpgaInitNeeded();
    bool writeFpga(UInt32 address, UInt32 value);
    Int32 convertFlashError(Int32 error);
    void finish(Int32 error);
    CSwdlString getUpdateFileName();
    void skipFile(CSwdlString const& name, UInt32& position, CSwdlBuffer const& buffer);
    bool extractFile(CSwdlString const& name, CSwdlString const& target, UInt32& position, CSwdlBuffer const& buffer);
    bool extractUpdateFile();
    void extractFiles();
    bool setDefaultInfo();
    CSwdlString getPersistencePath(CSwdlString const& name);
    bool readText(char* pText, CSwdlString const& name);
    void readRegion();
    bool readFlag(bool& value, CSwdlString const& name);
    bool readNumber(UInt8& value, CSwdlString const& name, bool isText);
    bool readInfo();
    void openMetaInfo();
    CSwdlString getNextSubDir();
    bool matches(char const* pText, char const* pTag, UInt32 length);
    CSwdlString removeLeadingZeros(CSwdlString const& number);
    bool isRegionIgnored();
    CSwdlString getRegion();
    bool usesSubDirs();
    bool isReleaseList();
    bool saveInfo(UInt32 address);
    CSwdlString getVariant();
    bool isVariantIgnored();
    CSwdlString getFileName(CSwdlString const& image);
    bool hasFpgaImage();
    Int32 saveFile(CSwdlString const& path, UInt32 address);
    Int32 saveDirectory(CSwdlString const& path, UInt32 address);
    Int32 saveFiles(CSwdlString const& path, UInt32 address);
    void initFpga();
    void restartEfsDriver(bool automount);
    bool copyUpdateFile();
    void remountEfs();
    void updateFpga();
    void programFlash();
    bool eraseFpga();
    bool checkMetaInfoFile();
    bool checkMetaInfoChecksum();
    bool saveUpdateLines();
    void confirmEmergencyImages();
    void saveUpdateState();
    void finishScripts();
    bool updateNextImage();
    bool mountNextMedium();
    void continueAfterMetaInfoError(Int32 error);
    void checkNextSubDir();
    void startMount();
    void initImages();
    void useMetaInfo();
    bool isFiltered(CSwdlString const& section, CSwdlString const& tag, CSwdlString const& value);
    bool isRegionFiltered(CSwdlString const& mutex);
    bool isVariantFiltered(CSwdlString const& mutex);
    CSwdlString getReleasePath();
    void checkNextRelease();
    bool checkRegion();
    bool checkVariant();
    void parseMetaInfo();
    void getChecksums(THBVector<UInt32>& checksums);
    void verifyFlash();
    bool startScripts();
    void runScripts();
    bool readUpdateFile(CSwdlString const& path);
    void start();
    void startFpgaInit();
};

#endif
