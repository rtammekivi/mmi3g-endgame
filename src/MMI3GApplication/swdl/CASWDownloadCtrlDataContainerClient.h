#ifndef CASWDOWNLOADCTRLDATACONTAINERCLIENT_H
#define CASWDOWNLOADCTRLDATACONTAINERCLIENT_H

#include "CASWDLVersion.h"
#include "CSwdlFileLineList.h"
#include "CSwdlTypes.h"

struct CSwdlDeviceInfo;
class CSwdlDeviceNameList;
class CASWDLDownloadControl;
class CASWDLDeviceTable;

class CSwdlVersionList {
public:
    ~CSwdlVersionList();
    int indexOf(const unsigned &version) const __asm__("FUN_0860ec34");

private:
    int m_0[5];
};

struct CASWDLModuleInfo {
    CASWDLModuleInfo(const CASWDLModuleInfo &info);
    ~CASWDLModuleInfo();
    CSwdlString name() const __asm__("FUN_08609e88");
    int instance() const { return m_instance; }
    int bootloaderVersion() const { return m_bootloaderVersion; }
    int applicationVersion() const { return m_applicationVersion; }

    CSwdlString m_name;
    int m_c;
    unsigned char m_instance;
    int m_bootloaderVersion;
    int m_applicationVersion;
    int m_1c[8];
    int m_isUnchanged;
    int m_type;
    int m_44[3];
};

class CASWDLModuleInfoList {
public:
    int count() const __asm__("FUN_0860eae8");
    CASWDLModuleInfo &at(int i) __asm__("FUN_08610208");

private:
    int m_0[14];
};

const char *languageName(int language) __asm__("FUN_086df084");

class CASWDLDeviceEntry {
public:
    CSwdlString displayName() const __asm__("FUN_08659c30");
    CSwdlString name() const __asm__("FUN_08609eac");
    void setInfo(const CSwdlDeviceInfo &info) __asm__("FUN_0865b61c");
    CSwdlDeviceInfo info() const __asm__("FUN_0865b8f4");
    void selectApplication(unsigned char module, int selection) __asm__("FUN_0865b230");
    void selectBootloader(unsigned char module, int selection) __asm__("FUN_0865b20c");
    void setSelected(int selected) __asm__("FUN_0865b250");
    CASWDLModuleInfoList &modules() { return m_modules; }
    const unsigned char &moduleCount() const { return m_moduleCount; }
    unsigned instance() const { return m_instance; }
    int state() const { return m_state; }
    int taskId() const { return m_taskId; }
    int language() const { return m_language; }
    void setRelease(int release)
    {
        m_release = release;
        m_releaseValid = 1;
    }

private:
    CSwdlString m_name;
    int m_c;
    unsigned char m_instance;
    int m_taskId;
    int m_18[3];
    int m_language;
    int m_release;
    int m_2c[2];
    unsigned char m_moduleCount;
    int m_38[5];
    CASWDLModuleInfoList m_modules;
    int m_84[10];
    int m_state;
    int m_releaseValid;
};

class CASWDLDeviceTable {
public:
    CASWDLDeviceEntry *find(const CSwdlString &name, int instance) __asm__("FUN_08658474");
    int count() const __asm__("FUN_0860ead8");
    CSwdlDeviceNameList deviceNames() const __asm__("FUN_086591a4");
    void exportLines(CSwdlFileLineList &lines, const CSwdlStringList &update) __asm__("FUN_086585f8");
    CASWDLDeviceEntry &at(int i) __asm__("FUN_0860fea4");
    CASWDLDeviceEntry &operator[](int i) const __asm__("FUN_08610820");
};

struct CASWDLModuleEntry {
    int m_0;
    CHBString m_device;
    CHBString m_module;
    unsigned char m_instance;
    int m_10[2];
    CHBString m_target;
    CHBString m_current;
    int m_20[73];
    int m_version;
    int m_148[25];
    int m_state;
};

class CASWDLModuleTable {
public:
    int count() const __asm__("FUN_0860ebe4");
    const CASWDLModuleEntry &at(int i) const __asm__("FUN_086107b4");
};

struct CASWDLMetaInfoData {
    int m_0[6];
    CASWDLModuleTable *m_modules;
    int m_1c[5];
    int m_isStarted;
};

class CSwdlDomainList;

class CASWDLMetaInfo {
public:
    void setSelectedDevices(const CSwdlStringList &lines) __asm__("FUN_08644590");
    void exportLines(CSwdlFileLineList &lines, const CSwdlStringList &update) __asm__("FUN_086479b0");
    int start() __asm__("FUN_08649384");
    void setPrepared(int prepared) __asm__("FUN_0864a6a8");
    int checkFreeSpace(const CHBString &path, unsigned long long &needed, unsigned long long &available,
                       unsigned long long &size) __asm__("FUN_086438a8");
    unsigned fileVersion(const CHBString &file, int persistent, const CHBString &path) __asm__("FUN_0864103c");
    void clearCopyState() __asm__("FUN_08646c9c");
    void setChecked(const CHBString &domain, const CSwdlStringList &packets, const CSwdlIntList &results, int valid)
        __asm__("FUN_086465b4");
    int isPrepareNecessary(const CHBString &packet) __asm__("FUN_08644160");
    void setUnavailable(const CHBString &domain, int reason) __asm__("FUN_08644b18");
    const CSwdlDomainList &domains(int) __asm__("FUN_0864a828");
    int isPacketUsed(const CHBString &packet) __asm__("FUN_086440d4");
    CASWDLModuleTable *modules() { return m_data.m_modules; }
    int isStarted() const { return m_data.m_isStarted; }

private:
    int m_0[16];
    CASWDLMetaInfoData m_data;
};

class CASWDLIniFile {
public:
    CSwdlString value(const CSwdlString &section, const CSwdlString &key) __asm__("FUN_086e149c");
    int hasKey(const CSwdlString &key) __asm__("FUN_086e19e4");
};

class CASWDLVersionTable {
public:
    void setVersion(const CHBString &name, const CASWDLVersion &version) __asm__("FUN_0868b498");
    void clear() __asm__("FUN_0868bac4");
};

class CASWDLDownloadControl {
public:
    void reset(int mode) __asm__("FUN_0868a1e4");
    void cancel(int mode) __asm__("FUN_08689f8c");
    void setState(int state, const CSwdlString &text) __asm__("FUN_0868a0b8");

private:
    int m_0[8];
};

class CSwdlVariant {
public:
    virtual void v0();
    virtual void v1();
    virtual unsigned region();
    virtual void setRegion(int region);
    virtual void v4();
    virtual const CSwdlString &name();
    virtual void setHardwareIndex(const CSwdlString &index);
    virtual void v7();
    virtual void setVariant(const CSwdlString &variant);
    virtual const CSwdlDeviceName &deviceName();
    virtual void setDeviceName(const CSwdlString &name);
    virtual void v11();
    virtual void v12();
    virtual int isUnrestricted();
    virtual void v14();
    virtual void reboot(int, int);
    virtual void v16();
    virtual void setUserSwdlActive(int active);
    virtual void v18();
    virtual void v19();
    virtual void reportProgress(int id, int address, const CSwdlString &text, int);
};

class CASWDLTaskTable {
public:
    virtual void v0();
    virtual void v1();
    virtual void setTimeoutFactor(int factor);
    virtual void resume();
    virtual void v4();
    virtual int invalidTask();
};

class CASWDLDirectoryEntry {
public:
    int versions(int &hardware, int &current, int &target, int flags) __asm__("FUN_08655b7c");
};

class CASWDLDirectory {
public:
    CASWDLDirectoryEntry *find(const CSwdlString &device, const CSwdlString &module, int instance,
                               bool application) __asm__("FUN_08656670");
    int isAnyVersionWrong() __asm__("FUN_08656500");
    void setLines(const CSwdlStringList &lines) __asm__("FUN_08657668");
    void prepareDevice(CASWDLDownloadControl *control, CASWDLDeviceTable *devices, const CSwdlString &name, int flags)
        __asm__("FUN_08656d1c");
};

class CASWDLDownloadQueue {
public:
    int count() __asm__("FUN_0865c664");
    int current(int i) __asm__("FUN_0865ce18");
    CSwdlString deviceName(int i) __asm__("FUN_0865cbd8");
    int deviceInstance(int i) __asm__("FUN_0865cb88");
    int state(int file) __asm__("FUN_08661998");
    CSwdlString moduleName(int file) __asm__("FUN_0865fc6c");
    CSwdlString fileName(int file) __asm__("FUN_0865fbe4");
    int progress(int file) __asm__("FUN_0866182c");
    void position(int file, int &device, int &module) __asm__("FUN_0865f740");
    unsigned char deviceProgress(int file) __asm__("FUN_0866148c");
    int errorText(int file, CSwdlString &text) __asm__("FUN_08661afc");
    CSwdlString displayName(int file) __asm__("FUN_08661548");
    int errorOfTarget(int address) __asm__("FUN_08660620");
    int retryCount(int address) __asm__("FUN_0865f2fc");
    CSwdlString retryText(int address) __asm__("FUN_0865f978");
    int remainingTime(int file) __asm__("FUN_0865f358");
    CSwdlString targetName(int address) __asm__("FUN_08661298");
};

class CASWDownloadCtrlDataContainerBase {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual int moduleCount(signed char device);
    virtual void v7();
    virtual void v8();
    virtual CSwdlString moduleName(signed char module, signed char device);
    virtual unsigned char moduleInstance(signed char module, signed char device);

private:
    int m_4[41];
};

class CASWDownloadCtrlDataContainer : public CASWDownloadCtrlDataContainerBase, public CASWDLDownloadControl {
public:
    static CASWDownloadCtrlDataContainer *instance() __asm__("FUN_08681224");
    CASWDLDownloadQueue *downloadQueue() __asm__("FUN_08678118");
    const CSwdlIntList &waitingDevices() __asm__("FUN_08674aa8");
    const CSwdlIntList &invalidDevices() __asm__("FUN_08674ae4");
    void setPhase(int phase) __asm__("FUN_0867bb98");
    void selectRelease(int selected) __asm__("FUN_0867f464");
    int selectedRelease() __asm__("FUN_0867532c");
    void continueDownload() __asm__("FUN_08681544");
    CSwdlFileLineList boloDevices() __asm__("FUN_086807d4");
    CSwdlString abortReason(int) __asm__("FUN_086893d4");
    void logAbort(int userSwdl, int id, int isMissing) __asm__("FUN_086880a0");
    void writeLog() __asm__("FUN_08688e38");
    void closeLog() __asm__("FUN_08686fc4");
    void removeOldLogs() __asm__("FUN_08687904");
    unsigned insertedMediumId() __asm__("FUN_0867b8d0");
    int insertedMediumNumber() __asm__("FUN_0867b9a8");
    CSwdlString mediumPath() __asm__("FUN_086750d8");
    void setAssemblyId(unsigned id) __asm__("FUN_0867ba84");
    void setReleaseName(const CSwdlString &name) __asm__("FUN_0867bb4c");
    void setUserSwdlRunning(int running) __asm__("FUN_0867becc");
    int isDownloadStarted() __asm__("FUN_086752b0");
    CASWDLDirectory *directory() __asm__("FUN_08677e98");
    bool startReadMetaInfo() __asm__("FUN_08679fa4");
    CASWDLIniFile *metaInfoFile() __asm__("FUN_08677a48");
    void setLastError(const CSwdlString &text) __asm__("FUN_08674668");
    int saveCurrentConfiguration(const int &medium) __asm__("FUN_0867603c");
    int connectedDisplayUnits() __asm__("FUN_0867cbe8");
    int setWaitingDevice(const CSwdlString &name) __asm__("FUN_0868076c");
    int releaseIndex(const CSwdlString &name) __asm__("FUN_08675b0c");
    int isBoloModeActive() __asm__("FUN_0867c7d0");
    int hasDvdDriver() __asm__("FUN_0867c0b4");
    void setDisplayUnitVersion(int version, int unit) __asm__("FUN_0867cf24");
    void setDisplayUnitIndex(const CSwdlString &index, int unit) __asm__("FUN_0867cc88");
    void setDisplayUnitHardware(unsigned char hardware, int unit) __asm__("FUN_0867cc24");
    void setDisplayUnitSize(int large, int unit) __asm__("FUN_0867ce30");
    void setIocBoloVersion(int version) __asm__("FUN_0867ca30");
    void setIocVersion(int version) __asm__("FUN_0867caac");
    int downloadMode() __asm__("FUN_08674a6c");
    int isUserSwdl() __asm__("FUN_0867bf0c");
    int isDeviceInfoRequested() __asm__("FUN_0867c848");
    void setDeviceInfoState(int state) __asm__("FUN_086808a0");
    const CSwdlString &logPath() __asm__("FUN_0868659c");
    void setLogPath(const CSwdlString &path) __asm__("FUN_086865d4");
    void setLogEntry(unsigned entry) __asm__("FUN_0868661c");
    void selectLog(const CSwdlString &number, int user) __asm__("FUN_08687f6c");
    void readLogInfo(const CSwdlString &number, CSwdlString &name, int &type, CSwdlString &date, int service)
        __asm__("FUN_08687cc8");
    CSwdlString logFile() __asm__("FUN_08686a60");
    CASWDLTaskTable *tasks() __asm__("FUN_0867706c");
    unsigned char connectionState() __asm__("FUN_08676fd4");
    unsigned char networkState() __asm__("FUN_08676318");
    void diagnosisState(unsigned char *active, unsigned char *session, unsigned char *locked) __asm__("FUN_086812ac");
    void confirmReboot() __asm__("FUN_0867c884");
    CSwdlString sourcePath() __asm__("FUN_08675120");
    CSwdlString updatePath() __asm__("FUN_0867516c");
    int currentMedium() __asm__("FUN_086751f8");
    int isRadioDatabaseMissing() __asm__("FUN_0867c000");
    int isSpeechDatabaseMissing() __asm__("FUN_0867c03c");
    int hasRadioDatabase() __asm__("FUN_0867c078");
    int hasSpeechDatabase() __asm__("FUN_0867c13c");
    int hasFailedDevices() __asm__("FUN_086765fc");
    int isCriticalEventPending() __asm__("FUN_086763d4");
    void confirmCriticalEvent() __asm__("FUN_08676430");
    int defaultButton() __asm__("FUN_08676994");
    CSwdlString missingMedium() __asm__("FUN_0867f684");
    const CSwdlString &errorMessage() __asm__("FUN_0867c9f4");
    void logPhase() __asm__("FUN_0868788c");
    CSwdlFileLineList &versionLines() { return m_versionLines; }
    void updateStarted() __asm__("FUN_08688c94");
    void ignoreDevice(const CSwdlString &name, int instance) __asm__("FUN_08680988");
    int maxParallelDownloads() __asm__("FUN_086780dc");
    CSwdlString releaseName() __asm__("FUN_08677de4");
    int hasCriticalEvent() __asm__("FUN_0867646c");
    void restoreLog() __asm__("FUN_08689184");
    void restoreSettings() __asm__("FUN_0867d400");
    void storeSettings() __asm__("FUN_0867d768");
    void openLog(int isFirst) __asm__("FUN_08689bac");
    void logStart() __asm__("FUN_0868704c");
    void logDevices() __asm__("FUN_086870d4");
    int updateMedium() __asm__("FUN_08675274");
    CASWDLVersionTable *versions() __asm__("FUN_08676e40");
    CSwdlString mediumName() __asm__("FUN_0867bb00");
    unsigned mediumId() __asm__("FUN_0867bac4");
    int mediumNumber() __asm__("FUN_0867b77c");
    int mediumCount() __asm__("FUN_0867b7f8");
    CSwdlString regionName() __asm__("FUN_086771ac");
    CSwdlString variantName() __asm__("FUN_08677150");
    void setUpdatePath(const CSwdlString &path) __asm__("FUN_0867508c");
    void setUpdateMedium(int medium) __asm__("FUN_08675234");
    void setUserSwdl(int active) __asm__("FUN_0867bf48");
    void startDownload() __asm__("FUN_08675f08");
    CSwdlVariant *variant() __asm__("FUN_08677100");
    CSwdlString serverName() __asm__("FUN_08676234");
    CSwdlString bluetoothName() __asm__("FUN_086762cc");
    CSwdlString displayUnitIndex(int unit) __asm__("FUN_0867cd88");
    void setDisplayUnits(int mask) __asm__("FUN_0867cba8");
    void setMostState(int state) __asm__("FUN_0867cb28");
    void setBoloMode(int mode) __asm__("FUN_0867cb68");
    CASWDLDeviceTable *deviceTable() __asm__("FUN_08676c88");
    void updateCompatibilityInfo() __asm__("FUN_0867f168");
    void ignoreLameClients() __asm__("FUN_08680a44");
    void onErrorMemory(CSwdlIntList errors, const int &status) __asm__("FUN_08676638");
    int failedDevices() __asm__("FUN_08676564");
    CSwdlFileLineList missingRegions() __asm__("FUN_0867da98");
    CSwdlFileLineList missingVariants() __asm__("FUN_0867da28");
    CSwdlVersionList activationCodes() __asm__("FUN_0867b730");
    void setStartMedium(int medium) __asm__("FUN_0867b7b8");
    CASWDLMetaInfo *metaInfo() __asm__("FUN_08676d34");
    int installedVersion(signed char device, signed char module) __asm__("FUN_0867eca8");
    int availableVersion(signed char device, signed char module) __asm__("FUN_0867eb7c");

private:
    int m_c8[172];
    CSwdlFileLineList m_versionLines;
};

extern CASWDownloadCtrlDataContainer *dataContainer __asm__("d_09a3843c");

#endif
