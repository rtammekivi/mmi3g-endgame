#ifndef CASWDOWNLOADCTRLDATACONTAINERCORE_H
#define CASWDOWNLOADCTRLDATACONTAINERCORE_H

#pragma interface

#include "CASWDLLoggingDataContainer.h"
#include "CSWDeviceList.h"
#include "CSWString.h"

class CSWDeviceInfo;
class CSWDownloadEventList;

class CSWDeviceInfo {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int device();
};

class CSWDownloadFile {
public:
    int m_handle;
};

class CSWDownloadBlock {
public:
    int m_0;
    int m_4;
    unsigned m_size;
};

class CSWController {
public:
    int fileOf(int kind) __asm__("FUN_0865cf28");
    int metaInfo(int device) __asm__("FUN_0865fe60");
    int metaInfoSize(int device) __asm__("FUN_0865f6e4");
    int fileHandle(int device) __asm__("FUN_0865f4d8");
    int blockCount(int device) __asm__("FUN_0866077c");
    unsigned blockSize(int device) __asm__("FUN_086607d8");
    int phase(int device) __asm__("FUN_08660cb0");
    int mode(int device) __asm__("FUN_08660e1c");
    CSWString moduleVersion(int index) __asm__("FUN_08661298");
    int findModule(const CSWString &name) __asm__("FUN_086615ec");
    signed char moduleState(int index) __asm__("FUN_0866182c");
    void stopAll() __asm__("FUN_08660aec");
    void startDevice(int device) __asm__("FUN_086621d0");
    void prepareDevice(int device) __asm__("FUN_08662798");
    void setPending(int device, int pending) __asm__("FUN_08663ce8");
    void setStep(int device, int step) __asm__("FUN_08665ef8");
    void setBlockCount(int device, unsigned count) __asm__("FUN_08666c94");
    void setValidBytes(int device, int bytes) __asm__("FUN_08666d34");
    CSWDownloadFile *file(int device) __asm__("FUN_08667090");
    void setState(int device, int state) __asm__("FUN_0866825c");
    CSWDownloadBlock *block(int device, int index) __asm__("FUN_08668570");
};

class CSWIniFile {
public:
    void close() __asm__("FUN_086e056c");
    int parse(int buffer, int size, int *line) __asm__("FUN_086e05b0");
    CSWString value(const CSWString &section, const CSWString &key) __asm__("FUN_086e149c");
    bool isSet(const CSWString &key) __asm__("FUN_086e19e4");
};

class CSWNotifier {
public:
    virtual void v0();
    virtual void v1();
    virtual int region();
    virtual void setRegion(int region);
    virtual void v4();
    virtual const CSWString &train();
    virtual void v6();
    virtual const CSWString &variant();
    virtual void v8();
    virtual const CSWString &mainUnit();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual bool isCheckDisabled();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual long long time();
    virtual int updateMode();
    virtual void notify(int id, int device, const CSWString &text, int flags);
};

class CSWLogging {
public:
    CSWLogging(void *section);
    virtual ~CSWLogging();
    void notify(int id, const CSWString &text) __asm__("FUN_0868a0b8");
    void setMode(int mode) __asm__("FUN_0868a1e4");
    int isLogging() __asm__("FUN_08689f24");
    int isIdle() __asm__("FUN_08689f58");
    void setChanged(bool changed) __asm__("FUN_08689fec");
    void updateProgress() __asm__("FUN_0868a024");

private:
    int m_4;
    int m_mode;
    int m_12;
    int m_16;
    int m_20;
    void *m_section;
    int m_28;
};

class CSWProgress {
public:
    CSWProgress();
    virtual ~CSWProgress();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();

private:
    char m_4[8];
};

class CSWSelection {
public:
    CSWSelection();
    virtual ~CSWSelection();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
};

class CSWRequestMap {
public:
    int count() const { return m_count; }
    const int &request(int index) const __asm__("FUN_0865c6f8");
    int &device(int index) __asm__("FUN_0865c7c8");
    void removeAt(int index) __asm__("FUN_086620f0");

private:
    int m_count;
    int m_4[6];
};

class CSWFileClient {
public:
    CSWFileClient(void *section);
    virtual ~CSWFileClient();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    int deviceOf(int request) __asm__("FUN_086cd604");
    int readRequestOf(int device) __asm__("FUN_086cd588");
    void removeRead(int device) __asm__("FUN_086cd744");
    void removeOpen(int device) __asm__("FUN_086cd7cc");

private:
    CSWRequestMap m_opens;
    CSWRequestMap m_reads;
    void *m_section;
};

class CSWMediaClient {
public:
    CSWMediaClient(void *section);
    virtual ~CSWMediaClient();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();

private:
    char m_4[4];
};

class CSWMediaMonitor {
public:
    CSWMediaMonitor();
    virtual ~CSWMediaMonitor();
    virtual void setClient(CSWMediaClient *client);
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void start();

private:
    char m_4[92];
};

class CSWFileAccess {
public:
    CSWFileAccess(CSWFileClient *client);
    virtual ~CSWFileAccess();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual int open(int handle);

private:
    char m_4[120];
};

class CSWSemaphore {
public:
    CSWSemaphore();
    virtual ~CSWSemaphore();

private:
    int m_4;
};

class CSWStatistics {
public:
    CSWStatistics();

private:
    char m_0[60];
};

class CASWDownloadCtrlDataContainer : public CASWDLLoggingDataContainer,
                                      public CSWLogging,
                                      public CSWProgress,
                                      public CSWSelection,
                                      public CSWFileClient,
                                      public CSWMediaClient {
public:
    CASWDownloadCtrlDataContainer();
    virtual ~CASWDownloadCtrlDataContainer();
    CSWDownloadEventList *events() __asm__("FUN_08677f14");
    CSWCopyManager *copyManager() __asm__("FUN_08676d34");
    bool isUpdateBlocked() __asm__("FUN_08674b20");
    void setModuleUpdate(int update) __asm__("FUN_086808a0");
    void countModules(signed char &updated, signed char &failed, signed char &skipped) __asm__("FUN_086812ac");
    void computeDownloadDeviceCount() __asm__("FUN_08681544");
    void updateMissing(bool missing, CSWModule &module, CSWIndexList &list, int id, int checkIgnored)
        __asm__("FUN_08681e78");
    void updateInvalidApp(bool invalid, CSWModule &module) __asm__("FUN_086821ac");
    bool checkValidApp(CSWModule &module) __asm__("FUN_0868220c");
    void updateWaitingForDL(bool waiting, CSWModule &module) __asm__("FUN_08682438");
    bool checkWaitingForDL(CSWModule &module) __asm__("FUN_08682498");
    bool checkModule(unsigned check, CSWModule &module) __asm__("FUN_08682680");
    void initialize() __asm__("FUN_08680d98");
    void cleanup(bool shutdown) __asm__("FUN_0868312c");
    int updateError() __asm__("FUN_0867532c");
    void setStartAppPending(bool pending) __asm__("FUN_08676680");
    bool isDeviceIgnored(const CSWString &name, int number) __asm__("FUN_0867d88c");
    int metaInfoCrc() __asm__("FUN_08676a8c");
    int sourceDevice() __asm__("FUN_08676878");
    bool isUserDefined() __asm__("FUN_0867bfc4");
    const CSWKeyList &signature() __asm__("FUN_08674f5c");
    CSWNotifier *notifier() __asm__("FUN_08677100");
    CSWString trainName() __asm__("FUN_08676ae8");
    bool isUserUpdate() __asm__("FUN_0867bf0c");
    bool isLogDisabled() __asm__("FUN_086752b0");
    CSWController *controller() __asm__("FUN_08678118");
    CSWDeviceInfo *deviceInfo() __asm__("FUN_0867706c");
    CSWIniFile *iniFile() __asm__("FUN_08677a48");
    unsigned downloadMode() __asm__("FUN_08674a6c");
    void setFileAccess(int kind) __asm__("FUN_08674f98");
    bool createFileSystem() __asm__("FUN_08679930");
    void setReleasePath(const CSWString &path) __asm__("FUN_08674ff8");
    CSWString metaInfoPath() __asm__("FUN_086750d8");
    CSWString finalizeTargetPath() __asm__("FUN_0867516c");
    CSWString currentTime() __asm__("FUN_08676bb8");
    void setFinalizeTargetPath(const CSWString &path) __asm__("FUN_0867508c");
    int finalizeMedium() __asm__("FUN_08675274");
    void setFinalizeMedium(unsigned medium) __asm__("FUN_08675234");
    void setSignatureValid(bool valid) __asm__("FUN_08674f1c");
    CSWString variant() __asm__("FUN_08677150");
    CSWString region() __asm__("FUN_086771ac");
    void reportMetaInfo(bool success) __asm__("FUN_08677ff4");
    void stopNotifications() __asm__("FUN_086781a4");
    bool isStreaming() __asm__("FUN_08677d04");
    bool checkRelease() __asm__("FUN_08679a80");
    void updateSelection(bool force) __asm__("FUN_0867f388");
    void stopDownload() __asm__("FUN_086830c8");
    bool checkRegion() __asm__("FUN_086817d8");
    bool checkVariant() __asm__("FUN_08681be0");
    void readSignature() __asm__("FUN_08682774");
    void processMetaInfo() __asm__("FUN_08682908");
    virtual void onDataRead(int handle, int bytes, int request) __asm__("FUN_08682b7c");
    CSWModuleList *dataBase() __asm__("FUN_08676c88");
    int iocHwVersion() __asm__("FUN_0867ca70");
    int iocSwVersion() __asm__("FUN_0867caec");
    void setIocName(const CSWString &name) __asm__("FUN_086761e8");
    unsigned displays() __asm__("FUN_0867cbe8");
    unsigned displayVersion(int display) __asm__("FUN_0867cd0c");
    CSWString displayName(int display) __asm__("FUN_0867cd88");
    int isWideDisplay(int display) __asm__("FUN_0867ce94");
    void setGpsPresent(bool present) __asm__("FUN_0867c230");
    void setNadPresent(int present) __asm__("FUN_0867c1f0");
    void setNadPending() __asm__("FUN_0867c178");
    void setNadHwVersion(int version) __asm__("FUN_0867d000");
    void updateGpsState() __asm__("FUN_0867c1b4");
    bool isMediaPresent() __asm__("FUN_0867c7d0");
    int isNetworkPresent() __asm__("FUN_0867c80c");
    CSWString mediaName() __asm__("FUN_08676234");
    CSWString networkName() __asm__("FUN_086762cc");
    void clearTransports() __asm__("FUN_08680704");
    bool isDeviceNeededForUpdate(const CSWString &device) __asm__("FUN_086802f0");
    bool isModuleKnown(const CSWString &device, int number) __asm__("FUN_086803c4");
    void removeModule(const CSWString &name) __asm__("FUN_086804a8");
    CSWDeviceList transports() __asm__("FUN_086807d4");
    void ignoreDevice(const CSWString &device, int number) __asm__("FUN_08680988");
    void setLameClientsAsIgnoredDevices() __asm__("FUN_08680a44");
    void addModule(const CSWString &name) __asm__("FUN_08680c08");
    bool updateTransports(bool network) __asm__("FUN_08680cac");

private:
    int m_288;
    int m_292;
    CSWFileAccess *m_fileAccess;
    int m_300;
    int m_304;
    CSWFileAccess *m_files;
    CSWDeviceList m_transports;
    int m_340;
    CSWSemaphore *m_semaphore;
    int m_348;
    CSWString m_352;
    CSWString m_364;
    bool m_376;
    int m_380;
    int m_384;
    char m_388;
    short m_390;
    CSWString m_392;
    CSWString m_404;
    CSWString m_416;
    CSWDeviceList m_regions;
    CSWDeviceList m_variants;
    int m_errorLine;
    int m_488;
    CSWKeyList m_signature;
    CSWString m_512;
    short m_524;
    int m_528;
    int m_downloadDeviceCount;
    CSWString m_536;
    int m_548;
    int m_552;
    int m_556;
    int m_560;
    int m_564;
    int m_568;
    int m_moduleUpdate;
    int m_576;
    int m_580;
    int m_584;
    int m_588;
    int m_592;
    int m_userDefinedMode;
    int m_600;
    int m_604;
    int m_608;
    int m_612;
    int m_616;
    CSWString m_incomplete;
    CSWString m_632;
    bool m_644;
    int m_648;
    int m_652;
    int m_updateMode;
    int m_660;
    CSWString m_664;
    CSWObject *m_676;
    CSWLogging *m_680;
    CSWModuleList *m_moduleList;
    CSWObject *m_688;
    CSWObject *m_692;
    CSWObject *m_696;
    CSWObject *m_700;
    CSWObject *m_704;
    CSWObject *m_708;
    int m_712;
    int m_716;
    int m_720;
    int m_724;
    bool m_728;
    bool m_present[3];
    CSWString m_names[3];
    int m_768;
    int m_772;
    int m_776;
    int m_sizes[3];
    CSWDeviceList m_neededDevices;
    CSWMediaMonitor *m_mediaMonitor;
    bool m_824;
    CSWIndexList m_828;
    CSWIndexList m_848;
    CSWHandleList m_868;
    CSWDeviceList m_modules;
    CSWDeviceList m_ignored;
    bool m_944;
    char m_945;
    int m_948;
    CSWString m_952;
    CSWStatistics m_964;
    int m_1024;
    int m_1028;
    int m_1032;
    int m_1036;
    int m_1040;
    int m_1044;
    int m_1048;
    int m_1052;
    int m_1056;
    CSWString m_1060;
    CSWString m_1072;
    int m_1084;
    int m_1088;
    int m_1092;
    CSWString m_1096;
    CSWString m_1108;
    CSWObject *m_1120;
};

CASWDownloadCtrlDataContainer *swdlContainer() __asm__("FUN_08681224");

#endif
