#ifndef CSWDLDEVCTRL_H
#define CSWDLDEVCTRL_H

#pragma interface

#include "CASWDownloadCtrlDataContainerClient.h"
#include "CSPSwdlDevCtrlDebug.h"
#include "CASWDLMetaInfoReader.h"
#include "CSWDLDevCtrlBase.h"
#include "CSwdlFileLineList.h"
#include "CSwdlEventClients.h"
#include "CSwdlTimer.h"
#include "CSGMostSubsystemClientBase.h"
#include "CSGOnOffClientBase.h"
#include "CSPHPersistenceClientBase.h"
#include "CSPHSwdlSelectionClientBase.h"
#include "CSPHTelephonyClientBase.h"

class CSPHOnOffClient : public CSGOnOffClientBase {
public:
    CSPHOnOffClient(const char *name);
    virtual ~CSPHOnOffClient();
    void requestSetSWDLMode(int mode) __asm__("FUN_08623794");
    void requestReboot(const int &reason) __asm__("FUN_08623760");
    void notify(unsigned attribute, int mode) __asm__("FUN_08769cf8");
};

class CSPHPersistenceClient : public CSPHPersistenceClientBase {
public:
    CSPHPersistenceClient(const char *name);
    virtual ~CSPHPersistenceClient();
    void notify(unsigned attribute, bool enable) __asm__("FUN_08718b30");
    void requestReadInt(int instance, long long key) __asm__("FUN_08589018");
    void requestReadString(int instance, long long key) __asm__("FUN_0858904c");
    void requestReadBuffer(int instance, long long key) __asm__("FUN_08623808");
};

class CSPHMostClient : public CSGMostSubsystemClientBase {
public:
    CSPHMostClient(const char *name);
    virtual ~CSPHMostClient();
    void notify(unsigned attribute, int mode) __asm__("FUN_08dd362c");
};

enum {
    RECEIVED_DISPLAY_UNITS = 0,
    RECEIVED_HARDWARE_INFO = 1,
    RECEIVED_CONNECTIONS = 2,
    RECEIVED_BOLO_MODE = 3,
    RECEIVED_MOST_STATE = 4,
    RECEIVED_REGION = 5,
};

struct CSwdlDisplayUnitFlags {
    bool m_frontVersion : 1;
    bool m_1 : 1;
    bool m_frontIndex : 1;
    bool m_leftVersion : 1;
    bool m_4 : 1;
    bool m_leftIndex : 1;
    bool m_rightVersion : 1;
    bool m_7 : 1;
    bool m_rightIndex : 1;
    bool m_frontConnected : 1;
    bool m_leftConnected : 1;
    bool m_rightConnected : 1;
};

struct CSwdlDisplayUnitPresence {
    bool m_front : 1;
    bool m_left : 1;
    bool m_right : 1;
};

union CSwdlDisplayUnitMask {
    unsigned m_value;
    CSwdlDisplayUnitFlags m_flags;
    CSwdlDisplayUnitPresence m_present;
};

struct CSwdlDeviceInfo {
    ~CSwdlDeviceInfo();

    CHBString m_name;
    CHBString m_device;
    int m_8[12];
};


class CSoftwareDownloadSelection {
public:
    CSoftwareDownloadSelection(const CHBString &name);
    virtual ~CSoftwareDownloadSelection();

private:
    int m_4[8];
};

class CSoftwareDownloadProgress {
public:
    CSoftwareDownloadProgress(const CHBString &name);
    virtual ~CSoftwareDownloadProgress();

private:
    int m_4[8];
};

class CSoftwareDownloadDeviceInfo {
public:
    CSoftwareDownloadDeviceInfo(const CHBString &name);
    virtual ~CSoftwareDownloadDeviceInfo();

private:
    int m_4[8];
};

class CSoftwareDownloadLogging {
public:
    CSoftwareDownloadLogging(const CHBString &name);
    virtual ~CSoftwareDownloadLogging();

private:
    int m_4[8];
};

class CSoftwareDownloadPresCtrl {
public:
    CSoftwareDownloadPresCtrl(const CHBString &name);
    virtual ~CSoftwareDownloadPresCtrl();

private:
    int m_4[8];
};

class CSoftwareDownloadHmi {
public:
    CSoftwareDownloadHmi(void *context);
    virtual ~CSoftwareDownloadHmi();

private:
    int m_4[6];
};

class CSwdlMostEventClient {
public:
    CSwdlMostEventClient();
    virtual ~CSwdlMostEventClient();
    virtual void onMostEvent();
    void subscribeMostEvents() __asm__("FUN_08623880");

private:
    int m_4[3];
};

class CSwdlDiagnosisSession {
public:
    CSwdlDiagnosisSession();
    virtual ~CSwdlDiagnosisSession();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();

private:
    int m_4[26];
};

class CSwdlClient {
public:
    CSwdlClient(const CHBString &name);
    ~CSwdlClient();
    void load() __asm__("FUN_08655154");

private:
    int m_0[7];
};

class CSwdlDeviceNameList {
public:
    ~CSwdlDeviceNameList();

private:
    int m_0[4];
};

class CSwdlDeviceTypeList {
public:
    CSwdlDeviceTypeList();
    ~CSwdlDeviceTypeList();
    void append(const int &type) __asm__("FUN_0862b80c");

private:
    int m_0[4];
};

class CSPHSWDownloadStubDebug {
public:
    CSPHSWDownloadStubDebug();
    virtual ~CSPHSWDownloadStubDebug();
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
    virtual void setDeviceInfo(const CSwdlDeviceInfo &info);
    virtual void setReleaseSelected(int selected);
    virtual void v25();
    virtual void setDmState(const int &state);
    virtual void v27();
    virtual void responseDownloadResult(const int &result);
    virtual void v29();
    virtual void responseUpdateDlError(const CHBString &device, const int &error, const int &detail,
                                       const CHBString &text, int button);

    void setDeviceTypes(const CSwdlDeviceTypeList &names) __asm__("FUN_086346d4");
    void reportDmState(const int &state) __asm__("FUN_08633e08");
    void requestStartSwUpdate() __asm__("FUN_086340f8");
    void setDeviceNames(const CSwdlDeviceNameList &names) __asm__("FUN_086347e8");
    void setReleaseNames(const CSwdlStringList &names) __asm__("FUN_086345e0");
    void requestSetDlServer(const CHBString &server) __asm__("FUN_08634024");
    void requestRestartHU() __asm__("FUN_086343c0");
    void requestSetRelease(const CHBString &release) __asm__("FUN_086340a0");
    void requestSetDeviceInfo(const CSwdlDeviceInfo &info) __asm__("FUN_08634434");

    int m_4[75];
};

class CSwdlRequestGuard {
public:
    CSwdlRequestGuard(const CHBString &name);
    ~CSwdlRequestGuard();

private:
    CHBString m_name;
};

class CSWDLDevCtrl : public CSWDLDevCtrlBase,
                     public CSPHSWDownloadStubDebug,
                     public CSPHOnOffClient,
                     public CSwdlVersionEventClient,
                     public CSwdlTimerListener,
                     public CASWDLMetaInfoListener,
                     public CSwdlDiagnosisSession,
                     public CSPSwdlDevCtrlDebug,
                     public CSwdlMostEventClient,
                     public CSPHSwdlSelectionClientBase,
                     public CSPHPersistenceClient,
                     public CSPHMostClient,
                     public CSPHTelephonyClientBase {
public:
    CSWDLDevCtrl(void *context);
    virtual ~CSWDLDevCtrl();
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

    void setDownloadState(const int &state, bool force) __asm__("FUN_08625ecc");
    void downloadStarted() __asm__("FUN_08625f00");
    void processDownloadEvent(const CSwdlVersionEvent &event) __asm__("FUN_08625f78");
    void readMetaInfo() __asm__("FUN_08625310");
    void retryReadMetaInfo(bool retry) __asm__("FUN_0862437c");
    void fileSystemReady(bool ready) __asm__("FUN_08625368");
    void notifyPersistence(bool enable) __asm__("FUN_08624930");
    void reportActiveDevices() __asm__("FUN_086258c4");
    void requestSetDlServer(const CHBString &server) __asm__("FUN_08626084");
    void requestSetRelease(const CHBString &release) __asm__("FUN_08627c64");
    void requestSetDownloadMode(const int &mode) __asm__("FUN_08623b34");
    void requestReboot(const int &reason) __asm__("FUN_086242c4");
    void requestRestartHU() __asm__("FUN_086239c8");
    void resumeDownload() __asm__("FUN_0862c01c");
    void selectConfiguredFiles() __asm__("FUN_08628b64");
    int setSelectionForFile(const CHBString &line) __asm__("FUN_08628738");
    void onMostNetworkState(const int &state, const int &validity) __asm__("FUN_08625204");
    void onBoloMode(const int &mode, const int &validity) __asm__("FUN_086249b4");
    void requestSystemInfo() __asm__("FUN_086245f4");
    void finishDownload() __asm__("FUN_0862bfbc");
    void connectToDisplayUnits() __asm__("FUN_08624510");

    void onRegionCode(int instance, long long key, int region, const int &error) __asm__("FUN_08624820");
    int checkLoadClient(const CSwdlString &file, unsigned client, const CSwdlString &name) __asm__("FUN_08624b20");
    int isClientSupported(const CSwdlString &name) __asm__("FUN_08624ac0");
    int needsBoloMode(const CHBString &device) __asm__("FUN_086243e0");
    int isDevicePending() __asm__("FUN_08627f4c");
    int isBoloDevicePending() __asm__("FUN_08628060");
    int isApplicationMissing(const CHBString &line) __asm__("FUN_08625400");
    void requestSaveCurrentConfiguration(const int &medium) __asm__("FUN_0862c820");
    void reportError(const CHBString &text) __asm__("FUN_08625548");
    int areDevicesConnected() __asm__("FUN_0862907c");
    void waitForDevices() __asm__("FUN_08629364");
    void readUpdateFile() __asm__("FUN_08629d74");
    int determinePhase() __asm__("FUN_08629fe0");
    void eraseFpga() __asm__("FUN_08624070");
    void setProductionMode(const int &enable) __asm__("FUN_0862417c");
    void readReleases() __asm__("FUN_08629ab0");
    void saveUpdateFile() __asm__("FUN_086252b4");
    int resetDoneDevices() __asm__("FUN_08627148");
    void markDevicesDone() __asm__("FUN_08627528");
    void markBoloDevicesDone(int, int) __asm__("FUN_086278c4");
    int isDeviceConnected(const CHBString &device) __asm__("FUN_08628c40");
    void downloadFinished() __asm__("FUN_0862a120");
    void loadBluetoothClient() __asm__("FUN_08624c6c");
    void loadClients() __asm__("FUN_08624ca8");
    int parseVersion(const CHBString &text, int &version) __asm__("FUN_08625854");
    void onPersistenceString(int instance, long long key, const CHBString &value, const int &error)
        __asm__("FUN_08625970");
    void onPersistenceBuffer(int instance, long long key, const CSwdlBuffer &data, const int &error)
        __asm__("FUN_08628188");
    void processTimer(int timer) __asm__("FUN_0862951c");
    void onDownloadEvent(const CSwdlVersionEvent &event) __asm__("FUN_0862c108");
    void requestStartSwUpdate() __asm__("FUN_0862a4cc");
    int isChecksumValid() __asm__("FUN_08627d70");
    void requestSetDeviceInfo(const CSwdlDeviceInfo &info) __asm__("FUN_08627004");
    void createPresentationControls() __asm__("FUN_08626394");
    CHBString deviceName(int device) __asm__("FUN_08626168");
    void collectVersions(CHBString &name, int device, int &state, CSwdlStringList &modules, CSwdlIntList &current,
                         CSwdlIntList &target) __asm__("FUN_0862ad40");
    void requestGetDevices() __asm__("FUN_0862acf8");
    void requestGetDeviceName(const int &device) __asm__("FUN_086262c0");
    void requestGetModules(const unsigned char &device) __asm__("FUN_0862b64c");
    void requestGetVersions(const unsigned char &device, const unsigned char &module) __asm__("FUN_0862b3e0");
    void requestGetVersionsForDevice(const int &device) __asm__("FUN_0862b13c");

private:
    CASWDLMetaInfoReader m_reader;
    int m_3ec[32];
    CSoftwareDownloadSelection *m_selection;
    CSoftwareDownloadProgress *m_progress;
    CSoftwareDownloadDeviceInfo *m_deviceInfo;
    CSoftwareDownloadLogging *m_logging;
    CSoftwareDownloadPresCtrl *m_presCtrl;
    CSoftwareDownloadPresCtrl *m_480;
    CSoftwareDownloadHmi *m_hmi;
    CHBString m_488;
    CSwdlTimer m_retryTimer;
    CSwdlTimer m_mostTimer;
    CSwdlTimer m_startupTimer;
    CSwdlTimer m_timer4bc;
    CSwdlTimer m_eraseTimer;
    CSwdlTimer m_regionTimer;
    CSwdlTimer m_timer4ec;
    CSwdlTimer m_downloadTimer;
    int m_eraseResult;
    unsigned char m_phase;
    unsigned char m_reconnects;
    CSwdlStringList m_lines;
    unsigned char m_retries;
    int m_useServer;
    CSwdlStringList m_releasePaths;
    CSwdlStringList m_releaseNames;
    int m_loadedClients;
    unsigned m_received;
    CSwdlDisplayUnitMask m_displayUnits;
    CSwdlClient m_telephoneClient;
    CSwdlClient m_inicClient;
    CSwdlClient m_gpsClient;
    CSwdlClient m_displayUnitClient;
    CSwdlClient m_mainUnitClient;
    CSwdlClient m_iocClient;
    CSwdlClient m_dvdClient;
    int m_importedFile;
    CHBString m_errorText;
    int m_624;
    int m_importStarted;
};

CSwdlStringList collectDevices() __asm__("FUN_0862abcc");
CSwdlIntList collectModuleVersions(const unsigned char &device, const unsigned char &module) __asm__("FUN_0862b200");
CSwdlStringList collectModules(const unsigned char &device, CSwdlByteList &instances) __asm__("FUN_0862b43c");

#endif
