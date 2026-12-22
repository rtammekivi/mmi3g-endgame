#ifndef CPNAVUPDATECTRL_H
#define CPNAVUPDATECTRL_H

#pragma interface
#include "CPNavDBChecker.h"
#include "CSGErrorMemoryAppClientBase.h"

class CNavFileName;

class CDatabaseInformation {
public:
    CDatabaseInformation();
    ~CDatabaseInformation();
    void append(const unsigned char &value) __asm__("FUN_08066ae0");

private:
    int m_0[4];
};

class CNavMediaDiagnosis {
public:
    virtual void vf000(); virtual void vf004(); virtual void vf008(); virtual void vf00c();
    virtual void setMediaSlot(const int &slot);
    virtual void vf014(); virtual void vf018();
    virtual void responseGetDatabaseInformation(const int &medium, const CDatabaseInformation &information);
};

class CHydraListener {
    int m_0[8];
};

class CHydraClient {
public:
    void request(unsigned id, CHydraListener *listener) __asm__("FUN_08c861c4");
    const int &isErrorPending(int &status) const __asm__("FUN_08c8413a");
};

struct CHydraEvent {
    int m_result;
    unsigned m_id;
};

class CNavVersionInfo {
public:
    CNavVersionInfo();
    ~CNavVersionInfo();

    CHBString m_version;
};

struct CMediaEntry {
    CHBString m_rule;
    CHBString m_path;
    CHBString m_device;
};

class CMediaList {
public:
    CMediaList();
    CMediaList(const CMediaList &other);
    ~CMediaList();

    CMediaList &operator=(const CMediaList &other) __asm__("FUN_08468290");
    const CMediaEntry &at(int index) const __asm__("FUN_0858af1c");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[5];
};

class CNavJob {
public:
    CNavJob();
    virtual ~CNavJob();

private:
    int m_4[8];
};

class CPNavUpdateCtrlJob : public CNavJob {
public:
    CPNavUpdateCtrlJob(int type, const CHBString &parameter, const CNavStringList &parameters);
    virtual ~CPNavUpdateCtrlJob();
    int execute() __asm__("FUN_08588ae0");

private:
    int m_type;
    CHBString m_parameter;
    CNavStringList m_parameters;
};

struct CNavJobId {
    CNavJobId() : m_queue(0), m_number(0) {}
    CNavJobId(const CNavJobId &other) : m_queue(other.m_queue), m_number(other.m_number) {}

    bool operator==(const CNavJobId &other) const
    {
        return m_queue == other.m_queue && m_number == other.m_number;
    }

    int m_queue;
    int m_number;
};

class CNavJobQueue {
public:
    CNavJobId add(CNavJob *job) __asm__("FUN_08305dac");
};

class CNavUpdateListener {
public:
    virtual void vf000(); virtual void vf004(); virtual void vf008(); virtual void vf00c();
    virtual void vf010(); virtual void vf014(); virtual void vf018(); virtual void vf01c();
    virtual void vf020(); virtual void vf024(); virtual void vf028(); virtual void vf02c();
    virtual void vf030(); virtual void vf034(); virtual void vf038(); virtual void vf03c();
    virtual void vf040(); virtual void vf044(); virtual void vf048(); virtual void vf04c();
    virtual void vf050(); virtual void vf054(); virtual void vf058(); virtual void vf05c();
    virtual void vf060(); virtual void vf064(); virtual void vf068(); virtual void vf06c();
    virtual void vf070(); virtual void vf074(); virtual void vf078(); virtual void vf07c();
    virtual void vf080(); virtual void vf084(); virtual void vf088(); virtual void vf08c();
    virtual void vf090();
    virtual void setVersionInfo(const CNavVersionInfo &info);
    virtual void vf098(); virtual void vf09c();
    virtual void vf0a0(); virtual void vf0a4(); virtual void vf0a8(); virtual void vf0ac();
    virtual void vf0b0(); virtual void vf0b4(); virtual void vf0b8(); virtual void vf0bc();
    virtual void vf0c0(); virtual void vf0c4(); virtual void vf0c8(); virtual void vf0cc();
    virtual void vf0d0(); virtual void vf0d4();
    virtual void updateOperationState(const int &state);
    virtual void setNavMedia(const CNavStringList &media);
    virtual void vf0e0(); virtual void vf0e4(); virtual void vf0e8(); virtual void vf0ec();
    virtual void vf0f0();
    virtual void setEtcConfigBase(const CHBString &path);
    virtual void vf0f8(); virtual void vf0fc(); virtual void vf100(); virtual void vf104();
    virtual void vf108(); virtual void vf10c(); virtual void vf110(); virtual void vf114();
    virtual void vf118(); virtual void vf11c(); virtual void vf120(); virtual void vf124();
    virtual void vf128(); virtual void vf12c(); virtual void vf130(); virtual void vf134();
    virtual void vf138(); virtual void vf13c(); virtual void vf140(); virtual void vf144();
    virtual void vf148(); virtual void vf14c(); virtual void vf150(); virtual void vf154();
    virtual void vf158(); virtual void vf15c(); virtual void vf160(); virtual void vf164();
    virtual void vf168(); virtual void vf16c(); virtual void vf170(); virtual void vf174();
    virtual void vf178(); virtual void vf17c(); virtual void vf180(); virtual void vf184();
    virtual void vf188(); virtual void vf18c(); virtual void vf190(); virtual void vf194();
    virtual void vf198(); virtual void vf19c(); virtual void vf1a0(); virtual void vf1a4();
    virtual void vf1a8(); virtual void vf1ac(); virtual void vf1b0(); virtual void vf1b4();
    virtual void vf1b8(); virtual void vf1bc(); virtual void vf1c0(); virtual void vf1c4();
    virtual void vf1c8(); virtual void vf1cc(); virtual void vf1d0(); virtual void vf1d4();
    virtual void vf1d8(); virtual void vf1dc(); virtual void vf1e0(); virtual void vf1e4();
    virtual void vf1e8(); virtual void vf1ec(); virtual void vf1f0(); virtual void vf1f4();
    virtual void vf1f8(); virtual void vf1fc(); virtual void vf200(); virtual void vf204();
    virtual void vf208(); virtual void vf20c(); virtual void vf210(); virtual void vf214();
    virtual void vf218(); virtual void vf21c(); virtual void vf220(); virtual void vf224();
    virtual void vf228(); virtual void vf22c(); virtual void vf230(); virtual void vf234();
    virtual void vf238(); virtual void vf23c();
    virtual void setLanguage(const CHBString &language);
    bool addJob(int job, const CHBString &parameter, const CNavStringList &parameters) __asm__("FUN_0856f980");

    CNavMediaDiagnosis *diagnosis() { return &m_diagnosis; }
    CSGErrorMemoryAppClientBase *errorMemory() { return &m_errorMemory; }

private:
    int m_4[509];
    CNavMediaDiagnosis m_diagnosis;
    int m_2044[36];
    CSGErrorMemoryAppClientBase m_errorMemory;
    char m_2192[4916 - 2188 - sizeof(CSGErrorMemoryAppClientBase)];
    CNavJobQueue *m_jobs;
};

class CNavJobTypeList {
public:
    const int &at(int index) const __asm__("FUN_0858b3bc");
    void append(const int &job) __asm__("FUN_0858ca34");
    void remove(int first, int last) __asm__("FUN_0858b428");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[3];
};

class CNavParameterList {
public:
    const CNavStringList &at(int index) const __asm__("FUN_0858b3f0");
    void append(const CNavStringList &parameters) __asm__("FUN_0858cbb8");
    void remove(int first, int last) __asm__("FUN_0858b488");

private:
    int m_0[4];
};

struct CWorkerThreadResult {
    CWorkerThreadResult();
    ~CWorkerThreadResult();

    int m_job;
    CSignatureData m_signature;
    CHBString m_crc;
    CNavStringList m_paths;
    int m_pathIndex;
    int m_isSuccessful;
};

class CCheckResultList {
public:
    CCheckResultList();
    ~CCheckResultList();

    void append(const int &result) __asm__("FUN_0858c2f4");
    void clear() __asm__("FUN_085898b8");

private:
    int m_0[4];
};

class CSoftwareDownloadClient {
public:
    void responseCheck(const CHBString &component, const CNavStringList &names, const CCheckResultList &results)
        __asm__("FUN_08588f10");
    void request(unsigned id, int isEnabled) __asm__("FUN_08607fc4");
    void registerComponent(const CHBString &component, int isActive, int a, int b) __asm__("FUN_08588ed8");
    void responsePrepared(const CHBString &component, int continueWithoutReset) __asm__("FUN_08588f44");
    void responseFinalized(const CHBString &component, int result) __asm__("FUN_08588f78");

private:
    int m_0[11];
};

class CNavPersistenceStore {
public:
    void requestReadArray(int device, long long key) __asm__("FUN_0858904c");
    void requestReadInt(int device, long long key) __asm__("FUN_08589018");
    void requestWriteInt(int device, long long key, int value) __asm__("FUN_08588fe0");

private:
    int m_0[14];
};

class CNavBuffer {
public:
    const char &at(int index) const __asm__("FUN_0832be04");
    int count() const { return m_count; }

private:
    int m_count;
};

class CPNavUpdateCtrl {
public:
    virtual void vf000(); virtual void vf004(); virtual void vf008(); virtual void vf00c();
    virtual void vf010(); virtual void vf014(); virtual void vf018();
    virtual void onDISK_ErrorUpdate(const int &error, const int &status);
    virtual void vf020();
    virtual void onDISK_InsertStateUpdate(const int &insertState, const int &status);
    virtual void vf028(); virtual void vf02c(); virtual void vf030(); virtual void vf034();
    virtual void vf038(); virtual void vf03c(); virtual void vf040(); virtual void vf044();
    virtual void vf048(); virtual void vf04c(); virtual void vf050(); virtual void vf054();
    virtual void vf058(); virtual void vf05c(); virtual void vf060(); virtual void vf064();
    virtual void vf068(); virtual void vf06c(); virtual void vf070(); virtual void vf074();
    virtual void vf078(); virtual void vf07c(); virtual void vf080(); virtual void vf084();
    virtual void vf088(); virtual void vf08c(); virtual void vf090(); virtual void vf094();
    virtual void vf098(); virtual void vf09c(); virtual void vf0a0(); virtual void vf0a4();
    virtual void vf0a8(); virtual void vf0ac(); virtual void vf0b0(); virtual void vf0b4();
    virtual void vf0b8(); virtual void vf0bc(); virtual void vf0c0(); virtual void vf0c4();
    virtual void vf0c8(); virtual void vf0cc(); virtual void vf0d0(); virtual void vf0d4();
    virtual void vf0d8(); virtual void vf0dc(); virtual void vf0e0(); virtual void vf0e4();
    virtual void vf0e8(); virtual void vf0ec(); virtual void vf0f0(); virtual void vf0f4();
    virtual void vf0f8(); virtual void vf0fc(); virtual void vf100(); virtual void vf104();
    virtual void vf108(); virtual void vf10c(); virtual void vf110(); virtual void vf114();
    virtual void vf118(); virtual void vf11c(); virtual void vf120(); virtual void vf124();
    virtual void vf128(); virtual void vf12c(); virtual void vf130(); virtual void vf134();
    virtual void vf138(); virtual void vf13c(); virtual void vf140(); virtual void vf144();
    virtual void vf148(); virtual void vf14c(); virtual void vf150(); virtual void vf154();
    virtual void vf158(); virtual void vf15c(); virtual void vf160(); virtual void vf164();
    virtual void vf168(); virtual void vf16c(); virtual void vf170(); virtual void vf174();
    virtual void vf178(); virtual void vf17c(); virtual void vf180(); virtual void vf184();
    virtual void vf188(); virtual void vf18c(); virtual void vf190(); virtual void vf194();
    virtual void vf198(); virtual void vf19c(); virtual void vf1a0(); virtual void vf1a4();
    virtual void vf1a8(); virtual void vf1ac(); virtual void vf1b0(); virtual void vf1b4();
    virtual void vf1b8(); virtual void vf1bc(); virtual void vf1c0(); virtual void vf1c4();
    virtual void vf1c8(); virtual void vf1cc(); virtual void vf1d0(); virtual void vf1d4();
    virtual void vf1d8(); virtual void vf1dc(); virtual void vf1e0(); virtual void vf1e4();
    virtual void vf1e8(); virtual void vf1ec(); virtual void vf1f0(); virtual void vf1f4();
    virtual void vf1f8(); virtual void vf1fc(); virtual void vf200(); virtual void vf204();
    virtual void vf208(); virtual void vf20c(); virtual void vf210(); virtual void vf214();
    virtual void vf218(); virtual void vf21c(); virtual void vf220(); virtual void vf224();
    virtual void vf228(); virtual void vf22c(); virtual void vf230(); virtual void vf234();
    virtual void vf238(); virtual void vf23c(); virtual void vf240(); virtual void vf244();
    virtual void vf248(); virtual void vf24c(); virtual void vf250(); virtual void vf254();
    virtual void vf258(); virtual void vf25c(); virtual void vf260(); virtual void vf264();
    virtual void vf268(); virtual void vf26c(); virtual void vf270(); virtual void vf274();
    virtual void vf278(); virtual void vf27c(); virtual void vf280(); virtual void vf284();
    virtual void vf288(); virtual void vf28c(); virtual void vf290(); virtual void vf294();
    virtual void vf298(); virtual void vf29c(); virtual void vf2a0(); virtual void vf2a4();
    virtual void vf2a8(); virtual void vf2ac(); virtual void vf2b0(); virtual void vf2b4();
    virtual void vf2b8(); virtual void vf2bc(); virtual void vf2c0();
    virtual void onCheckUpdate(const CPacketSelection &selection, const int &status);
    virtual void onPrepareUpdate(const CHBString &component, const int &status);
    virtual void onFinalizeUpdate(const CPacketSelection &selection, const int &status);
    virtual void vf2d0(); virtual void vf2d4(); virtual void vf2d8(); virtual void vf2dc();
    virtual void onAllMediaUpdate(const CMediaList &media, const int &status);
    virtual void vf2e4();
    virtual void onCriticalVoltageModeUpdate(const int &isCritical, const int &status);

    void startSwdlNotifications() __asm__("FUN_085890cc");
    void prepareWithoutResponseIfRegionChanged() __asm__("FUN_08589198");
    void sendFinalizeResult(int result) __asm__("FUN_085892f4");
    void finalizeUpdate(const CPacketSelection &selection, const int &status) __asm__("FUN_08589384");
    void updateCriticalVoltageMode(const int &isCritical, const int &status) __asm__("FUN_08589460");
    static int readLine(int file, char *line, int size) __asm__("FUN_08589554");
    const char *operationStateName(int state) __asm__("FUN_085898d4");
    int calculateStateOfOperation() __asm__("FUN_08589958");
    void prepareUpdate(const CHBString &component, const int &status) __asm__("FUN_08589d30");
    static void setLinkMapstylesDb(const CNavFileName &path) __asm__("FUN_0858a05c");
    static void changeDatabaseLink() __asm__("FUN_0858a25c");
    static void linkLvmTempFile() __asm__("FUN_0858a388");
    static void changeSDSImage(const CHBString &command) __asm__("FUN_0858a4bc");
    static int readLine(CHBString &line, int file) __asm__("FUN_0858a690");
    static int rewriteAciosFile(const CHBString &path) __asm__("FUN_0858a7c4");
    static int restoreAciosDbIni() __asm__("FUN_08589e7c");
    static void reportResult(const CWorkerThreadResult &result) __asm__("FUN_08588ac0");
    static int calculateAciosDbIniCrc(CHBString &crc) __asm__("FUN_08589f20");
    static int simulateDiskError(int isError) __asm__("FUN_0858ab68");
    static int simulateCriticalVoltage(int isNormal) __asm__("FUN_0858c000");
    static int simulateInsertState(int isError) __asm__("FUN_0858abb8");
    void setOption(const CHBString &option, int target) __asm__("FUN_08588fac");
    void startWorkerThreadFromQueue() __asm__("FUN_0858b500");
    void checkAccessResult(int pathIndex) __asm__("FUN_0858dc58");
    void setWorkerThreadResults(const CWorkerThreadResult &result) __asm__("FUN_0858e6d4");
    void updateNavState(const int &state, const int &status) __asm__("FUN_0858eae4");
    void processEvent(const CNavTimerEvent &event) __asm__("FUN_0858ec0c");
    void responseReadInt(int device, long long key, int value, const int &status) __asm__("FUN_0858d43c");
    void responseReadBuffer(int device, long long key, const CNavBuffer &data, const int &status)
        __asm__("FUN_0858ad8c");
    void setDtcStatus(int isAvailable, int isDamaged) __asm__("FUN_08589638");
    int hasAciosDbIni() __asm__("FUN_0858ab0c");
    void sendMediaInfoToHmi() __asm__("FUN_0858b8c0");
    void changeInstalledPath(const CHBString &path) __asm__("FUN_0858cfe0");
    void adjustPathToCheck(int pathIndex) __asm__("FUN_0858d218");
    void processEvent(const CHydraEvent &event) __asm__("FUN_0858da94");
    static void checkAccessToFile(const CHBString &name, const CNavStringList &paths, int &index) __asm__("FUN_0858b1a0");
    void requestGetDatabaseInformation(const int &medium) __asm__("FUN_0858bacc");
    void updateAllMedia(const CMediaList &media, const int &status) __asm__("FUN_0858cd9c");
    void setDtcForNewRegion() __asm__("FUN_0858af54");
    void checkMapStylesLink() __asm__("FUN_0858ac30");
    static void readSignatureFile(const CHBString &path, CSignatureData &data) __asm__("FUN_0858bf2c");
    void sendCheckResultsToSwdl(const CDBErrorList &errors) __asm__("FUN_0858c310");
    void checkUpdate(const CPacketSelection &selection, const int &status) __asm__("FUN_0858c7e0");
    void startWorkerThread(int job, const CHBString &parameter, const CNavStringList &parameters) __asm__("FUN_0858cbd4");
    void handleMediaChange() __asm__("FUN_0858ccf8");
    void checkMedia() __asm__("FUN_0858d874");
    void updateStateOfOperation() __asm__("FUN_0858d9e0");
    void readSignature(const CHBString &path) __asm__("FUN_0858d3ec");
    void reportCheckResults(const CDBErrorList &errors) __asm__("FUN_0858e064");
    void resultAutomaticCheck(CDBErrorBits errors, int state) __asm__("FUN_0858e088");
    void reportActivationResult(CDBErrorBits errors, int state) __asm__("FUN_0858e390");
    void reportAbort() __asm__("FUN_0858e418");
    void reportInstalledDB() __asm__("FUN_0858e474");
    void updateInsertState(const unsigned &insertState, const int &status) __asm__("FUN_0858e878");
    void updateDiskError(const int &error, const int &status) __asm__("FUN_0858e970");
    void reportInstallationResult(CDBErrorBits errors, int state) __asm__("FUN_0858f2f8");

    int isProductionMode() const { return m_productionMode != 0; }
    int isCrcCheckEnabled() const { return m_checker.m_isCheckEnabled; }
    int model() const { return m_model; }
    const CHBString &aciosCrc() const { return m_aciosCrc; }

private:
    int m_4[13];
    CSoftwareDownloadClient m_download;
    CNavPersistenceStore m_persistence;
    CHydraListener m_hydraListener;
    int m_navState;
    CNavUpdateListener *m_listener;
    int m_isDiskRequested;
    CHBTimer m_delayTimer;
    CHBTimer m_diskErrorTimer;
    CHBTimer m_hydraErrorTimer;
    CHBTimer m_insertStateTimer;
    CHBTimer m_ejectTimer;
    CHBTimer m_lowVoltageTimer;
    int m_isLowVoltageEject;
    CDBErrorBits m_errors;
    CHBString m_mapStyle;
    int m_model;
    int m_checkRetries;
    int m_316;
    int m_isWorkerRunning;
    int m_isMapStyleChanged;
    int m_isDiskMissing;
    int m_isRegionChanged;
    int m_336;
    int m_productionMode;
    int m_344;
    CNavStringList m_foundPaths;
    CNavStringList m_mediaPaths;
    int m_isVersionKnown;
    CNavJobTypeList m_jobs;
    CNavStringList m_jobParameters;
    CNavParameterList m_jobPaths;
    int m_432[3];
    int m_hasDiskError;
    int m_hasInsertError;
    CHydraClient *m_hydra;
    int m_hasHydraError;
    int m_isSwdlStarted;
    CPNavDBChecker m_checker;
    CHBString m_mediaPath;
    int m_isMediaPresent;
    int m_mediaState;
    int m_isMediaMissing;
    CHBString m_aciosCrc;
    int m_isCrcPending;
    CNavStringList m_reportedMedia;
    CHBString m_reportedPath;
    CMediaList m_allMedia;
};

#endif
