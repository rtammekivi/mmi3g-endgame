#ifndef CONOFFPRESCTRL_H
#define CONOFFPRESCTRL_H

#include "CHBTrace.h"
#include "CHBString.h"
#include "CStarterHandler.h"

extern const CHBTraceInfo tiRebootSystem __asm__("d_09d01c14");
extern const CHBTraceInfo tiPowerState __asm__("d_09d01d04");
extern const char sRebootSystem[] __asm__("s_096a816c");
extern const CHBTraceInfo tiStartNetwork __asm__("d_09d01d1c");
extern const char sStartNetworkFailed[] __asm__("s_096a6e98");
extern const char sStartNetworkOk[] __asm__("s_096a6ed0");
extern const CHBTraceInfo tiNaviShutdown __asm__("d_09d01d64");

extern const CHBTraceInfo tiStoreProfile __asm__("d_09d01ce0");
extern const char sStoreProfile[] __asm__("s_096a7f8c");
extern const char sOnOffPresCtrl[] __asm__("s_096a6e40");
extern const CHBTraceInfo tiProfileData __asm__("d_09d01cd4");
extern const char sProfileData[] __asm__("s_096a7fac");
extern const CHBTraceInfo tiGeneralData __asm__("d_09d01cc8");
extern const char sGeneralData[] __asm__("s_096a7ffc");
extern const CHBTraceInfo tiCountryWritten __asm__("d_09d01d70");
extern const char sCountryWritten[] __asm__("s_096a7304");

extern const CHBTraceInfo tiChildDied __asm__("d_09d01bc0");
extern const char sChildDiedLine[] __asm__("s_096a6ff8");
extern const char sChildDied[] __asm__("s_096a7018");
extern const CHBTraceInfo tiNetworkReady __asm__("d_09d01d10");

struct FILE;
extern FILE hbStderr __asm__("d_09a61720");
int hbFprintf(FILE *f, const char *fmt, ...) __asm__("FUN_0804a7f0");
int hbGetPid() __asm__("FUN_0808085c");
void hbExit(int code) __asm__("FUN_0806b224");
void stopWorker(int worker) __asm__("FUN_0876bb20");

class CListener {
public:
    CListener();
    virtual ~CListener();
    virtual void v2();
    virtual void v3();
    virtual void notify(void *what);
    virtual void uptimeRead(void *uptime);
    virtual void setPowerState(const int &state);
    virtual void v7();
    virtual void v8();
    virtual void setProductionMode(int mode);
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    int m_4[52];
};

extern const CHBTraceInfo tiShutdownCallback __asm__("d_09d01d4c");
extern const char sShutdownCallbackNok[] __asm__("s_096a758c");
extern const char sFinalShutdown[] __asm__("s_096a75d0");
extern const CHBTraceInfo tiProductionMode __asm__("d_09d01cf8");
extern const char sProductionMode[] __asm__("s_096a81b4");

extern const CHBTraceInfo tiTimerEvent __asm__("d_09d01c68");
extern const char sBEMBreakdownTimer[] __asm__("s_096a7c14");
extern const char sStartupTimer[] __asm__("s_096a7c4c");
extern const CHBTraceInfo tiStartNetworkRequest __asm__("d_09d01df4");

class CTimerClient {
public:
    CTimerClient();
    virtual ~CTimerClient();
    virtual void onEvent();
    int m_4[3];
};

class CHBTimer {
public:
    CHBTimer(CTimerClient *client);
    ~CHBTimer();
    void stop() __asm__("FUN_08094a38");
    void start(int ms, int singleShot) __asm__("FUN_08094afc");
    int operator==(const CHBTimer &timer) const __asm__("FUN_080949b0");
    int isActive() const { return m_0[3] != 0; }

private:
    int m_0[4];
};

class CSGEvent {
public:
    int m_0[5];
    const CHBTimer *timer;
};

class CMOSTClientHead {
public:
    virtual ~CMOSTClientHead();
    virtual void onMessage();
    int m_4[3];
};

class CMOSTListener {
public:
    virtual ~CMOSTListener();
    virtual void notify1();
    virtual void notify2();
};

class COnOffProxy : public CMOSTClientHead, public CMOSTListener {
public:
    COnOffProxy(const char *context);
    virtual ~COnOffProxy();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void notify1();
    virtual void notify2();
    int init(int a) __asm__("FUN_088d76d8");
    int request(int a, int b) __asm__("FUN_088d7718");
    int m_broker;
    int m_24;
};

void sendBreakdownState(int what, int a, int b) __asm__("FUN_09027960");
void startupTimerExpired() __asm__("FUN_088de32c");

extern const CHBTraceInfo tiCountryRead __asm__("d_09d01d88");
extern const CHBTraceInfo tiPersistenceEvent __asm__("d_09d01a6c");
extern const char sUnexpectedEvent[] __asm__("s_096a6304");
extern const char sPersistenceNok[] __asm__("s_096a6404");

struct CSPHPersistenceData {
    CSPHPersistenceData();
    CSPHPersistenceData(const CSPHPersistenceData &other);
    ~CSPHPersistenceData();
    void append(const unsigned char &v) __asm__("FUN_0832bf24");
    void resize(int n, const unsigned char &v) __asm__("FUN_0837d72c");
    int m_0[4];
};

struct CSystemInfo {
    CSystemInfo();
    ~CSystemInfo();
    void received(int id, const CSPHPersistenceData &data) __asm__("FUN_088e6b38");
    const CHBString &trainName() const __asm__("FUN_088e69c8");
    const CHBString &releaseName() const __asm__("FUN_088e69d8");
    const int &majorVersion() const __asm__("FUN_088e69ea");
    const int &minorVersion() const __asm__("FUN_088e69fc");
    const int &buildNumber() const __asm__("FUN_088e6a0e");
    int m_0[11];
};

extern const CHBTraceInfo tiPersistencyAdmin __asm__("d_09d01c74");
extern const char sFullyOperableTrue[] __asm__("s_096a7b04");
extern const char sFullyOperableFalse[] __asm__("s_096a7b5c");
extern const char sFullyOperableWrong[] __asm__("s_096a7bb8");
extern const CHBTraceInfo tiNaviEvent __asm__("d_09d01b9c");
extern const char sNavShutdownOk[] __asm__("s_096a7a90");
extern const char sNavShutdownTimeout[] __asm__("s_096a7ac8");

struct SOnOffEvent;

struct CCarService {
    char pad[100];
    int m_message;
    char pad2[288 - 104];
    int state;
    const int &message() const { return m_message; }
    void request(int id, struct CCarServiceClient *client) __asm__("FUN_09162360");
};

struct SPersistencyAdmin {
    char pad[148];
    int state;
    char pad2[196 - 152];
    int operable;
};

struct SNaviStatus {
    char pad[100];
    int m_shutdownStatus;
    const int &shutdownStatus() const { return m_shutdownStatus; }
};

class CNaviSubSystem {
public:
    CNaviSubSystem(const char *name);
    virtual ~CNaviSubSystem();
    virtual void onEvent();
    void processEvent(const SOnOffEvent *e) __asm__("FUN_08df6574");
    void start() __asm__("FUN_08df65c8");
    int m_4[3];
    SNaviStatus *naviStatus;
    int m_20[2];
};

extern const CHBTraceInfo tiPersistenceDone __asm__("d_09d01db8");
extern const char sStorePersistency[] __asm__("s_096a71a0");
extern const char sPersistenceCount[] __asm__("s_096a71d4");
extern const CHBTraceInfo tiHMIReady __asm__("d_09d01c20");
extern const char sHMIReady[] __asm__("s_096a8148");

extern const CHBTraceInfo tiKill __asm__("d_09d01bb4");
extern const char sKill[] __asm__("s_096a7198");

const char **hbThreadNames(unsigned *count) __asm__("FUN_080529e0");
int hbStrlen(const char *s) __asm__("FUN_0804cc08");
int hbMemcmp(const void *a, const void *b, int n) __asm__("FUN_0804b44c");
int hbKillThread(unsigned short id) __asm__("FUN_080836a4");

extern const CHBTraceInfo tiStoreUptime __asm__("d_09d01ddc");

struct CTime {
    CTime(int a, int b);
    ~CTime();
    int m_0[2];
};

struct SClockDate {
    SClockDate();
    ~SClockDate();
    unsigned char year;
    unsigned char month;
    unsigned char day;
};

struct SClockTime {
    SClockTime();
    ~SClockTime();
    unsigned char hour;
    unsigned char minute;
    unsigned char second;
    int extra;
};

struct CUptime {
    CUptime();
    CUptime(const CTime &time, int start, int elapsed);
    ~CUptime();
    CSPHPersistenceData toData() const __asm__("FUN_0876d3d8");
    void update(SClockTime *time, SClockDate *date) __asm__("FUN_0876d014");
    CHBString toString() const __asm__("FUN_0876d1a4");
    void fromData(const CSPHPersistenceData &data) __asm__("FUN_0876d348");
    int start;
    int elapsed;
    int m_8[2];
};

int uptimeElapsed(int *start) __asm__("FUN_088e6a4c");

extern const CHBTraceInfo tiDumpUptime __asm__("d_09d01cb0");
extern const char sCurrentUptime[] __asm__("s_096a810c");
extern const char sUptimeLine[] __asm__("s_096a8128");
extern const char sLastUptime[] __asm__("s_096a8130");

extern const CHBTraceInfo tiVersion __asm__("d_09d01ba8");
extern const char sTrainName[] __asm__("s_096a8574");
extern const char sReleaseVersion[] __asm__("s_096a8584");

extern const CHBTraceInfo tiPackageState __asm__("d_09d01be4");
extern const char sParkHdd[] __asm__("s_096a6f00");
extern const char sMemIfs[] __asm__("s_096a6f3c");
extern const char sStopEject[] __asm__("s_096a6f78");
extern const char sStartEject[] __asm__("s_096a6fb8");
extern const CHBTraceInfo tiBtShutdown __asm__("d_09d01d58");
extern const char sBtShutdownNok[] __asm__("s_096a74c0");
extern const char sBtShutdownOk[] __asm__("s_096a7500");
extern const char sBtShutdownFailed[] __asm__("s_096a7520");
extern const char sFinalShutdownBt[] __asm__("s_096a7540");

struct CBtListener;

struct SBtShutdown {
    char pad[192];
    int failed;
    void registerAttribute(unsigned id, CBtListener *listener) __asm__("FUN_0913982c");
    int requestShutdown(CBtListener *listener) __asm__("FUN_09139b30");
};

struct CPlayer;
struct CPlayerListener;
CPlayer *findPresCtrl(const char *name) __asm__("FUN_0918b5b0");
int addPlayerListener(CPlayer *player, CPlayerListener *listener) __asm__("FUN_0918b6c8");
void registerPlayerAttribute(CPlayer *player, unsigned id, CPlayerListener *listener) __asm__("FUN_0918b624");
void activatePlayer(CPlayer *player) __asm__("FUN_0918b6a0");
int hbOpen(const char *path, int flags, ...) __asm__("FUN_0804cc5c");
int hbClose(int fd) __asm__("FUN_0804d12c");
int hbTouch(const char *path) __asm__("FUN_085d0a90");

extern const CHBTraceInfo tiDbDeleteFlag __asm__("d_09d01dd0");
extern const char sMMEPlayerPresCtrl[] __asm__("s_096a7d80");
extern const char sWritingDbDeleteFlag[] __asm__("s_096a804c");
extern const char sDbDeleteFlagPath[] __asm__("s_096a7ec4");
extern const char sDbDeleteFlagFailed[] __asm__("s_096a80b8");
extern const CHBTraceInfo tiFinalShutdown __asm__("d_09d01cbc");
extern const char sProperShutdownPath[] __asm__("s_096a8218");
extern const char sStartingBtShutdown[] __asm__("s_096a8238");
extern const char sNoBtComponent[] __asm__("s_096a8284");

extern const CHBTraceInfo tiWatchdogWarning __asm__("d_09d01bd8");
extern const char sWatchdogWarningLine[] __asm__("s_096a7038");
extern const char sWatchdogWarning[] __asm__("s_096a707c");
extern const char sWatchdogWarnDump[] __asm__("s_096a70bc");

struct SThreadInfo {
    unsigned short tid;
    int pad0;
    int osThread;
    int pid;
    int pad[2];
    const char *processName;
    char name[1];
};

struct SThreadArray {
    int pad;
    int count;
};

struct CThreadList {
    ~CThreadList();
    SThreadInfo *at(int i) __asm__("FUN_08082314");
    int count() const { return m_array ? m_array->count : 0; }
    int m_0[24];
    SThreadArray *m_array;
};

CThreadList hbThreadList() __asm__("FUN_0806b250");
void hbErrorLog(int a, int level, const char *fmt, ...) __asm__("FUN_08082e60");
int hbSystem(const char *cmd) __asm__("FUN_085d08d4");

extern const CHBTraceInfo tiThreadTerminated __asm__("d_09d01bcc");
extern const char sThreadTerminatedLine[] __asm__("s_096a70e4");
extern const char sThreadTerminated[] __asm__("s_096a7128");
extern const char sWatchdogTimeoutDump[] __asm__("s_096a716c");

extern const CHBTraceInfo tiSoundEvent __asm__("d_09d01d34");
extern const char sSoundEvent[] __asm__("s_096a7478");
extern const char sSoundEventState[] __asm__("s_096a7498");

struct SSoundStatus {
    char pad[232];
    int event;
    char pad2[396 - 236];
    int state;
};

struct SVersion {
    unsigned short major;
    unsigned short minor;
};

struct SDataList {
    int pad[4];
    int m_size;
    int size() const { return m_size; }
};

class CPersistence {
public:
    CPersistence();
    virtual ~CPersistence();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void storeGeneral(const CHBString &owner);
    virtual void storeProfile(const CHBString &owner);
    virtual void v10();
    virtual void v11();
    int m_4[26];
};

struct CPersistenceBroker {
    char pad[128];
    int m_state;
    int pad1[4];
    int m_type;
    int m_key;
    int pad2;
    int m_pending;
    int m_intValue;
    CSPHPersistenceData data;
    const int &pending() const { return m_pending; }
    const int &intValue() const { return m_intValue; }
    const int &key() const { return m_key; }
    const int &type() const { return m_type; }
    void requestWriteInt(int nameSpace, long long key, int value) __asm__("FUN_08719684");
    void requestWriteData(int nameSpace, long long key, const CSPHPersistenceData &data) __asm__("FUN_08719c9c");
    void request(unsigned id, struct CPersistenceClient *c) __asm__("FUN_087195f0");
    void requestReadInt(int nameSpace, long long key) __asm__("FUN_087196d0");
    void requestReadData(int nameSpace, long long key) __asm__("FUN_08719718");
};

struct SOnOffEvent {
    int pad[6];
    int type;
    unsigned id;
    const unsigned &getId() const { return id; }
    const int &getType() const { return type; }
};

class COnOffOwner;

struct COnOffFSM {
    COnOffFSM(COnOffOwner *owner);
    ~COnOffFSM();
    void trigger(int event) __asm__("FUN_088e0824");
    void shutdown() __asm__("FUN_088e4c64");
    void powerOn() __asm__("FUN_088e4b88");
    void naviShutdownDone() __asm__("FUN_088e0de8");
    void productionModeOn() __asm__("FUN_088e0518");
    void setBreakdown(int on) __asm__("FUN_088e2bb0");
    int isSoundActive() __asm__("FUN_088e2cd0");
    void setSound(int on, int a) __asm__("FUN_088e2c2c");
    void productionModeOff() __asm__("FUN_088e06e0");
    void start() __asm__("FUN_088e587c");
    void activateRearCam() __asm__("FUN_088e0e94");
    void cancelRearCam() __asm__("FUN_088e0ee8");
    void traceAttributes() __asm__("FUN_088e4368");
    int m_0[177];
};

class CPowerStateListener {
public:
    CPowerStateListener();
    virtual ~CPowerStateListener();
    virtual void v2();
    virtual void v3();
    virtual void setPowerState(const int &state);
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    int m_4[28];
};

class COnOffOwner {
public:
    COnOffOwner();
    virtual ~COnOffOwner();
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
    int m_4[46];
};

class CPresCtrlBase {
public:
    CPresCtrlBase();
    virtual ~CPresCtrlBase();
    int m_4[4];
};

class CStartupListener {
public:
    CStartupListener();
    virtual ~CStartupListener();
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
    int m_4[52];
};

class CDevCtrlListener {
public:
    CDevCtrlListener();
    virtual ~CDevCtrlListener();
    virtual void onEvent();
    int m_4[3];
};

class CPersistenceClient {
public:
    CPersistenceClient();
    virtual ~CPersistenceClient();
    virtual void onEvent();
    int m_4[3];
};

class CKeyPanelListener {
public:
    CKeyPanelListener();
    virtual ~CKeyPanelListener();
    virtual void onEvent();
    int m_4[3];
};

class CBtListener {
public:
    CBtListener();
    virtual ~CBtListener();
    virtual void onEvent();
    int m_4[3];
};

class CTelephonyListener {
public:
    CTelephonyListener();
    virtual ~CTelephonyListener();
    virtual void onEvent();
    int m_4[3];
};

class CPhoneListener {
public:
    CPhoneListener();
    virtual ~CPhoneListener();
    virtual void onEvent();
    int m_4[3];
};

class CSoundListener {
public:
    CSoundListener();
    virtual ~CSoundListener();
    virtual void onEvent();
    int m_4[3];
};

class CAttributeListener {
public:
    CAttributeListener();
    virtual ~CAttributeListener();
    virtual void onEvent();
    int m_4[3];
};

class CCarServiceClient {
public:
    CCarServiceClient();
    virtual ~CCarServiceClient();
    virtual void onEvent();
    int m_4[3];
};

class CKombiListener {
public:
    CKombiListener();
    virtual ~CKombiListener();
    virtual void onEvent();
    int m_4[3];
};

class CPersistencySysListener {
public:
    CPersistencySysListener();
    virtual ~CPersistencySysListener();
    virtual void onEvent();
    int m_4[3];
};

class CHddListener {
public:
    CHddListener();
    virtual ~CHddListener();
    virtual void onEvent();
    int m_4[3];
};

class CPlayerListener {
public:
    CPlayerListener();
    virtual ~CPlayerListener();
    virtual void onEvent();
    int m_4[3];
};

struct CAttributeNotifier;
void registerAttribute(CAttributeNotifier *n, unsigned id, CAttributeListener *listener) __asm__("FUN_0915e2c4");

struct CAttributeNotifier;
void addAttributeListener(CAttributeNotifier *n, unsigned id, CAttributeListener *l) __asm__("FUN_0915e2b0");
struct CKombi;
void registerKombiAttribute(CKombi *k, unsigned id, CKombiListener *l) __asm__("FUN_091579a4");
struct CSound;
void registerSoundAttribute(CSound *s, unsigned id, CSoundListener *l) __asm__("FUN_091acec4");
struct CHdd;
void registerHddAttribute(CHdd *h, unsigned id, CHddListener *l) __asm__("FUN_0852bd30");

struct CClientRegistry {
    void add(const CHBString &name) __asm__("FUN_08529688");
};

struct COnOffDevCtrl {
    void setPowerState(const int &state) __asm__("FUN_0876b8d0");
    void setMode(const int &mode) __asm__("FUN_0876b898");
    void setSpecial(const int &mode) __asm__("FUN_0876b9b8");
    void request(unsigned id, CDevCtrlListener *l) __asm__("FUN_0876b728");
};

struct SHddConditions {
    int temperature;
    int height;
    int pad;
    int detached;
};

struct SHddStatus {
    char pad[104];
    int m_state;
    char pad2[0x1a8 - 108];
    SHddConditions conditions;
    const int &state() const { return m_state; }
};

struct CDomainHandler;

struct SDevCtrlStatus {
    char pad[108];
    int systemState;
    char pad2[124 - 112];
    unsigned char hwSample;
    unsigned char hwVariant;
    char pad3[2];
    int iocBoloMode;
    char pad4[148 - 132];
    int m_148;
    char pad5[164 - 152];
    int systemStateState;
    char pad6[180 - 168];
    int hwSampleState;
    int hwVariantState;
    int iocBoloModeState;
    char pad7[208 - 192];
    int m_208State;
    const int &getSystemState() const { return systemState; }
    const int &getIocBoloMode() const { return iocBoloMode; }
    const int &getIocBoloModeState() const { return iocBoloModeState; }
    const int &get148() const { return m_148; }
    const int &get208State() const { return m_208State; }
};

struct CDSIPresCtrl;
struct CKeyPanel;
struct CTelephony;
struct CPhone;
struct CTimeService;

struct COnOffPresCtrl : COnOffOwner, CPresCtrlBase, CListener, CPowerStateListener, CStartupListener, COnOffProxy,
                        CPersistence, CNaviSubSystem, CDevCtrlListener, CPersistenceClient, CKeyPanelListener,
                        CBtListener, CTelephonyListener, CPhoneListener, CSoundListener, CAttributeListener,
                        CCarServiceClient, CKombiListener, CPersistencySysListener, CPackageListener, CTimerClient,
                        CHddListener, CPlayerListener {
    COnOffPresCtrl();
    virtual void v13();
    virtual ~COnOffPresCtrl();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void resetHdd();
    virtual void v19();
    virtual void clockChanged();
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
    CListener *listener() { return this; }
    union {
        int worker;
        SDevCtrlStatus *devCtrlStatus;
        COnOffDevCtrl *devCtrl;
    };
    CDSIPresCtrl *dsi;
    CPersistenceBroker *broker;
    SPersistencyAdmin *persistencyAdmin;
    CClientRegistry *clients;
    CKeyPanel *keyPanel;
    SBtShutdown *btShutdown;
    CTelephony *telephony;
    CPhone *phone;
    union {
        SSoundStatus *soundStatus;
        CSound *sound;
    };
    CAttributeNotifier *notifier;
    CCarService *carService;
    CKombi *kombi;
    CTimeService *timeService;
    union {
        CHdd *hdd;
        SHddStatus *hddStatus;
    };
    CPlayer *player;
    COnOffFSM fsm;
    CHBTimer breakdownTimer;
    int breakdownTimeout;
    CHBTimer startupTimer;
    int startupTimeout;
    CUptime currentUptime;
    CUptime lastUptime;
    int networkMode;
    int pendingPersistence;
    unsigned char m_1992;
    short m_1994;
    int iocBoloMode;
    unsigned char hwSample;
    unsigned char hwVariant;
    char pad19[2008 - 2002];
    CDomainHandler *domainHandler;
    int memIfsState;
    int parkHddState;
    int startEjectState;
    int stopEjectState;
    SClockDate date;
    SClockTime time;
    int networkPending;
    int networkUp;
    int networkReady;
    int pad9;
    int breakdown;
    int carServiceRequested;
    CSystemInfo systemInfo;
    int pad16;
    int ircDeviceId;
    int ircFunctionId;
    int racDeviceId;
    int hddLastState;
    int hddReady;
    int hddResetDone;
    int btPresent;
    int btShutdownDone;
    int clock[6];
    int pad20;
    int validPad[4];
    int validTime;
    int validDate;
    void responseRead(int result, int id) __asm__("FUN_088da620");
    void processPersistenceEvent(const SOnOffEvent *e) __asm__("FUN_088d71c0");
    void processPersistencyAdminEvent(const SOnOffEvent *e) __asm__("FUN_088d91d4");
    void processTelephonyStatesEvent(const SOnOffEvent *e) __asm__("FUN_088d8988");
    void processMmeEvent(const SOnOffEvent *e) __asm__("FUN_088d955c");
    void processNaviSubSystemEvent(const SOnOffEvent *e) __asm__("FUN_088d9124");
    void handlePersistenceDone(int count) __asm__("FUN_088d80ec");
    void storeUptime() __asm__("FUN_088da4dc");
    void traceVersion(int release) __asm__("FUN_088da318");
    int getPackageState(int package) __asm__("FUN_088d7cf8");
    void processBtShutdown(const SOnOffEvent *e) __asm__("FUN_088d8828");
    void watchdogWarning(int tid) __asm__("FUN_088d7e34");
    void processSoundEvent(const SOnOffEvent *e) __asm__("FUN_088d8728");
    void threadTerminated(int tid) __asm__("FUN_088d7f3c");
    static int killThread(const char *name) __asm__("FUN_088d8048");
    void requestSetPowerState(const int &state) __asm__("FUN_088d9d4c");
    void persistenceStored() __asm__("FUN_088d6e58");
    void persistenceRestored() __asm__("FUN_088d6b5c");
    void startNetwork() __asm__("FUN_088d77fc");
    void processTimerEvent(const CSGEvent &ev) __asm__("FUN_088d927c");
    void childProcessDied(int pid) __asm__("FUN_088d7dac");
    void checkNetworkReady() __asm__("FUN_088d9c74");
    void dumpUptime() __asm__("FUN_088d9988");
    void processShutdownCallback(const SOnOffEvent *e) __asm__("FUN_088d88f8");
    void requestSetProductionMode(const int &mode) __asm__("FUN_088d9df8");
    void requestStoreProfilePersistency() __asm__("FUN_088d96a4");
    void requestProfileData(const unsigned char &setId, const SVersion &version, const SDataList &data) __asm__("FUN_088d972c");
    void requestGeneralData(const unsigned char &setId, const SVersion &version, const SDataList &data) __asm__("FUN_088d97b0");
    void responseWrite(int result, int id) __asm__("FUN_088d8314");
    void requestRebootSystem() __asm__("FUN_088d9bac");
    void requestShutdown() __asm__("FUN_088d9cf8");
    void responseStartNetwork(bool success) __asm__("FUN_088d7c8c");
    void processNaviEvent(const SOnOffEvent *e) __asm__("FUN_088d90b0");
    void processHddEvent(const SOnOffEvent *e) __asm__("FUN_088d935c");
    void responseInitNetwork(bool success) __asm__("FUN_088d7854");
    void processPersistenceResult(const SOnOffEvent *e) __asm__("FUN_088dc39c");
    void responseWritten(int result, int id) __asm__("FUN_088da6b4");
    void response3(int result, int id) __asm__("FUN_088dbebc");
    void response4(int result, int id) __asm__("FUN_088d81a0");
};

#endif
