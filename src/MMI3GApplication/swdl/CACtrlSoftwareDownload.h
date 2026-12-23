#ifndef CACTRLSOFTWAREDOWNLOAD_H
#define CACTRLSOFTWAREDOWNLOAD_H

#pragma interface

#include "CASWDLCurrentDevices.h"
#include "CHBTrace.h"

class CSwdlStream;

class CSwdlDownloadStub {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual int setDeviceDescription(const CSwdlStream &description, unsigned id);
    virtual void sendDeviceDescription(unsigned id);
    virtual int setDownloadControlError(unsigned id, int device, int error);
    virtual int setDownloadControl(const CSwdlString &name, unsigned id, int control, unsigned target);
    virtual void sendDownloadControl(unsigned id);
    virtual void slot9();
    virtual void slot10();
    virtual int setDownloadStatus(int status, unsigned id);
    virtual void sendDownloadStatus(unsigned id);
    virtual int setDownloadStatusError(unsigned id, int device, int error);
    virtual void slot14();
    virtual void slot15();
    virtual int setMetaInfo(const CSwdlString &value, unsigned id);
    virtual void sendMetaInfo(unsigned id);
    virtual int setMetaInfoError(unsigned id, int device, int error);
    virtual void unblockOpenFile();
    virtual void slot20();
    virtual int setOpenFileResult(unsigned id, int handle, int size);
    virtual int setOpenFileError(unsigned id, int device, int error);
    virtual void sendOpenFileProcessing(unsigned id);
    virtual void unblockOpenSystemFile();
    virtual void slot25();
    virtual int setOpenSystemFileResult(unsigned id, int handle, int size);
    virtual int setOpenSystemFileError(unsigned id, int device, int error);
    virtual void sendOpenSystemFileProcessing(unsigned id);
    virtual void slot29();
    virtual int setCloseFileResult(unsigned id, int isClosed);
    virtual int setCloseFileError(unsigned id, int device, int error);
    virtual void unblockGetBlock();
    virtual void slot33();
    virtual int setGetBlockResult(unsigned id, int position, const CSwdlCodeVector &data, int isFlagSet);
    virtual int setGetBlockError(unsigned id, int device, int error);
    virtual void sendGetBlockProcessing(unsigned id);
    virtual void unblockGetBlockEx();
    virtual void slot38();
    virtual int setGetBlockExResult(unsigned id, int position, int positionEx, const CSwdlCodeVector &data, int isFlagSet);
    virtual int setGetBlockExError(unsigned id, int device, int error);
    virtual void sendGetBlockExProcessing(unsigned id);
    virtual void slot42();
    virtual int setUserInfoError(unsigned id, int device, int error);
    virtual int setUserAcknowledge(int isAcknowledged, unsigned id);
    virtual void sendUserAcknowledge(unsigned id);
    virtual void slot46();
    virtual int setProgressBarError(unsigned id, int device, int error);
    virtual void slot48();
    virtual int setDownloadVersion(const int &version, unsigned id);
    virtual void sendDownloadVersion(unsigned id);
    virtual int setKeepAliveError(unsigned id, int device, int error);
    virtual void slot52();
    virtual int setFlashTimeoutResult(unsigned id, int result);
    virtual int setFlashTimeoutError(unsigned id, int device, int error);
    virtual void slot55();
    virtual int setErrorInfoError(unsigned id, int device, int error);
};

class CSwdlUnlockControl {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void triggerCriticalUnlock(int delay);
};

class CSwdlDeviceIds {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void setMode(int mode);
    virtual void reset();
    virtual int mmiAddress();
    virtual unsigned mmiId();
};

class IASWDLDownloadTimeouts;

class CSwdlDownloadTimers {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void setDownload(IASWDLDownloadTimeouts *download);
    virtual int isWaitingForReconnect(unsigned id);
    virtual int stopProcessing(unsigned id);
    virtual void startWaitForDevices();
    virtual void startWaitForDevice(unsigned id);
    virtual void startWaitForReboot(unsigned id);
    virtual void startDelaySendDownloadAvailable(unsigned id);
    virtual void startFlash(int timeout, unsigned id);
    virtual void startWaitForDevicesAfterUnlock(int isCritical);
    virtual void startWaitAfterSendDownloadMode();
    virtual void startKeepAlive(unsigned id);
    virtual void startOpenFile(unsigned id);
    virtual void startGetBlock(unsigned id);
    virtual void startWaitAfterStartApplication();
    virtual void slot16();
    virtual void startDeviceAborted(unsigned id);
    virtual void stopDeviceAborted(unsigned id);
    virtual void stopWaitDuringStartup(int isForced);
    virtual void stopContinueAfterError(unsigned id, int isForced);
    virtual void slot21();
    virtual void stopFileProcessing(unsigned id);
    virtual void stopKeepAlive(unsigned id, int isForced);
    virtual void stopWaitForDevices(int isForced);
    virtual void stopWait(unsigned id);
    virtual void stopWaitAfterSendDownloadMode(int isForced);
    virtual void slot27();
    virtual void stopWaitForDevice(unsigned id);
    virtual void stopFlash(unsigned id);
    virtual void stopDelaySendDownloadAvailable(unsigned id);
    virtual void stopWaitAfterStartApplication(int isForced);
    virtual void removeDeviceAborted(unsigned id);
};

class CSwdlDeviceStateMap {
public:
    int count() const { return m_count; }
    const CSwdlIntMapEntry &at(int i) const __asm__("FUN_0866cc5c");

private:
    int m_count;
    int m_data[6];
};

class CSwdlStateManager {
public:
    CSwdlStateManager();
    virtual ~CSwdlStateManager();
    int stateOf(unsigned id) const __asm__("FUN_086cd294");
    int state() const __asm__("FUN_086cc810");
    int isActive() __asm__("FUN_086cc900");
    int allReached(int state) const __asm__("FUN_086cc970");
    void setState(int state) __asm__("FUN_086cd0c4");
    void setFinalState(int state) __asm__("FUN_086cd17c");
    void continueUpdate() __asm__("FUN_086cc9fc");
    void setAborted(unsigned id) __asm__("FUN_086cccec");

    void setStateOf(int state, unsigned id) __asm__("FUN_086cd1fc");
    void setNormalMode(int state) __asm__("FUN_086cd044");
    CHBList<unsigned> idsInState(int state) const __asm__("FUN_086ccb78");

    CSwdlDeviceStateMap m_devices;
};

struct CSwdlDownloadModeRequest {
    CSwdlString m_name;
    unsigned m_hwInstance;
    int m_isSent;
    int m_isSkipped;
};

class CSwdlDownloadModeList {
public:
    CSwdlDownloadModeList();
    ~CSwdlDownloadModeList();
    CSwdlDownloadModeRequest *next() __asm__("FUN_086c7df4");
    void clear() __asm__("FUN_086c818c");

private:
    int m_0[14];
};

class CSwdlDevicePointerMap {
public:
    CSwdlDevicePointerMap();
    ~CSwdlDevicePointerMap();
    int count() const { return m_count; }
    int find(const unsigned &id) const __asm__("FUN_0866e474");
    CSwdlDevice *const &valueAt(int i) const __asm__("FUN_0866d8b8");
    void clear() __asm__("FUN_08670a5c");
    void remove(int first, int last) __asm__("FUN_08670158");

private:
    int m_count;
    int m_data[6];
};

struct CSwdlStartApplicationRequest {
    CSwdlString m_name;
    unsigned m_hwInstance;
    int m_isSent;
    int m_isPending;
    int m_isSkipped;
};

class CSwdlStartApplicationList {
public:
    CSwdlStartApplicationList();
    ~CSwdlStartApplicationList();
    CSwdlStartApplicationRequest *next() __asm__("FUN_086ca1ec");
    int hasPending() const __asm__("FUN_086ca308");
    int areAllStarted() const __asm__("FUN_086ca24c");
    CSwdlStartApplicationRequest *current() __asm__("FUN_086ca3f4");
    int hasFailed(const CSwdlString &name, unsigned hwInstance) const __asm__("FUN_086ca67c");
    CSwdlString pendingNames(const CSwdlString &separator) const __asm__("FUN_086ca460");
    void clear() __asm__("FUN_086caac0");
    void init(int isStarted, const CSwdlString &names) __asm__("FUN_086cad5c");

private:
    int m_0[17];
};

class CSwdlErrorFilter {
public:
    CSwdlErrorFilter();
    virtual ~CSwdlErrorFilter();
};

class CSwdlDownloadMonitor {
public:
    CSwdlDownloadMonitor(CSwdlDownloadStub *stub, CSwdlErrorFilter *filter);
    ~CSwdlDownloadMonitor();
    void start() __asm__("FUN_086c872c");
    void stop() __asm__("FUN_086c8790");
    void update(CSwdlDevice *device, int isForced) __asm__("FUN_086c97b0");
    void remove(CSwdlDevice *device) __asm__("FUN_086c960c");

private:
    int m_0[27];
};

class CSwdlLog {
public:
    CSwdlLog();
    virtual ~CSwdlLog();
    void close(const CSwdlString &device, unsigned char hwInstance) __asm__("FUN_086cb698");
    void flush() __asm__("FUN_086cb408");

private:
    int m_4[14];
};

class CSwdlStream {
public:
    CSwdlStream(int mode, int size);
    ~CSwdlStream();
    int write(const CSwdlCodeVector &data) __asm__("FUN_086e438c");
    void rewind() __asm__("FUN_086e413a");
    int read(unsigned char &value) __asm__("FUN_086e414c");
    int read(int &value) __asm__("FUN_086e41a4");
    int read(int maximumSize, CSwdlString &value) __asm__("FUN_086e41f8");
    void startWriting() __asm__("FUN_086e4280");
    int write(const CSwdlString &value) __asm__("FUN_086e4294");
    int write(unsigned char value) __asm__("FUN_086e42fc");
    int write(unsigned value) __asm__("FUN_086e4338");
    int size() const __asm__("FUN_086e4118");

private:
    int m_0[6];
};

class CSwdlDownloadDevice : public CSwdlDevice {
public:
    CSwdlDownloadDevice(const CSwdlString &name, int index, int id, int busId, int language, int blockSize,
                        unsigned char moduleCount);
    ~CSwdlDownloadDevice();
    int readModules(const CSwdlCodeVector &data) __asm__("FUN_086cbae0");
};

class IASWDLDownloadTimeouts {
public:
    IASWDLDownloadTimeouts();
    virtual ~IASWDLDownloadTimeouts();
};

class IASWDLDownloadStatus {
public:
    IASWDLDownloadStatus();
    virtual ~IASWDLDownloadStatus();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
};

class IASWDLDownloadExtended {
public:
    IASWDLDownloadExtended();
    virtual ~IASWDLDownloadExtended();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
};

class IASWDLDownloadProcessing {
public:
    IASWDLDownloadProcessing();
    virtual ~IASWDLDownloadProcessing();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
};

class IASWDLDownloadUnlock {
public:
    IASWDLDownloadUnlock();
    virtual ~IASWDLDownloadUnlock();
    virtual void slot2();
    virtual void slot3();
};

class CSwdlDownloadListener {
public:
    CSwdlDownloadListener(IASWDLDownloadExtended *download);
    virtual ~CSwdlDownloadListener();

private:
    int m_4[5];
};

class CACtrlSoftwareDownload : public IASWDLDownloadTimeouts,
                               public IASWDLDownloadStatus,
                               public IASWDLDownloadExtended,
                               public IASWDLDownloadProcessing,
                               public IASWDLDownloadUnlock,
                               public CSwdlStateManager {
public:
    CACtrlSoftwareDownload(CSwdlDownloadStub *stub, class CSwdlMmiControl *mmiControl, CSwdlDeviceIds *ids,
                           CSwdlDownloadTimers *timers);
    virtual ~CACtrlSoftwareDownload();
    virtual void processWaitForDevicesTimeout() __asm__("FUN_0866b268");
    virtual void processWaitDownloadDeviceTimeout(unsigned id);
    virtual void processWaitForDelaySendDownloadAvailable(unsigned id) __asm__("FUN_0866ae40");
    virtual void processKeepAliveTimeout(unsigned id) __asm__("FUN_0866ede8");
    virtual void processFlashTimeoutVoid(unsigned id) __asm__("FUN_0866ec04");
    virtual void processOpenProcessing(unsigned id) __asm__("FUN_0866abd4");
    virtual void processGetBlockProcessing(unsigned id) __asm__("FUN_0866ad10");
    virtual void processWaitForEachDeviceAfterStartAppTimeout();
    virtual void processTimerDeviceAborted(unsigned id) __asm__("FUN_08671830");
    virtual void processWaitDuringStartupAfterUnlock();
    virtual void processWaitForDelayContinueAfterCDError(unsigned id);
    virtual void processWaitForEachDeviceAfterSendDlModeTimeout() __asm__("FUN_0866949c");
    virtual void processWaitForRebootTimeout(unsigned id);
    virtual void slot15();
    virtual void startDownload() __asm__("FUN_0866c2f4");
    virtual void slot17();
    virtual void slot18();
    virtual void continueDownload(unsigned id) __asm__("FUN_086715e8");
    virtual void continueDownloadWithConnectedDevices() __asm__("FUN_0867146c");
    virtual void waitForDevicesNotReconnected() __asm__("FUN_0866a1d4");
    virtual void waitForDeadDevice(unsigned id) __asm__("FUN_0866a120");
    virtual void abortDownload(int reason, unsigned id) __asm__("FUN_0866e518");
    virtual void continueAfterErrorInfo(int isRetry, unsigned id) __asm__("FUN_08672b70");
    virtual void continueAfterCDError(int isRetry, unsigned id) __asm__("FUN_0866b09c");
    virtual void setErrorShown();
    virtual void sendUserAcknowledge(int isAcknowledged) __asm__("FUN_086697dc");
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void logDevices(int isStarted) __asm__("FUN_08669e80");
    virtual void requestEndDownload() __asm__("FUN_0866d53c");
    virtual void stop() __asm__("FUN_0866c564");
    virtual void start() __asm__("FUN_0866cae0");
    virtual void keepAliveProcessing(unsigned id) __asm__("FUN_0866a27c");
    virtual void processDeviceDescriptionGet(const CSwdlString &name, unsigned id) __asm__("FUN_0867059c");
    virtual void processDeviceDescriptionSet(const CSwdlString &name, int hwInstance, int busId, int language, int blockSize,
                                             int moduleCount, const CSwdlCodeVector &data, unsigned id)
        __asm__("FUN_086731b0");
    virtual void processDownloadStatusSetGet(const CSwdlString &name, int state, unsigned id) __asm__("FUN_08671f44");
    virtual void processDeviceReadyStateSet(const CSwdlString &name, int hwInstance, int state, int id)
        __asm__("FUN_08668f9c");
    virtual void processMetaInfoGet(const CSwdlString &device, const CSwdlString &module, int hardware,
                                    const CSwdlString &variant, const CSwdlString &key, unsigned id)
        __asm__("FUN_0866fbd4");
    virtual void processOpenFileStartResult(const CSwdlString &device, const CSwdlString &name, int mode,
                                            const CSwdlString &path, unsigned id) __asm__("FUN_0866bf34");
    virtual void processOpenSystemFileStartResult(const CSwdlString &device, const CSwdlString &file, int type,
                                                  int direction, unsigned id) __asm__("FUN_0866bb6c");
    virtual void processCloseFileStartResult(int handle, unsigned id) __asm__("FUN_0866f9fc");
    virtual void slot50();
    virtual void slot51();
    virtual void processUserInfoSet(int state, const CSwdlString &text, unsigned id) __asm__("FUN_0866b978");
    virtual void processProgressBarSet(int progress, unsigned id) __asm__("FUN_0866b898");
    virtual void processKeepAliveStart(unsigned id) __asm__("FUN_0866b7c4");
    virtual void processDownloadVersionGet(int version, unsigned id) __asm__("FUN_0866910c");
    virtual void processFlashTimeoutStartResult(int timeout, unsigned id) __asm__("FUN_0866f7c0");
    virtual void processErrorInfoSet(int error, unsigned id) __asm__("FUN_0866f42c");
    virtual void processErrorInfoGet();
    virtual void processOpenFinished(int handle) __asm__("FUN_0866b4f0");
    virtual void processOpenError(int handle) __asm__("FUN_0866f2bc");
    virtual void processGetBlockFinished(int handle) __asm__("FUN_0866eecc");
    virtual void processGetBlockError(int handle) __asm__("FUN_0866b418");

    CASWDLCurrentDevices *currentDevices() const __asm__("FUN_08669dac");
    void countProcessing(unsigned id) __asm__("FUN_08669214");
    int sendDownloadModeToNextDevice() __asm__("FUN_0866922c");
    unsigned updateMmiAsLastDevice(unsigned id, int isReset) __asm__("FUN_08669574");
    unsigned getDeviceID(const CSwdlString &name, unsigned hwInstance) __asm__("FUN_08669760");
    void announceAndTriggerCriticalUnlock() __asm__("FUN_08669970");
    void sendDownloadControlStartDownload(unsigned id) __asm__("FUN_08669a50");
    void sendGetBlockError(unsigned id, int error) __asm__("FUN_08669dc4");
    int errorCode(unsigned id, int isOpen) __asm__("FUN_08669f5c");
    void cleanupFileProcessing(unsigned id) __asm__("FUN_0866a398");
    void reopenFile(unsigned id) __asm__("FUN_0866a540");
    void logUserDecision(int isRetry, unsigned id) __asm__("FUN_0866a73c");
    void sendDownloadControlAborted(unsigned id) __asm__("FUN_0866a978");
    int sendDownloadControlAvailable(unsigned id, int isDelayAllowed) __asm__("FUN_0866aa70");
    void setFile(unsigned id, const CSwdlString &name, const CSwdlString &path) __asm__("FUN_0866af28");
    CSwdlStringVector exclusiveUpdateDevices() const __asm__("FUN_0866e0b0");
    int isBlockedByExclusiveUpdate(unsigned id) const __asm__("FUN_0866e1f8");
    int isDescriptionValid(const CSwdlCodeVector &data, int count) const __asm__("FUN_0866c80c");
    void processGetBlockStartResultCommon(int handle, int position, unsigned id) __asm__("FUN_0866fd20");
    CASWDLCurrentDevices *connectedDevices() const __asm__("FUN_0866c540");
    void setDescription(unsigned id, CSwdlDevice *device) __asm__("FUN_08670568");
    int setDeviceInfo(unsigned id, const CSwdlString &name, int hwInstance, int busId, int language, int blockSize,
                      int moduleCount, const CSwdlCodeVector &data) __asm__("FUN_08672f18");
    void removeDevice(unsigned id) __asm__("FUN_086701d0");
    void processNextDevice(unsigned id) __asm__("FUN_08670a98");
    void continueDownloadAfterUnexpectedUnlock(unsigned id) __asm__("FUN_08671050");
    void processDeviceFinishedDownload(CSwdlDevice *device, int state) __asm__("FUN_08671a3c");
    void processDeviceSetsDownloadState(CSwdlDevice *device, int isLate, const CSwdlString &name, int state, unsigned id)
        __asm__("FUN_08671cf4");
    CSwdlDevice *currentDescription(unsigned id) __asm__("FUN_0866e4b8");
    void sendDownloadStatus(unsigned id) __asm__("FUN_0866e93c");
    void reportDeadDevice(unsigned id) __asm__("FUN_0866e9f4");
    void stopFileProcessing(unsigned id) __asm__("FUN_0866a500");
    int checkForSucceededStartApplication() __asm__("FUN_0866cd44");
    void startApplicationForNextDevice() __asm__("FUN_0866cf70");
    void prepareStartingApplications() __asm__("FUN_0866d258");
    void finishDownload(int isStoppedByUser) __asm__("FUN_0866d3b0");
    void continueNaviDownloadAfterUnexpectedUnlock(unsigned id) __asm__("FUN_0866d5fc");
    void initAfterStartDownload() __asm__("FUN_0866c0f0");
    void startNaviDownload() __asm__("FUN_0866c1b4");
    void setDownloadActiveState(int isFinished) __asm__("FUN_08669714");
    int prepareDownload() __asm__("FUN_08669424");
    int isNormalMode() const __asm__("FUN_086690b8");
    void notifyStart() __asm__("FUN_0866ca08");
    int isFakeBoloVersion(const CSwdlDevice &device, int module) __asm__("FUN_0866cc94");
    void clearFile(unsigned id) __asm__("FUN_0866afd8");

private:
    int m_isRebootExpected;
    int m_isWaitExtended;
    int m_isStartupPending;
    int m_unexpectedUnlocks;
    CSwdlDevicePointerMap m_descriptions;
    CSwdlIntMap m_blockSizes;
    unsigned short m_processingCount;
    CSwdlDownloadStub *m_stub;
    CSwdlUnlockControl *m_unlockControl;
    CSwdlDeviceIds *m_ids;
    CASWDownloadCtrlDataContainer *m_container;
    CSwdlString m_acknowledgedDevice;
    int m_acknowledgedInstance;
    int m_isErrorShown;
    CSwdlStartApplicationList m_applications;
    CSwdlErrorFilter *m_errorFilter;
    CSwdlDownloadMonitor m_monitor;
    CSwdlDownloadModeList m_downloadModes;
    CSwdlString m_startedName;
    CSwdlString m_currentName;
    unsigned m_startedInstance;
    unsigned m_currentInstance;
    int m_isAbortedByUser;
    CSwdlString m_downloadPath;
    CSwdlString m_uploadPath;
    int m_1cc;
    int m_1d0;
    int m_isSecondError;
    CSwdlLog *m_log;
    CSwdlDownloadListener *m_ownListener;
    CSwdlDownloadListener *m_listener;
    CSwdlDownloadTimers *m_timers;
};

#endif
