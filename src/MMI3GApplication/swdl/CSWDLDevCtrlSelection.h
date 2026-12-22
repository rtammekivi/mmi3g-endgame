#ifndef CSWDLDEVCTRLSELECTION_H
#define CSWDLDEVCTRLSELECTION_H

#pragma interface

#include "CASWDLMetaInfoReader.h"
#include "CASWDLVersion.h"
#include "CASWDownloadCtrlDataContainerClient.h"
#include "CSWDLDevCtrlBase.h"
#include "CSwdlFileLineList.h"
#include "CSwdlEventClients.h"
#include "CSwdlTimer.h"
#include "CSGOnOffClientBase.h"
#include "CSGPersistencyClientBase.h"
#include "CSPHPersistenceClientBase.h"
#include "CSPHStartupClientBase.h"
#include "CSPHSwdlDeviceInfoClientBase.h"
#include "CSPHSwdlProgressClientBase.h"
#include "CSPSwdlDevCtrlClientBase.h"

extern const char noText[] __asm__("s_095a5a54");

struct CSwdlDomain {
    CSwdlDomain(const CHBString &id = noText, const CHBString &name = noText, const CHBString &packet = noText,
                const CHBString &component = noText, const CHBString &path = noText, const CHBString &version = noText,
                const CHBString &target = noText, int service = -1, int instance = -1);
    CSwdlDomain(const CSwdlDomain &domain);
    ~CSwdlDomain();

    CHBString m_id;
    CHBString m_name;
    CHBString m_packet;
    CHBString m_component;
    CHBString m_path;
    CHBString m_version;
    CHBString m_target;
    int m_service;
    int m_instance;
};

void copyDomains(CSwdlDomain *to, const CSwdlDomain *from, int count) __asm__("FUN_086155b8");

class CSwdlDomainList {
public:
    CSwdlDomainList();
    CSwdlDomainList(const CSwdlDomainList &list);
    ~CSwdlDomainList();
    CSwdlDomainList &operator=(const CSwdlDomainList &list) __asm__("FUN_08615768");
    int count() const { return m_count; }
    CSwdlDomain &operator[](int i) __asm__("FUN_0860ebac");

private:
    int m_count;
    int m_capacity;
    CSwdlDomain *m_data;
    CSwdlDomain m_default;
};

struct CSwdlDomainVersions {
    CSwdlDomainVersions();
    ~CSwdlDomainVersions();

    CHBString m_domain;
    CSwdlStringList m_components;
    CSwdlStringList m_versions;
};

struct CSwdlDomainMapEntry {
    CSwdlDomainMapEntry(const CSwdlDomainMapEntry &entry);
    ~CSwdlDomainMapEntry();

    CHBString m_domain;
    CASWDLVersion m_version;
};

class CSwdlDomainMap {
public:
    CSwdlDomainMap();
    ~CSwdlDomainMap();
    int count() const { return m_count; }
    CSwdlDomainMapEntry &at(int i) __asm__("FUN_0860f648");
    int indexOf(const CHBString &domain) const __asm__("FUN_08613e98");
    void insert(const CHBString &domain, const CASWDLVersion &version) __asm__("FUN_0861c4a4");

private:
    int m_count;
    int m_4[8];
};

class CSwdlDomainPacketMap {
public:
    CSwdlDomainPacketMap();
    ~CSwdlDomainPacketMap();
    void insert(const CHBString &domain, const CSwdlStringList &packets) __asm__("FUN_0861bcd4");

private:
    int m_0[10];
};

class CSwdlDomainResultMap {
public:
    CSwdlDomainResultMap();
    ~CSwdlDomainResultMap();
    void insert(const CHBString &domain, const CSwdlIntList &results) __asm__("FUN_0861bf94");

private:
    int m_0[10];
};

class CSwdlDtcEnvironment {
public:
    CSwdlDtcEnvironment();
    ~CSwdlDtcEnvironment();

private:
    int m_0;
};

class CSWDLDevCtrlSelection;

class CSwdlLimitedLifetime {
public:
    CSwdlLimitedLifetime(CSWDLDevCtrlSelection *controller);
    virtual ~CSwdlLimitedLifetime();
    void requestStart() __asm__("FUN_0863ab08");
    int isRebootAllowed() __asm__("FUN_0863a9e0");

private:
    int m_4[32];
};

class CSwdlErrorFlagList {
public:
    CSwdlErrorFlagList(int, int);
    ~CSwdlErrorFlagList();
    int count() const __asm__("FUN_0860ec24");
    const unsigned short &operator[](int i) __asm__("FUN_086107cc");
    void append(const unsigned short &flags) __asm__("FUN_08619764");

private:
    int m_0[5];
};

class CSWDLDevCtrlSelection;

class CSwdlMediaDetector {
public:
    CSwdlMediaDetector();
    virtual ~CSwdlMediaDetector();
    void start(const CSwdlStringList &lines, CSWDLDevCtrlSelection *controller, int) __asm__("FUN_086387dc");
    void stop() __asm__("FUN_08634f10");
    int isRebootNecessary() __asm__("FUN_08634f64");

private:
    int m_4[76];
};

class CSwdlDiagnosisExport {
public:
    CSwdlDiagnosisExport();
    virtual ~CSwdlDiagnosisExport();
    void start(int mode, const CSwdlStringList &lines) __asm__("FUN_0863a1b0");
    int isRunning() __asm__("FUN_08639a08");

private:
    int m_4[25];
};

class CSwdlErrorMemoryListener {
public:
    CSwdlErrorMemoryListener();
    virtual ~CSwdlErrorMemoryListener();
};

class CSwdlErrorMemory {
public:
    static CSwdlErrorMemory *attach(const char *name, CSwdlErrorMemoryListener *listener) __asm__("FUN_0902a3f0");
    void removeListener(CSwdlErrorMemoryListener *listener) __asm__("FUN_0902a420");
    void subscribe(const CSwdlIntList &errors, const CHBString &name) __asm__("FUN_0902a8ac");
    void setError(int error, const int &active, const CSwdlDtcEnvironment &environment) __asm__("FUN_0902a538");
    void unsubscribe(const CHBString &name) __asm__("FUN_0902a4d0");
};

class CSPSwdlFlag {
public:
    int value() const { return m_value; }

private:
    int m_state;
    int m_value;
};

struct CSwdlVersionInfo {
    CSwdlVersionInfo();
    ~CSwdlVersionInfo() {}

    CHBString m_name;
    short m_version;
};

class CSwdlVersionInfoList {
public:
    CSwdlVersionInfoList();
    ~CSwdlVersionInfoList();
    void append(const CSwdlVersionInfo &info) __asm__("FUN_08615530");

private:
    int m_0[5];
};

class CSPHSwdlSelectionStub {
public:
    CSPHSwdlSelectionStub();
    virtual ~CSPHSwdlSelectionStub();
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
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();

    void acceptGetMedia() __asm__("FUN_08630a74");
    void responseGetMedia(const CSwdlUnsignedList &media) __asm__("FUN_08630ec0");
    void acceptCheckConsistency() __asm__("FUN_08630614");
    void responseCheckConsistency(const int &result) __asm__("FUN_0862fc2c");
    void acceptSelectMedium() __asm__("FUN_086304bc");
    void responseGetInstalledVersions(const CSwdlVersionInfoList &versions) __asm__("FUN_08631630");
    void reportUpdateNecessary(const int &necessary) __asm__("FUN_0862fcb8");
    void acceptStart() __asm__("FUN_08630650");
    void acceptStartDownload() __asm__("FUN_08630860");
    void acceptGetFlashState() __asm__("FUN_0863097c");
    void responseGetFlashState(const int &errors, const int &allowed, const CHBString &text, const int &progress)
        __asm__("FUN_0862fff8");
    void responseStartDownload(const int &result, const CHBString &text) __asm__("FUN_0862f9b8");
    void acceptReset() __asm__("FUN_0863068c");
    void reportMedium(const int &count, const CHBString &name, const CSwdlStringList &files) __asm__("FUN_08631394");
    void setUserSwdl(int active) __asm__("FUN_0862f554");
    void requestSetInstallationType(const int &type) __asm__("FUN_0863053c");
    void requestSetMedium(const CSwdlString &medium) __asm__("FUN_08630440");
    void requestSetFinalizeTarget(const int &target) __asm__("FUN_08630ab0");
    void responseSetFinalizeTarget(const int &result, const long long &available, const long long &needed,
                                   const long long &size) __asm__("FUN_08630240");
    void requestCheckSignature(const CHBString &file, const CSwdlByteList &signature, const int &type, const int &id)
        __asm__("FUN_08630c74");
    void responseCheckSignature(const int &result, const CHBString &file) __asm__("FUN_0862fe50");
    void requestDecryptFile(const CHBString &algorithm, const CHBString &file, const CSwdlBuffer &key)
        __asm__("FUN_08630b1c");
    void responseDecryptFile(const CHBString &file, const int &result) __asm__("FUN_0862fec4");
    void requestEncryptFile(const CHBString &algorithm, const CHBString &file, const CSwdlBuffer &key)
        __asm__("FUN_08630bc8");
    void responseEncryptFile(const CHBString &file, const int &result) __asm__("FUN_0862fdb4");
    void acceptSetFocus(const int &focus) __asm__("FUN_08630310");
    void reportCriticalEvent(int critical) __asm__("FUN_0862f5ac");
    int isUserSwdl() const { return m_userSwdl.value(); }
    int mode() const { return m_mode; }
    int isDownloadActive() const { return m_downloadState == 2; }
    const CSwdlStringList &disconnectedDevices() const { return m_disconnectedDevices; }

private:
    int m_4[26];
    CSwdlStringList m_disconnectedDevices;
    int m_7c[11];
    CSPSwdlFlag m_userSwdl;
    int m_b0[22];
    int m_downloadState;
    int m_10c[5];
    int m_mode;
    int m_124[6];
};

class CSPSwdlConfigStub {
public:
    CSPSwdlConfigStub();
    virtual ~CSPSwdlConfigStub();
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

private:
    int m_4[3];
};

class CSwdlConfigStateClient {
public:
    CSwdlConfigStateClient();
    virtual ~CSwdlConfigStateClient();
    virtual void v2();

private:
    int m_4[3];
};

class CSwdlConfigEventClient {
public:
    CSwdlConfigEventClient();
    virtual ~CSwdlConfigEventClient();
    virtual void v2();

private:
    int m_4[3];
};

class CSPSwdlConfigClient : public CSPSwdlConfigStub,
                            public CSwdlTimerListener,
                            public CSwdlConfigStateClient,
                            public CHBListener_093d4d2c,
                            public CSwdlConfigEventClient {
public:
    CSPSwdlConfigClient(void *context);
    virtual ~CSPSwdlConfigClient();
    void requestConfiguration() __asm__("FUN_0869c5d8");
    void onConfigTimer(int timer) __asm__("FUN_0869d628");

private:
    int m_68[20];
};

class CSPSwdlPresCtrlClient : public CSPSwdlDevCtrlClientBase {
public:
    CSPSwdlPresCtrlClient(const char *name);
    virtual ~CSPSwdlPresCtrlClient();
    void setState(const int &state, int force) __asm__("FUN_08609f48");
    void setCancelable(int enabled) __asm__("FUN_08609f7c");
    void setActive(int enabled) __asm__("FUN_08609fb0");
    int requestReboot() __asm__("FUN_08609fe4");
    void showWaiting() __asm__("FUN_0860a020");
};

class CSPHSwdlProgressClient : public CSPHSwdlProgressClientBase {
public:
    CSPHSwdlProgressClient(const char *name);
    virtual ~CSPHSwdlProgressClient();
};

class CSPSwdlSummaryClient : public CSPHSwdlDeviceInfoClientBase {
public:
    CSPSwdlSummaryClient(const char *name);
    virtual ~CSPSwdlSummaryClient();
    void setMode(const int &mode) __asm__("FUN_0860a0dc");
    int requestSummary() __asm__("FUN_0860a110");
};

class CSwdlPersistencyClient : public CSGPersistencyClientBase {
public:
    CSwdlPersistencyClient(const char *name);
    virtual ~CSwdlPersistencyClient();
    void subscribePersistency(const CHBString &owner) __asm__("FUN_08521d3c");
    void unsubscribePersistency(const CHBString &owner) __asm__("FUN_08521d70");
};

class CSwdlPersistence {
public:
    CSwdlPersistence();
    virtual ~CSwdlPersistence();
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

private:
    int m_4[26];
};

class CSwdlHintEventClient {
public:
    CSwdlHintEventClient();
    virtual ~CSwdlHintEventClient();
    virtual void onHintEvent(const CSwdlHintEvent &event);
    void subscribeHintEvents() __asm__("FUN_0860a234");
    void unsubscribeHintEvents() __asm__("FUN_0860a26c");

private:
    int m_4[3];
};

class CSPSwdlClientClient {
public:
    CSPSwdlClientClient();
    virtual ~CSPSwdlClientClient();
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
    void requestPrepare(const CHBString &domain) __asm__("FUN_086bf098");
    void requestFinalize(const CSwdlDomainVersions &versions) __asm__("FUN_086bf038");
    void responseGetVersions(const CSwdlStringList &names, const CSwdlIntList &majors, const CSwdlIntList &minors,
                             const CSwdlIntList &patches) __asm__("FUN_086bee24");
    const CHBString &checkedDomain() const { return m_checkedDomain; }
    const CHBString &finalizedDomain() const { return m_finalizedDomain; }
    void requestCheck(const CSwdlDomainVersions &versions) __asm__("FUN_086bf0f8");
    const CHBString &preparedDomain() const { return m_preparedDomain; }
    int prepareState() const { return m_prepareState; }
    int checkState() const { return m_checkState; }
    int finalizeState() const { return m_finalizeState; }

private:
    int m_4[26];
    CHBString m_checkedDomain;
    int m_70[8];
    CHBString m_preparedDomain;
    CHBString m_finalizedDomain;
    int m_98[8];
    int m_checkState;
    int m_prepareState;
    int m_finalizeState;
};

class CSPSwdlDomainStarter : public CSPHStartupClientBase {
public:
    CSPSwdlDomainStarter(const char *name);
    virtual ~CSPSwdlDomainStarter();
    void requestStart(const int &service, const int &instance) __asm__("FUN_0860a0a8");
};

class CSwdlDiagnosisStub {
public:
    CSwdlDiagnosisStub();
    virtual ~CSwdlDiagnosisStub();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();

private:
    int m_4[26];
};

class CSWDLDevCtrlSelection : public CSWDLDevCtrlBase,
                              public CSwdlVersionEventClient,
                              public CASWDLMetaInfoListener,
                              public CSPHSwdlSelectionStub,
                              public CSPSwdlConfigClient,
                              public CSPSwdlPresCtrlClient,
                              public CSPHSwdlProgressClient,
                              public CSwdlPersistencyClient,
                              public CSPSwdlSummaryClient,
                              public CSwdlPersistence,
                              public CSwdlHintEventClient,
                              public CSPSwdlClientClient,
                              public CSPHPersistenceClientBase,
                              public CSPSwdlDomainStarter,
                              public CSGOnOffClientBase,
                              public CSwdlDiagnosisStub {
public:
    CSWDLDevCtrlSelection(void *context);
    virtual ~CSWDLDevCtrlSelection();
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
    virtual void v15();
    virtual void requestSetUserSwdl(const int &active);
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    void requestSetFocus(const int &focus) __asm__("FUN_08615080");
    void requestSetInstallationType(const int &type) __asm__("FUN_0860a7d4");
    void requestSetMedium(const CSwdlString &medium) __asm__("FUN_0860c85c");
    void requestSetFinalizeTarget(const int &target) __asm__("FUN_0860ac48");
    void requestDecryptFile(const CHBString &algorithm, const CHBString &file, const CSwdlBuffer &key)
        __asm__("FUN_0860de88");
    void requestEncryptFile(const CHBString &algorithm, const CHBString &file, const CSwdlBuffer &key)
        __asm__("FUN_0860e410");
    void onErrorMemory(const CSwdlIntList &errors, const int &status) __asm__("FUN_0860dd24");
    void requestCheckSignature(const CHBString &file, const CSwdlByteList &signature, const int &type, const int &id)
        __asm__("FUN_0860f468");
    void onTimer(int timer) __asm__("FUN_0861ac70");
    void onOverview(const CSwdlStringList &names, const CSwdlIntList &results) __asm__("FUN_08614c00");
    void updateConsistencyErrors() __asm__("FUN_0861a9b0");
    static void checkFlashWritable() __asm__("FUN_0860c12c");
    void retryReadMetaInfo(int ready) __asm__("FUN_08613874");
    void readMetaInfo() __asm__("FUN_086135dc");
    void onMetaInfo(int valid) __asm__("FUN_08613404");
    void requestGetMedia() __asm__("FUN_08612728");
    void requestCheckConsistency() __asm__("FUN_08610b24");
    void requestGetVersions() __asm__("FUN_08612558");
    void requestGetFlashState() __asm__("FUN_086109b0");
    void requestReset() __asm__("FUN_08613a74");
    void requestChecked(const CHBString &domain, const CSwdlStringList &packets, const CSwdlIntList &results)
        __asm__("FUN_0861c008");
    void requestPrepared(const CHBString &domain, const int &result) __asm__("FUN_08617260");
    void setErrorNotification(int enabled) __asm__("FUN_08611884");
    int useHighestSubdirectory() __asm__("FUN_086136a0");
    void requestFinalized(const CHBString &domain, const int &result) __asm__("FUN_08614f20");
    void onDiagnosisTimer() __asm__("FUN_08615998");
    void onMetaInfoLines() __asm__("FUN_08615c38");
    void requestStartUserSwdl() __asm__("FUN_086169f0");
    void requestSelectMedium(const int &medium) __asm__("FUN_0861390c");
    void requestStartUpdate() __asm__("FUN_086185ac");
    void onStartAllowed(int allowed) __asm__("FUN_08616d68");
    void requestStartDownload() __asm__("FUN_08616e48");
    void onDownloadFinished() __asm__("FUN_08618dc4");
    void onHint(const CSwdlHintEvent &event) __asm__("FUN_08619158");
    void onMetaInfoParsed() __asm__("FUN_08617b74");
    void requestSetVersion(const CHBString &name, const int &major, const int &minor, const int &patch)
        __asm__("FUN_0861c518");

private:
    unsigned short errorFlags(const CASWDLDeviceEntry &device) __asm__("FUN_0860c530");
    void compareModule(const CSwdlString &line, unsigned short &errors, CSwdlFileLineList &inconsistent,
                       CSwdlFileLineList &consistent, CSwdlErrorFlagList &flags) __asm__("FUN_0861977c");
    void compareFile(const CSwdlString &line, unsigned short &errors) __asm__("FUN_0860ec4c");
    void finishDownload()
    {
        int phase = m_phase;
        onDownloadFinished();
        m_diagnosis->start(phase == 2, m_updateLines);
        reportDiagnosis(0);
    }
    void restart()
    {
        showRebootScreen();
        m_rebooting = 1;
        m_popupTimer.start(5000, 1);
    }
    void hidePopup(int popup) __asm__("FUN_086139d8");
    int isConnected(const CHBString &device) __asm__("FUN_0860febc");
    CHBString deviceName(const CHBString &device) __asm__("FUN_0860b258");
    void reportCopyFinished(const CHBString &text, unsigned char instance) __asm__("FUN_08618ce8");
    int isMetaInfoValid(CHBString &medium) __asm__("FUN_0860d4dc");
    void reportReleases() __asm__("FUN_08617784");
    void applyDiagnosisSettings() __asm__("FUN_0860baf0");
    void storeMetaInfo() __asm__("FUN_0860d294");
    void createDirectory(const CSwdlString &path, int user) __asm__("FUN_0860bf38");
    int selectDevice(const CHBString &line) __asm__("FUN_08610220");
    static int mediumNumber(const CSwdlString &device, const CSwdlString &module) __asm__("FUN_0860b558");
    static int isDeviceName(const CHBString &name) __asm__("FUN_0860b178");
    static int isThirdPhaseDevice(const CHBString &device, const CSwdlStringList &lines) __asm__("FUN_0860d8b0");
    int isCopyFinished(const CHBString &device, const CHBString &file, int instance, const CHBString &count)
        __asm__("FUN_0860afe0");
    int isMediumUsed(const CHBString &device) __asm__("FUN_0860b700");
    int writeFile(CSwdlFileLineList &lines, const CSwdlString &path) __asm__("FUN_0860f898");
    void setDomainVersion(const CHBString &domain, const CASWDLVersion &version)
    {
        m_domainMap.insert(domain, version);
    }
    int isPrepareNecessary(CASWDLMetaInfo *metaInfo, int i)
    {
        return metaInfo->isPrepareNecessary(m_domains[i].m_packet);
    }
    void setMediumPath(const CSwdlString &path) { m_reader.setPath(path); }
    CSwdlStringList changedFiles() __asm__("FUN_08610838");
    void collectComponents(CSwdlDomainVersions &versions) __asm__("FUN_08610e7c");
    void collectUsedComponents(CSwdlDomainVersions &versions) __asm__("FUN_08610d98");
    CHBString versionText(const CHBString &version) __asm__("FUN_0860b9e4");
    CHBString deviceText(const CSwdlStringList &devices) __asm__("FUN_0860d848");
    void reportWrongMedium() __asm__("FUN_08612ed4");
    void showPopup(int popup, int argument, const CHBString &text) __asm__("FUN_08613020");
    int prepareNextDomain() __asm__("FUN_086140bc");
    int areDomainsStarted() __asm__("FUN_0861443c");
    int collectDomains() __asm__("FUN_08614660");
    int prepareDomains() __asm__("FUN_08613ef8");
    int startDependingDomains() __asm__("FUN_0861450c");
    int isConfigCheckNecessary() __asm__("FUN_08614830");
    void onDomainsFinalized() __asm__("FUN_08614a54");
    void collectBoloDevices(CSwdlFileLineList &lines) __asm__("FUN_086161d4");
    void collectOtherDevices(CSwdlFileLineList &lines) __asm__("FUN_08616028");
    void beginDownload() __asm__("FUN_08616bc8");
    void prepareDownload() __asm__("FUN_08615aa0");
    void resumeDownload() __asm__("FUN_086157a8");
    void showProgressScreen() __asm__("FUN_08612dbc");
    void showRebootScreen() __asm__("FUN_08612e48");
    void checkConsistency(int &isConsistent, unsigned short &errors) __asm__("FUN_0861a634");
    void compareVersions(unsigned short &errors) __asm__("FUN_08619e50");
    int isExpectedVersion(const CSwdlString &module, unsigned version) __asm__("FUN_0860f0c8");
    void waitForDevices() __asm__("FUN_08618694");
    void updateFocusFile(int, int focus) __asm__("FUN_0860be74");
    int importUpdateFile() __asm__("FUN_08611304");
    void reportDiagnosis(int state) __asm__("FUN_08615a28");
    int selectUserSwdl() __asm__("FUN_08615dd8");
    int isUpdateNecessary() __asm__("FUN_08610bc0");
    int checkRetry() __asm__("FUN_0861365c");
    int updatePhase(int checkLanguage) __asm__("FUN_08613164");
    void readStartMedium() __asm__("FUN_0860cfd8");
    void markDevicesDone() __asm__("FUN_086110ac");
    int savePersistentInfo(const CSwdlString &file, int userSwdl) __asm__("FUN_0861637c");
    void removeUpdateFiles() __asm__("FUN_0860c4cc");
    void backupUpdateFile(const CSwdlString &suffix) __asm__("FUN_0860c298");
    CSwdlString updateFile() __asm__("FUN_0860a170");
    CSwdlString userUpdateFile() __asm__("FUN_0860a1c0");
    CSwdlString languageFile() __asm__("FUN_0860a198");
    int isSecondPhase() __asm__("FUN_0860dbf8");
    int isThirdPhase() __asm__("FUN_0860dae0");
    int isConfigFinalizeNecessary() __asm__("FUN_08610f14");
    int isRepairAllowed() __asm__("FUN_0860d210");
    int isDvdSpecialMode() __asm__("FUN_0860b998");
    int findMedium(CHBString &name) __asm__("FUN_0860fbac");
    int startConfigCheck() __asm__("FUN_086141d4");
    CHBString checkText(int result) __asm__("FUN_0860b300");
    int checkConnections() __asm__("FUN_08617f14");
    int isValueMissing(const CSwdlString &section, const CSwdlString &key, const CSwdlString &value)
        __asm__("FUN_08617478");
    int isRegionMissing(const CSwdlString &section) __asm__("FUN_086175ac");
    int isVariantMissing(const CSwdlString &section) __asm__("FUN_08617678");
    void reportCopyProgress(const CHBString &text) __asm__("FUN_08618bc0");
    void setCopyState(int second, int third, const CHBString &file, unsigned char instance, const CHBString &count)
        __asm__("FUN_086186e4");

    CASWDLMetaInfoReader m_reader;
    int m_508[32];
    CSwdlTimer m_popupTimer;
    CSwdlTimer m_startTimer;
    CSwdlTimer m_checkTimer;
    CSwdlTimer m_finalizeTimer;
    CSwdlTimer m_domainTimer;
    CSwdlTimer m_focusTimer;
    CSwdlTimer m_diagnosisTimer;
    CSwdlTimer m_consistencyTimer;
    unsigned char m_phase;
    int m_selections;
    CSwdlStringList m_updateLines;
    unsigned char m_retries;
    int m_624;
    CSwdlStringList m_mediumPaths;
    int m_isNewDsi;
    int m_hasFocus;
    int m_isRebootPending;
    CSwdlStringList m_missingDevices;
    int m_654;
    int m_popup;
    int m_popupArgument;
    CHBString m_popupText;
    int m_rebooting;
    CSwdlDomainMap m_domainMap;
    CSwdlDomainPacketMap m_domainPackets;
    CSwdlDomainResultMap m_domainResults;
    int m_domainIndex;
    CSwdlStringList m_domainNames;
    CSwdlDomainList m_domains;
    CSwdlLimitedLifetime *m_limitedLifetime;
    CHBString m_724;
    bool m_728;
    CSwdlErrorMemoryListener m_errorMemoryListener;
    CSwdlErrorMemory *m_errorMemory;
    int m_734;
    int m_skipReset;
    int m_73c;
    int m_isDiagnosis;
    int m_744;
    int m_748;
    int m_74c;
    CSwdlDiagnosisExport *m_diagnosis;
    int m_downloadPending;
    int m_resumePending;
    int m_75c;
    int m_760;
    unsigned m_userSwdlMedium;
    int m_768;
    CSwdlFileLineList m_ignoredDevices;
    CSwdlMediaDetector *m_mediaDetector;
    int m_boloRequested;
    int m_hasCriticalEvent;
    unsigned m_checkTime;
};

#endif
