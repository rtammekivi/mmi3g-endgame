#ifndef CASWDOWNLOADCTRLDATACONTAINER_H
#define CASWDOWNLOADCTRLDATACONTAINER_H

#pragma interface

#include "CASWDLUpdateResult.h"
#include "CSwdlLock.h"
#include "CSwdlStringVector.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CSwdlMmiControl {
public:
    virtual void slot0();
    virtual void slot1();
    virtual int region();
    virtual void slot3();
    virtual void slot4();
    virtual const CSwdlString &hardwareVersion() const;
    virtual void slot6();
    virtual const CSwdlString &variant() const;
    virtual int isBootloaderUpdateNeeded(const CSwdlString &device);
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual int isRegionIgnored() const;
    virtual void slot14();
    virtual void setBoloMode(int bolo, int restart);
    virtual void slot16();
    virtual void slot17();
    virtual long long time();
    virtual unsigned notificationInterval();
    virtual void notify(int event, unsigned device, const CSwdlString &text, int value);
};

int toDeviceInfoState(int state) __asm__("FUN_086c4ea0");
int combinedState(int a, int b) __asm__("FUN_086c4ff0");

struct CSwdlModuleStatus;

class CSwdlModule {
public:
    CSwdlModule(const CSwdlString &name, unsigned char hardware, int isInstalled, int isDirectory);
    ~CSwdlModule();
    CSwdlString name() const __asm__("FUN_08609e88");
    CSwdlString bootloaderPath() const __asm__("FUN_086744d0");
    CSwdlString applicationPath() const __asm__("FUN_086744f4");
    CSwdlModuleStatus status() const __asm__("FUN_086df4dc");
    void setStatus(const CSwdlModuleStatus &status) __asm__("FUN_086df45c");
    void refreshState() __asm__("FUN_086df3f0");
    unsigned char hardware() const { return m_hardware; }
    void setBootloaderPath(const CSwdlString &path) { m_bootloaderPath = path; }
    void setApplicationPath(const CSwdlString &path) { m_applicationPath = path; }
    void setState(int state) { m_state = state; }

    int m_0;
    CSwdlString m_name;
    unsigned char m_hardware;
    unsigned m_bootloader;
    unsigned m_application;
    unsigned m_targetBootloader;
    unsigned m_targetApplication;
    CSwdlString m_bootloaderPath;
    CSwdlString m_applicationPath;
    int m_isApplicationCurrent;
    int m_isBootloaderCurrent;
    int m_state;
    int m_isTargetKnown;
    int m_4c;
};

class CSwdlModuleVector {
public:
    CSwdlModuleVector(int capacity, int increment);
    ~CSwdlModuleVector();
    int count() const __asm__("FUN_0860eae8");
    const CSwdlModule &operator[](int i) const __asm__("FUN_08610208");
    CSwdlModule &operator[](int i) __asm__("FUN_08644e04");
    void append(const CSwdlModule &module) __asm__("FUN_0864840c");

private:
    int m_0[24];
};

struct CSwdlDeviceStatus;

class CSwdlStateSummary {
public:
    CSwdlStateSummary();
    ~CSwdlStateSummary();
    void add(int state) __asm__("FUN_086e32d8");
    int state() const __asm__("FUN_086e3330");

private:
    int m_0[3];
};

class CSwdlCodeVector {
public:
    CSwdlCodeVector(int capacity, int increment);
    ~CSwdlCodeVector();
    int count() const __asm__("FUN_0866c7fc");
    void append(const unsigned char &value) __asm__("FUN_0866e008");

private:
    int m_0[5];
};

class CSwdlDevice {
public:
    CSwdlDevice();
    CSwdlDevice(const CSwdlString &name, const CSwdlString &serialNumber, const CSwdlString &partNumber, int state,
                unsigned char type);
    CSwdlDevice(const CSwdlString &name, unsigned char index, int busId, int language, int a, int b,
                unsigned char type);
    virtual ~CSwdlDevice();
    CSwdlString name() const __asm__("FUN_08609eac");
    CSwdlString displayName() const __asm__("FUN_08659c30");
    unsigned char hardware() const { return m_index; }
    unsigned char index() const { return m_index; }
    int language() const { return m_language; }
    int targetLanguage() const { return m_targetLanguage; }
    int busId() const { return m_busId; }
    void setFlashing(int isFlashing) { m_c4 = isFlashing; }
    int deviceType() const { return m_deviceType; }
    int updateStatus() const { return m_updateState; }
    int isExcluded() const { return m_isExcluded; }
    int isFlagSet() const { return m_2c == 1; }
    const CSwdlModuleVector &modules() const { return m_modules; }
    int state() const { return m_state; }
    CSwdlDeviceStatus status() const __asm__("FUN_0865b8f4");
    int readApplicationVersion(CSwdlModule &module, int isInstalled, unsigned installed) __asm__("FUN_08659238");
    int readBootloaderVersion(CSwdlModule &module, int isInstalled, unsigned installed) __asm__("FUN_086595d8");
    void readVersions(CSwdlModule &module, int isInstalled, unsigned bootloader, unsigned application) __asm__("FUN_08659958");
    int isBootloaderCheckForced(const CSwdlModule &module) const __asm__("FUN_08659e5c");
    int isApplicationCheckForced(const CSwdlModule &module) const __asm__("FUN_0865a304");
    CSwdlString indexedKey(const CSwdlString &key, int i) const __asm__("FUN_0865a7ac");
    void updateCompatibilityInfoInternal(const CSwdlString &device, const CSwdlModule &module, int isApplication)
        __asm__("FUN_0865a7e4");
    void updateCompatibilityInfo(const CSwdlString &device, const CSwdlModule &module) __asm__("FUN_0865adf0");
    void updateState(int isRefreshed) __asm__("FUN_0865b250");
    void selectBootloader(CSwdlModule &module, int isApplicationSelected) __asm__("FUN_086599c8");
    int isInMetaInfo(const CSwdlModule &module, int isApplication) __asm__("FUN_08659a18");
    void retryFailed(CSwdlModule &module, int isApplication) __asm__("FUN_08659b18");
    void reset(const CSwdlStringVector &failed) __asm__("FUN_0865b2e8");
    void selectModules() __asm__("FUN_0865b43c");
    void readVersions() __asm__("FUN_0865b5b8");
    void setStatus(const CSwdlDeviceStatus &status) __asm__("FUN_0865b61c");
    int setInfo(unsigned id, int busId, int language, int blockSize, int moduleCount, const CSwdlCodeVector &data)
        __asm__("FUN_086cc1d0");
    int isDowngradeSelected() const __asm__("FUN_08659ca0");
    void addModule(const CSwdlModule &module) __asm__("FUN_0865ba3c");

    CSwdlString m_name;
    unsigned char m_index;
    int m_busId;
    int m_18;
    int m_updateState;
    int m_deviceType;
    int m_language;
    int m_targetLanguage;
    int m_2c;
    int m_30;
    unsigned char m_type;
    CSwdlCodeVector m_codes;
    CSwdlModuleVector m_modules;
    int m_state;
    int m_b0;
    int m_isExcluded;
    int m_isLanguageOutdated;
    int m_bc;
    unsigned short m_c0;
    int m_c4;
    CSwdlString m_serialNumber;
    CSwdlString m_partNumber;
};

struct CSwdlModuleStatus {
    CSwdlModuleStatus() __asm__("FUN_08657e50");

    CHBString m_name;
    int m_4;
    int m_8;
    int m_c;
    int m_10;
    int m_14;
};

struct CSwdlDeviceStatus {
    ~CSwdlDeviceStatus();

    CHBString m_name;
    CHBString m_displayName;
    int m_8;
    CHBList<CSwdlModuleStatus> m_modules;
    int m_state;
    int m_34;
};

template <> CHBList<CSwdlModuleStatus>::CHBList();
template <> CHBList<CSwdlModuleStatus>::~CHBList();
template <> const CSwdlModuleStatus &CHBList<CSwdlModuleStatus>::operator[](int i) const;
template <> void CHBList<CSwdlModuleStatus>::append(const CSwdlModuleStatus &value);
template <> CHBList<CSwdlDeviceStatus>::CHBList();
template <> CHBList<CSwdlDeviceStatus>::~CHBList();
template <> void CHBList<CSwdlDeviceStatus>::append(const CSwdlDeviceStatus &value);

class CSwdlDeviceVector {
public:
    CSwdlDeviceVector(void *mutex);
    int count() const __asm__("FUN_0860ead8");
    const CSwdlDevice &operator[](int i) const __asm__("FUN_0860fea4");
    CSwdlDevice &operator[](int i) __asm__("FUN_0860fea4");
    const CSwdlDevice &at(int i) const __asm__("FUN_08610820");
    int isIncomplete(int i, int isSelectedOnly, int isTarget) const __asm__("FUN_08658214");
    const CSwdlDevice &device(int i) const __asm__("FUN_086581fc");
    CSwdlDevice &device(int i) __asm__("FUN_08658398");
    void append(const CSwdlDevice &device) __asm__("FUN_0864883c");
    CSwdlDevice *findByBusId(int busId, const CSwdlString &name) __asm__("FUN_086583b0");
    CSwdlDevice *findByName(const CSwdlString &name, int index) __asm__("FUN_08658474");
    void appendVersion(CSwdlStringVector &lines, const CSwdlString &line, const CSwdlDevice &device) const __asm__("FUN_08658534");
    CSwdlString languageText(const CSwdlDevice &device) const __asm__("FUN_08657dcc");
    void writeVersions(CSwdlStringVector &lines) const __asm__("FUN_086585f8");
    CHBList<CSwdlDeviceStatus> status() const __asm__("FUN_086591a4");

private:
    void *m_vtable;
    CHBList<CSwdlDevice> m_devices;
    CSwdlMutex *m_mutex;
};

class CSwdlMetaInfo {
public:
    int isSet(const CSwdlString &key) const __asm__("FUN_086e19e4");
    bool hasKey(const CSwdlString &key) const __asm__("FUN_086e19e4");
    CSwdlString sectionName(const CSwdlString &section) const __asm__("FUN_086dfaa8");
    CSwdlString sectionName(int section) const __asm__("FUN_086dfb38");
    CSwdlString findApplicationVariant(const CSwdlString &device, const CSwdlModule &module, int flags) const __asm__("FUN_086e1760");
    CSwdlString findBootloaderVariant(const CSwdlString &device, const CSwdlModule &module, int flags) const __asm__("FUN_086e17e0");
    int hasVariant(const CSwdlString &device, const CSwdlString &module, int hardware, int language, const CSwdlString &variant) const
        __asm__("FUN_086dfcac");
    int findValue(const CSwdlString &device, const CSwdlString &module, int hardware, int language, const CSwdlString &variant,
                  const CSwdlString &key, CSwdlString &value) const __asm__("FUN_086e1a94");
    void sectionName(CSwdlString &section, const CSwdlString &device, const CSwdlString &module, int hardware, int language,
                     const CSwdlString &type) const __asm__("FUN_086df554");
    CSwdlString filePath(const CSwdlDevice &device, const CSwdlModule &module, int language, int isApplication, const CSwdlString &file) const
        __asm__("FUN_086e1860");
    int find(const CSwdlString &section) const __asm__("FUN_086dfdd0");
    int hasDigitalRight(const CSwdlString &right) const __asm__("FUN_086e0168");
    CSwdlString value(const CSwdlString &section, const CSwdlString &key) const __asm__("FUN_086e149c");
    CSwdlString value(int section, const CSwdlString &key) const __asm__("FUN_086e12cc");
    int findNext(const CSwdlString &device, const CSwdlString &module, int hardware, const CSwdlString &variant,
                 const CSwdlString &type) const __asm__("FUN_086dfe60");
    void rewind() const { m_cursor = 0; }
    void clear() const __asm__("FUN_086e056c");

private:
    int m_0[7];
    mutable int m_cursor;
};

struct CASWDLFileCopyInfo;

class CSwdlDeviceAccess {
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
    virtual void setSelectedFile(int file);
};

int copyResult(const CASWDLFileCopyInfo &info) __asm__("FUN_0865143e");
int combinedResult(int a, int b) __asm__("FUN_08655e38");

struct CASWDLErrorInfo {
    int m_0[3];
    CSwdlString m_device;
    int m_18[4];
    int m_error;
};

class CASWDLErrorInfoPtr {
public:
    int isValid() const __asm__("FUN_0865142e");
    CASWDLErrorInfo *operator->() const __asm__("FUN_08651548");
};

class CASWDLErrorInfoVector {
public:
    int count() const __asm__("FUN_08651880");
    const CASWDLErrorInfoPtr &operator[](int i) const __asm__("FUN_08652548");
};

class CASWDLFileCopyInfoContainer;
class CASWDLFileCopyManager;
struct CASWDLFileCopyInfo;

class CASWDLDependencyContainer {
public:
    void addInstalled(const CHBString &module, const CHBString &version) __asm__("FUN_0868b2f4");
    void addAvailable(const CHBString &module, const CHBString &version) __asm__("FUN_0868b3e0");
    void addInstalledRequirement(const CHBString &module, const CHBString &component, const CHBString &version)
        __asm__("FUN_0868be30");
    void addAvailableRequirement(const CHBString &module, const CHBString &component, const CHBString &version)
        __asm__("FUN_0868bf50");
    void clear() __asm__("FUN_0868bac4");
    void update() __asm__("FUN_0868c52c");
    int stateOf(const CASWDLFileCopyInfo &info, int state) const __asm__("FUN_0868a8e0");
    int stateOf(const CSwdlDevice &device, const CSwdlModule &module, int isTarget, int state) const __asm__("FUN_0868a9e8");
    int stateOf(const CSwdlDevice &device, const CSwdlModule &module, int state) const __asm__("FUN_0868ab04");
    int stateOf(const CSwdlDevice &device, int state) const __asm__("FUN_0868abb8");
};

class CASWDLDownloadState {
public:
    void notify(int event, const CSwdlString &device) __asm__("FUN_0868a0b8");
    int isStarted() const __asm__("FUN_08689f58");
    int isCancelled() const __asm__("FUN_0868a0fc");
    int isFinished() const __asm__("FUN_0868a084");
    int isSelected() const __asm__("FUN_08689f24");
    void setSelected(int isSelected) __asm__("FUN_08689fc4");
    void setCancelled(int isCancelled) __asm__("FUN_0868a1e4");
    void setFinished(int isFinished) __asm__("FUN_0868a04c");
    void setStarted(int isStarted) __asm__("FUN_08689fec");

private:
    int m_0[8];
};

class CSwdlContainerTimers {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void startMetaInfoRetry();
    virtual void slot4();
    virtual void startChecksum(int handle);
    virtual void stop();
    virtual void stopChecksum(int handle);
    virtual void startAfterRestart();
    virtual void slot9();
    virtual void startSvmFinished();
};

class CSwdlFileModes;

class CSwdlFileSystem {
public:
    virtual ~CSwdlFileSystem();
    virtual void slot2();
    virtual void slot3();
    virtual int open(int *handle, const char *path, const char *mode, unsigned id);
    virtual int read(char *buffer, int size, int count, int handle, unsigned id);
    virtual int seek(int handle, unsigned position, int whence);
    virtual int close(int handle);
    virtual int cancel(int handle);
    virtual void slot9();
    virtual CSwdlString root() const;
    virtual void reset(unsigned id);
};

class CSwdlLocalFileSystem : public CSwdlFileSystem {
public:
    void *operator new(unsigned size) throw() __asm__("FUN_0807e738");
    CSwdlLocalFileSystem(CSwdlFileModes *modes, int value);

private:
    int m_4[23];
};

struct CSwdlMuInfo {
    CSwdlMuInfo() __asm__("FUN_0867bbd8");

    char m_magic[11];
    char m_variant[5];
    char m_hwIndex[3];
    char m_region[20];
    unsigned char m_subDirIndex;
    int m_hwNumber;
    int m_isRegionIgnored;
    int m_isRestartRequired;
    unsigned char m_repeatCounter;
    unsigned m_checksum;
};

class CSwdlFlash {
public:
    CSwdlFlash();
    ~CSwdlFlash();
    int rawIo(int operation, int address, int size, void *data) __asm__("FUN_086ded08");

private:
    int m_0[2];
};

class CASWDLSvmHistory {
public:
    void *operator new(unsigned size) throw() __asm__("FUN_0807e738");
    CASWDLSvmHistory();
    void add(const CSwdlString &version) __asm__("FUN_086c6530");
    int set(const CSwdlString &version) __asm__("FUN_086c6820");
    void save() __asm__("FUN_086c64e4");
    int state() const __asm__("FUN_086c579c");
    int isUpdating() const __asm__("FUN_086c5c70");
    void setUpdated(unsigned id) __asm__("FUN_086c6cf0");
    int finish() __asm__("FUN_086c6eb8");

private:
    int m_0[31];
};

class CSwdlFileModes {
public:
    void setMode(int mode, unsigned id) __asm__("FUN_086cd6b4");
    unsigned idOf(int handle) const __asm__("FUN_086cd604");
    int clientHandleOf(int handle) const __asm__("FUN_086cd664");
    void setClientHandle(int handle, int clientHandle) __asm__("FUN_086cd6fc");
    void removeHandle(int handle) __asm__("FUN_086cd7cc");
    void remove(unsigned id) __asm__("FUN_086cd744");

private:
    int m_0[18];
};

class CSwdlContainerBase {
public:
    virtual void slot0();

private:
    char m_4[0xa4];
};

class CASWDownloadCtrlDataContainer : public CSwdlContainerBase, public CASWDLDownloadState {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual unsigned char moduleCount(signed char device) __asm__("FUN_0867f0e0");
    virtual void selectModule(unsigned char module);
    virtual int selectedModule();
    virtual CSwdlString moduleName(signed char module, int device) __asm__("FUN_0867f030");
    virtual unsigned char moduleHardware(signed char module, int device) __asm__("FUN_0867ef8c");
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual int moduleState(signed char module, int device);
    virtual unsigned installedVersion();
    virtual unsigned installedTargetVersion() __asm__("FUN_0867eeb8");
    virtual int installedState();
    virtual unsigned availableVersion();
    virtual unsigned availableTargetVersion() __asm__("FUN_0867ede4");
    virtual int availableState() __asm__("FUN_0867e6b4");
    virtual int isNoExclusiveBoloUpdate(const CSwdlString &module) __asm__("FUN_0867e788");
    static CASWDownloadCtrlDataContainer *instance() __asm__("FUN_08681224");
    int phase() const __asm__("FUN_08674a6c");
    int updatePhase(int device) const __asm__("FUN_0867e054");
    int isBoloMode() const __asm__("FUN_0867c7d0");
    CSwdlMmiControl *mmiControl() const __asm__("FUN_08677100");
    const CSwdlMetaInfo *metaInfo() const __asm__("FUN_08677a48");
    CASWDLFileCopyInfoContainer *fileCopyInfos() const __asm__("FUN_08676dbc");
    CASWDLDependencyContainer *dependencies() const __asm__("FUN_08676e40");
    void updateCompatibilityInfo() __asm__("FUN_0867f168");
    int bootDevice() const __asm__("FUN_0867b77c");
    int metaInfoCrc() const __asm__("FUN_08676a8c");
    void setError(const CSwdlString &device, int error, const CSwdlString &detail, int extra) __asm__("FUN_08688f70");
    CSwdlStringVector failedDevices() const __asm__("FUN_086807d4");
    CSwdlString finalizePath() const __asm__("FUN_0867516c");
    int isDowngradeAllowed() const __asm__("FUN_0867bf0c");
    CSwdlString mediumPath() const __asm__("FUN_086750d8");
    CSwdlString timeString() const __asm__("FUN_08676ae8");
    const CSwdlDeviceVector &devices() const __asm__("FUN_08676c88");
    CSwdlDeviceVector &deviceTable() const __asm__("FUN_08676c88");
    int continueOpen(unsigned device, int value) __asm__("FUN_0867919c");
    CASWDLFileCopyManager *fileCopyManager() const __asm__("FUN_08676d34");
    int selectedDevice() const __asm__("FUN_08675604");
    void selectDevice(unsigned char device) __asm__("FUN_086755a4");
    int isStarted() const __asm__("FUN_0867bf88");
    int toggleSelection(int mode) __asm__("FUN_0867e494");
    void setSummaryDeviceIndex(unsigned char index) __asm__("FUN_086768d4");
    void setSummaryDevice(const CSwdlString &device) __asm__("FUN_086766e0");
    void setSummaryDeviceNumber(int number) __asm__("FUN_0867674c");
    CSwdlString summaryDevice() const __asm__("FUN_08676808");
    int summaryDeviceNumber() const __asm__("FUN_086767ac");
    void setFileType(const CSwdlString &type) __asm__("FUN_086754c8");
    void setFileIndex(int index) __asm__("FUN_08675468");
    CSwdlString fileType() const __asm__("FUN_08675534");
    int isSkipped(const CSwdlString &device, int number) const __asm__("FUN_0867d88c");
    const CASWDLErrorInfoVector &errors() const __asm__("FUN_08688164");
    CASWDLUpdateResultVector &updateResults() const __asm__("FUN_08677f14");
    CSwdlDeviceAccess &deviceAccess() { return m_deviceAccess; }
    CSwdlString preConditionFile() const __asm__("FUN_08686b78");
    CSwdlString conditionFile(const CSwdlString &name) const __asm__("FUN_0868685c");
    int updateMode() const __asm__("FUN_08676878");
    int addExpectedDevice(const CSwdlString &name) __asm__("FUN_0868076c");
    CASWDLDownloadState &downloadState() { return *this; }
    void logEvent(const CSwdlString &device, int event, const CSwdlString &detail, int extra) __asm__("FUN_08688ea0");
    void setDevicesLogged(int isLogged) __asm__("FUN_08676374");
    int maximumDevices() const __asm__("FUN_086780dc");
    void clearDevicesLogged() __asm__("FUN_08676430");
    int areDevicesLogged() const __asm__("FUN_086763d4");
    unsigned newMmiId(int isLast) __asm__("FUN_0867f928");
    void setDeviceReady(const CSwdlString &device) __asm__("FUN_086804a8");
    void setDeviceNotReady(const CSwdlString &device) __asm__("FUN_08680c08");
    void resetDevicesWithRestingError() __asm__("FUN_0867fe0c");
    void restartKeepAlive(unsigned id) __asm__("FUN_086777a8");
    void closeFile(unsigned id) __asm__("FUN_086796fc");
    int openFile(unsigned id, const CSwdlString &path, int isRetry) __asm__("FUN_086792fc");
    int openSystemFile(unsigned id, const CSwdlString &name, const CSwdlString &path, int type, int isUpload)
        __asm__("FUN_0867dbf0");
    int isDelayRequired(const CSwdlString &device) __asm__("FUN_08677ac0");
    int checkMissing(int isFinished, const CSwdlString &missing) __asm__("FUN_0867fb5c");
    void reportMissing() __asm__("FUN_08677660");
    int fileSize(unsigned id, int handle, int &size) const __asm__("FUN_08679014");
    int readBlock(unsigned id, int handle, char *buffer, int maximumSize, unsigned position, unsigned size) __asm__("FUN_08678810");
    void setStartedApplications(const CSwdlString &names) __asm__("FUN_0867c9a8");
    void saveStartedApplications() __asm__("FUN_08677518");
    int isWaitRequired() const __asm__("FUN_08677f84");
    void discardUpdate() __asm__("FUN_08677474");
    void setAborted(unsigned id) __asm__("FUN_0867732c");
    void setFlashTimeout(int timeout, unsigned id) __asm__("FUN_0867c8c0");
    void setDeviceLost(unsigned id) __asm__("FUN_08677704");
    void setLastError(int error) __asm__("FUN_08676934");
    int updateDevice(int isFinished, CSwdlDevice *device) __asm__("FUN_08682680");
    int checkNecessaryDevices(int isUnlocked, const CSwdlString &name, unsigned instance) __asm__("FUN_0867fee8");
    void setDeviceFinished(unsigned id) __asm__("FUN_08677900");
    int isEndRequested() const __asm__("FUN_08676508");
    void setOneDisconnectedDeviceToError() __asm__("FUN_0867f5a0");
    void setAllDevicesReady() __asm__("FUN_086775bc");
    void closeFiles() __asm__("FUN_086798e8");
    void clearErrors() __asm__("FUN_08681790");
    void setErrorsLogged(int isLogged) __asm__("FUN_086764a8");
    class CASWDLSummaryContainer *summary() const __asm__("FUN_08677e98");
    void setPhase(int phase, int isNotified) __asm__("FUN_0867784c");
    bool isMmiRebootRequired() const __asm__("FUN_08677c24");
    void prepareMmiReboot() __asm__("FUN_08674518");
    void dumpDeviceTable() __asm__("FUN_0867f7d0");
    void notifyFinished() __asm__("FUN_086779a4");
    void initRepeatCounter() __asm__("FUN_0867d184");
    void resetDeviceId() __asm__("FUN_0867f4dc");
    void saveState() __asm__("FUN_086773d0");
    int isMonitorDisabled() const __asm__("FUN_08674b20");
    void setBlockProcessing(unsigned id, unsigned instance) __asm__("FUN_08678788");
    CSwdlString errorDevices() const __asm__("FUN_0867f684");
    void updateDeviceTable(int isLanguageSelected) __asm__("FUN_0867f388");
    void adjustUpdateInfo() __asm__("FUN_0867f2e0");
    unsigned bootloaderVersion(signed char device, signed char module) __asm__("FUN_0867eca8");
    unsigned applicationVersion(signed char device, signed char module) __asm__("FUN_0867eb7c");
    int moduleResult(int module, int device) const __asm__("FUN_0867e244");
    void shortSummary(char &complete, char &failed, char &incomplete) const __asm__("FUN_0867e170");
    int moduleIndex(const CSwdlDevice &device, const CSwdlString &name) const __asm__("FUN_0867db28");
    void prepareVirtualCd() __asm__("FUN_0867d768");
    void setRestartVirtualCd() __asm__("FUN_08676ec8");
    void deleteVirtualCdFlag() __asm__("FUN_0867d6cc");
    int saveCounter(const CSwdlString &path, int value) __asm__("FUN_0867d040");
    CSwdlString repeatCounterPath() const __asm__("FUN_08674864");
    CSwdlString restartPath() const __asm__("FUN_086747fc");
    void unmountMedium() __asm__("FUN_08687b50");
    CSwdlString path(int type) const __asm__("FUN_0867cd88");
    int saveValue(int value, const CSwdlString &name, int isRaw) __asm__("FUN_0867c4c4");
    int saveValue(unsigned char value, const CSwdlString &name, int isRaw) __asm__("FUN_0867c3a4");
    signed char maxMediumNumber() const __asm__("FUN_0867b7f8");
    int assemblyId() const __asm__("FUN_0867b8d0");
    signed char mediumNumber() const __asm__("FUN_0867b9a8");
    int isRepeatedUpdate() const __asm__("FUN_08674ce0");
    void removeFile(const CSwdlString &path) __asm__("FUN_08674d88");
    CSwdlString virtualCdPath() const __asm__("FUN_08674794");
    CSwdlString serverPath() const __asm__("FUN_086748cc");
    CSwdlString autoStartPath() const __asm__("FUN_08674b94");
    void startAfterRestart() __asm__("FUN_0867d400");
    void incrementRepeatCounter() __asm__("FUN_0867d2c4");
    int hasFpgaDriver() const __asm__("FUN_0867c0b4");
    int saveString(const char *text, const CSwdlString &name) __asm__("FUN_0867c270");
    int saveMuInfo() __asm__("FUN_0867c5e4");
    int retryStoppedUpdate(int isRetryAllowed) __asm__("FUN_0867af20");
    int openFileSystem() __asm__("FUN_08679930");
    int isVersionInRange(const CSwdlString &range) __asm__("FUN_08675664");
    CSwdlString region() const __asm__("FUN_086771ac");
    int languageOf(const CSwdlString &name) const __asm__("FUN_08675b0c");
    void selectApplication(int selection) __asm__("FUN_0867e40c");
    void selectBootloader(int selection) __asm__("FUN_0867e384");
    void refreshSelection() __asm__("FUN_0867e30c");
    void notifyFile(int event, int handle) __asm__("FUN_086746ec");
    int startChecksum(int handle) __asm__("FUN_0867a2c8");
    int continueChecksum(int handle) __asm__("FUN_0867a4f4");
    void checkChecksum(int handle) __asm__("FUN_0867a974");
    void processFileError(int error, int handle, int code, const CSwdlString &text) __asm__("FUN_0867b180");
    void readFile(int size, int handle) __asm__("FUN_0867b4dc");
    unsigned char mediumDirectoryNumber() const __asm__("FUN_08676fd4");
    void updateSvmHistory(unsigned id) __asm__("FUN_08675fb4");
    int checkMetaInfoChecksum() __asm__("FUN_08679a80");
    void readFromStream(unsigned id, int handle) __asm__("FUN_08678260");
    int readMuInfo(int address, CSwdlMuInfo &info) const __asm__("FUN_0867bc3c");
    int writeMuInfo(int address) __asm__("FUN_0867bcb8");
    void retryMedium() __asm__("FUN_0867b074");
    int hasRestartFile() const __asm__("FUN_08674bfc");
    int readMetaInfo() __asm__("FUN_08679fa4");
    void rejectMedium() __asm__("FUN_0867ad98");
    CSwdlString release() const __asm__("FUN_08677de4");
    void notifyStarted(int isCopying) __asm__("FUN_08677ff4");
    void deleteCache() __asm__("FUN_086781a4");
    int isTransparentDecompression() const __asm__("FUN_08677d04");
    class CSwdlDeviceIds *deviceIds() const __asm__("FUN_0867706c");
    class CASWDLCurrentDevices *currentDevices() const __asm__("FUN_08678118");
    void saveSvmVersion(const CSwdlString &version) __asm__("FUN_08674668");
    int setSvmVersion(const CSwdlString &version) __asm__("FUN_0867603c");
    int svmState() __asm__("FUN_08676158");
    CSwdlString withoutLeadingZeros(const CSwdlString &number) const __asm__("FUN_08674934");
    static int isEqualIgnoringCase(const char *a, const char *b, unsigned size) __asm__("FUN_08674e08");
    void skipLine(unsigned &position, unsigned size, const char *text) const __asm__("FUN_08674e60");
    CSwdlString endTimeString() const __asm__("FUN_08676bb8");
    const CSwdlStringVector &lameClients() const { return m_lameClients; }

private:
    CSwdlDeviceAccess m_deviceAccess;
    signed char m_currentModule;
    int m_d0[2];
    CSwdlFileModes m_fileModes;
    int m_hasMoreMedia;
    int m_124;
    int m_128;
    int m_12c[2];
    CSwdlFileSystem *m_fileSystem;
    int m_138[7];
    int m_fileSystemType;
    int m_158;
    unsigned m_metaInfoCrc;
    int m_160[9];
    signed char m_currentDevice;
    int m_188[30];
    CSwdlString m_metaInfoPath;
    unsigned short m_signatureStart;
    unsigned m_signatureSize;
    int m_214[25];
    CSwdlString m_mediumDirectory;
    unsigned char m_mediumRetries;
    int m_288[3];
    int m_isVirtualCdActive;
    CSwdlString m_repeatCount;
    int m_2a4[2];
    CSwdlDeviceVector *m_deviceTable;
    int m_2b0[5];
    CASWDLSvmHistory *m_svmHistory;
    int m_2c8[5];
    CSwdlString m_path1;
    CSwdlString m_path2;
    CSwdlString m_path4;
    int m_300[13];
    CSwdlContainerTimers *m_timers;
    int m_338[16];
    CSwdlStringVector m_lameClients;
    CSwdlStringVector m_skippedDevices;
    int m_3b0[5];
    CSwdlMuInfo m_muInfo;
    int m_400[3];
    int m_isReadStopped;
    int m_410[13];
    int m_isShuttingDown;
};

extern CSwdlMutex containerMutex __asm__("d_09ce3c30");
extern CSwdlMmiControl *mmiControl __asm__("d_09a38460");
extern const CSwdlMetaInfo *metaInfo __asm__("d_09a38468");
extern CASWDownloadCtrlDataContainer *dataContainer __asm__("d_09a394e4");

#endif
