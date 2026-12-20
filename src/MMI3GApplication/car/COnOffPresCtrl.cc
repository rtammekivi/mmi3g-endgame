/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN19CSPHPersistenceDataC1ERKS_=0x084442e8 _ZN19CSPHPersistenceDataD1Ev=0x0835cd58 _ZN11CThreadListD1Ev=0x08082274 */
#include "CHBTrace.h"
#include "CHBString.h"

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
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void notify(void *what);
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void setProductionMode(int mode);
};

extern const CHBTraceInfo tiShutdownCallback __asm__("d_09d01d4c");
extern const char sShutdownCallbackNok[] __asm__("s_096a758c");
extern const char sFinalShutdown[] __asm__("s_096a75d0");
extern const CHBTraceInfo tiProductionMode __asm__("d_09d01cf8");
extern const char sProductionMode[] __asm__("s_096a81b4");

struct CStarterHandler {
    static CStarterHandler *getInstance() __asm__("FUN_088dd93c");
    void startPackage(int package) __asm__("FUN_088dd068");
};

extern const CHBTraceInfo tiTimerEvent __asm__("d_09d01c68");
extern const char sBEMBreakdownTimer[] __asm__("s_096a7c14");
extern const char sStartupTimer[] __asm__("s_096a7c4c");
extern const CHBTraceInfo tiStartNetworkRequest __asm__("d_09d01df4");

class CHBTimer {
public:
    void stop() __asm__("FUN_08094a38");
    int operator==(const CHBTimer &timer) const __asm__("FUN_080949b0");

private:
    int m_0[4];
};

class CSGEvent {
public:
    int m_0[5];
    const CHBTimer *timer;
};

struct COnOffProxy {
    int request(int a, int b) __asm__("FUN_088d7718");
};

void sendBreakdownState(int what, int a, int b) __asm__("FUN_09027960");
void startupTimerExpired() __asm__("FUN_088de32c");

extern const CHBTraceInfo tiCountryRead __asm__("d_09d01d88");
extern const CHBTraceInfo tiPersistenceEvent __asm__("d_09d01a6c");
extern const char sUnexpectedEvent[] __asm__("s_096a6304");
extern const char sPersistenceNok[] __asm__("s_096a6404");

struct CSPHPersistenceData {
    CSPHPersistenceData(const CSPHPersistenceData &other);
    ~CSPHPersistenceData();
    int m_0[4];
};

struct CSystemInfo {
    void received(int id, const CSPHPersistenceData &data) __asm__("FUN_088e6b38");
    const CHBString &trainName() const __asm__("FUN_088e69c8");
    const CHBString &releaseName() const __asm__("FUN_088e69d8");
    const int &majorVersion() const __asm__("FUN_088e69ea");
    const int &minorVersion() const __asm__("FUN_088e69fc");
    const int &buildNumber() const __asm__("FUN_088e6a0e");
};

extern const CHBTraceInfo tiPersistencyAdmin __asm__("d_09d01c74");
extern const char sFullyOperableTrue[] __asm__("s_096a7b04");
extern const char sFullyOperableFalse[] __asm__("s_096a7b5c");
extern const char sFullyOperableWrong[] __asm__("s_096a7bb8");
extern const CHBTraceInfo tiNaviEvent __asm__("d_09d01b9c");
extern const char sNavShutdownOk[] __asm__("s_096a7a90");
extern const char sNavShutdownTimeout[] __asm__("s_096a7ac8");

struct SOnOffEvent;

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

struct CNaviSubSystem {
    void processEvent(const SOnOffEvent *e) __asm__("FUN_08df6574");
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

struct CUptime {
    CSPHPersistenceData toData() const __asm__("FUN_0876d3d8");
    void update(int *total, int *count) __asm__("FUN_0876d014");
    CHBString toString() const __asm__("FUN_0876d1a4");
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
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void storeGeneral(const CHBString &owner);
    virtual void storeProfile(const CHBString &owner);
};

struct CPersistenceBroker {
    char pad[160];
    int m_pending;
    int pad2;
    CSPHPersistenceData data;
    const int &pending() const { return m_pending; }
    void requestWriteInt(int nameSpace, long long key, int value) __asm__("FUN_08719684");
    void requestWriteData(int nameSpace, long long key, const CSPHPersistenceData &data) __asm__("FUN_08719c9c");
};

struct SOnOffEvent {
    int pad[6];
    int type;
    unsigned id;
    const unsigned &getId() const { return id; }
};

struct COnOffFSM {
    void trigger(int event) __asm__("FUN_088e0824");
    void shutdown() __asm__("FUN_088e4c64");
    void powerOn() __asm__("FUN_088e4b88");
    void naviShutdownDone() __asm__("FUN_088e0de8");
    void productionModeOn() __asm__("FUN_088e0518");
    void setBreakdown(int on) __asm__("FUN_088e2bb0");
    int isSoundActive() __asm__("FUN_088e2cd0");
    void setSound(int on, int a) __asm__("FUN_088e2c2c");
    void productionModeOff() __asm__("FUN_088e06e0");
};

struct SOnOffPresCtrlHead {
    char pad0[208];
    CListener listener;
    char pad1[748 - 208 - 4];
    COnOffProxy proxy;
    char pad6[776 - 748 - 1];
    CPersistence persistence;
    char pad2[884 - 776 - 4];
    CNaviSubSystem naviSubSystem;
    char pad11[900 - 884 - 1];
    SNaviStatus *naviStatus;
    char pad12[960 - 900 - 4];
};

struct CBtListener {
    int m_0[16];
};

struct CAttributeListener {
    int m_0[25];
};

struct CPlayerListener {
    int m_0[4];
};

struct CAttributeNotifier;
void registerAttribute(CAttributeNotifier *n, unsigned id, CAttributeListener *listener) __asm__("FUN_0915e2c4");

struct COnOffPresCtrl : SOnOffPresCtrlHead, CBtListener, CAttributeListener, CPlayerListener {
    int worker;
    int pad5;
    CPersistenceBroker *broker;
    SPersistencyAdmin *persistencyAdmin;
    int pad14[2];
    SBtShutdown *btShutdown;
    int pad3[2];
    SSoundStatus *soundStatus;
    CAttributeNotifier *notifier;
    int pad17[4];
    CPlayer *player;
    COnOffFSM fsm;
    char pad4[1912 - 1204 - 1];
    CHBTimer breakdownTimer;
    int pad7;
    CHBTimer startupTimer;
    int pad8;
    CUptime currentUptime;
    CUptime lastUptime;
    int networkMode;
    int pendingPersistence;
    char pad13[2012 - 1992];
    int memIfsState;
    int parkHddState;
    int startEjectState;
    int stopEjectState;
    int uptimeCount;
    int uptimeTotal;
    int pad15;
    int networkPending;
    int networkUp;
    int networkReady;
    char pad9[2056 - 2052];
    int breakdown;
    int pad10;
    CSystemInfo systemInfo;
    char pad16[2136 - 2064 - 1];
    int btPresent;
    int btShutdownDone;
    void responseRead(int result, int id) __asm__("FUN_088da620");
    void processPersistenceEvent(const SOnOffEvent *e) __asm__("FUN_088d71c0");
    void processPersistencyAdminEvent(const SOnOffEvent *e) __asm__("FUN_088d91d4");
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
};

void COnOffPresCtrl::requestRebootSystem()
{
    CHBTrace t(&tiRebootSystem);
    t.info(sRebootSystem);
    fsm.trigger(9);
}

void COnOffPresCtrl::requestShutdown()
{
    CHBTrace t(&tiPowerState);
    fsm.shutdown();
}

void COnOffPresCtrl::responseStartNetwork(bool success)
{
    CHBTrace t(&tiStartNetwork);
    if (!success)
        t.error(sStartNetworkFailed);
    else
        t.info(sStartNetworkOk);
}

void COnOffPresCtrl::processNaviEvent(const SOnOffEvent *e)
{
    CHBTrace t(&tiNaviShutdown);
    if (e->type == 0x202 && e->id - 0xc0000000 <= 1)
        fsm.naviShutdownDone();
}

void COnOffPresCtrl::requestStoreProfilePersistency()
{
    CHBTrace t(&tiStoreProfile);
    t.info(sStoreProfile);
    CPersistence *p = &persistence;
    p->storeProfile(CHBString(sOnOffPresCtrl));
}

void COnOffPresCtrl::requestProfileData(const unsigned char &setId, const SVersion &version, const SDataList &data)
{
    CHBTrace t(&tiProfileData);
    if (t.isEnabled(64))
        t.debug(sProfileData, setId, version.major, version.minor, data.size());
}

void COnOffPresCtrl::requestGeneralData(const unsigned char &setId, const SVersion &version, const SDataList &data)
{
    CHBTrace t(&tiGeneralData);
    if (t.isEnabled(64))
        t.debug(sGeneralData, setId, version.major, version.minor, data.size());
}

void COnOffPresCtrl::responseWrite(int result, int id)
{
    CHBTrace t(&tiCountryWritten);
    if (broker->pending() == 0)
        if (result == (int)0x80000002)
            if (id == 0x2032d)
                t.info(sCountryWritten);
}

void COnOffPresCtrl::childProcessDied(int)
{
    CHBTrace t(&tiChildDied);
    hbFprintf(&hbStderr, sChildDiedLine, hbGetPid());
    t.error(sChildDied, hbGetPid());
    stopWorker(worker);
    hbExit(-1);
}

void COnOffPresCtrl::checkNetworkReady()
{
    CHBTrace t(&tiNetworkReady);
    if (networkUp && networkReady) {
        dumpUptime();
        CListener *l = &listener;
        l->notify(&currentUptime);
        networkPending = 0;
    } else
        networkPending = 1;
}

void COnOffPresCtrl::processShutdownCallback(const SOnOffEvent *e)
{
    CHBTrace t(&tiShutdownCallback);
    if (e->id == 0x80000000) {
        if (e->type != 0x200)
            t.warning(sShutdownCallbackNok);
        t.info(sFinalShutdown);
        CStarterHandler::getInstance()->startPackage(23);
    }
}

void COnOffPresCtrl::requestSetProductionMode(const int &mode)
{
    CHBTrace t(&tiProductionMode);
    t.info(sProductionMode, mode);
    if (mode)
        fsm.productionModeOn();
    else
        fsm.productionModeOff();
    CListener *l = &listener;
    l->setProductionMode(mode);
}

void COnOffPresCtrl::startNetwork()
{
    CHBTrace t(&tiStartNetworkRequest);
    proxy.request(1, 1);
}

void COnOffPresCtrl::processTimerEvent(const CSGEvent &ev)
{
    CHBTrace t(&tiTimerEvent);
    if (*ev.timer == breakdownTimer) {
        t.info(sBEMBreakdownTimer);
        breakdownTimer.stop();
        sendBreakdownState(7, 0, 0);
        fsm.trigger(29);
        breakdown = 0;
        fsm.setBreakdown(0);
    }
    if (*ev.timer == startupTimer) {
        t.info(sStartupTimer);
        startupTimer.stop();
        startupTimerExpired();
    }
}

void COnOffPresCtrl::responseRead(int result, int id)
{
    CHBTrace t(&tiCountryRead);
    if (broker->pending() == 0)
        if (result == (int)0x80000003)
            if (id == 0x1000) {
                CSPHPersistenceData data(broker->data);
                systemInfo.received(id, data);
            }
}

void COnOffPresCtrl::processPersistenceEvent(const SOnOffEvent *e)
{
    CHBTrace t(&tiPersistenceEvent);
    if (e->type == 0x200) {
        switch (e->id) {
        case 0x80000003:
            persistenceStored();
            break;
        case 0x80000005:
            persistenceRestored();
            break;
        default:
            t.warning(sUnexpectedEvent, e->getId());
        }
    } else
        t.warning(sPersistenceNok);
}

void COnOffPresCtrl::processPersistencyAdminEvent(const SOnOffEvent *e)
{
    CHBTrace t(&tiPersistencyAdmin);
    if (e->id == 0x80000008) {
        SPersistencyAdmin *a = persistencyAdmin;
        int state = a->state;
        int operable = a->operable;
        if (state == 2) {
            if (operable)
                t.info(sFullyOperableTrue);
            else
                t.warning(sFullyOperableFalse);
        } else
            t.warning(sFullyOperableWrong, state);
    }
}

void COnOffPresCtrl::processNaviSubSystemEvent(const SOnOffEvent *e)
{
    CHBTrace t(&tiNaviEvent);
    if (e->id == 0xc0000000) {
        int status = naviStatus->shutdownStatus();
        if (status == 3) {
            t.info(sNavShutdownOk);
            handlePersistenceDone(1);
        } else if (status == 2) {
            t.warning(sNavShutdownTimeout);
            handlePersistenceDone(1);
        }
    }
    naviSubSystem.processEvent(e);
}

void COnOffPresCtrl::handlePersistenceDone(int count)
{
    CHBTrace t(&tiPersistenceDone);
    pendingPersistence -= count;
    if (pendingPersistence == 0) {
        t.info(sStorePersistency);
        CPersistence *p = &persistence;
        p->storeProfile(CHBString(sOnOffPresCtrl));
        p->storeGeneral(CHBString(sOnOffPresCtrl));
    } else
        t.info(sPersistenceCount, pendingPersistence);
}

inline void registerHMIAttribute(COnOffPresCtrl *self, unsigned id)
{
    CAttributeListener *l = self;
    registerAttribute(self->notifier, id, l);
}

void requestSetHMIReady(COnOffPresCtrl *self) __asm__("FUN_088d9af4");
void requestSetHMIReady(COnOffPresCtrl *self)
{
    CHBTrace t(&tiHMIReady);
    t.info(sHMIReady);
    registerHMIAttribute(self, 0xc000000d);
    registerHMIAttribute(self, 0x80000000);
    registerHMIAttribute(self, 0xc000000e);
    registerHMIAttribute(self, 0x80000002);
}

int COnOffPresCtrl::killThread(const char *name)
{
    CHBTrace t(&tiKill);
    unsigned count;
    const char **names = hbThreadNames(&count);
    int len = hbStrlen(name);
    for (unsigned i = 0; i < count; i++) {
        if (hbMemcmp(*names++, name, len) == 0) {
            t.info(sKill, name);
            return hbKillThread(i);
        }
    }
    return 0;
}

void COnOffPresCtrl::requestSetPowerState(const int &state)
{
    CHBTrace t(&tiPowerState);
    switch (state) {
    case 0:
        fsm.shutdown();
        break;
    case 1:
        fsm.powerOn();
        break;
    case 2:
        fsm.productionModeOn();
        break;
    case 3:
        fsm.productionModeOff();
        break;
    }
}

void COnOffPresCtrl::storeUptime()
{
    CHBTrace t(&tiStoreUptime);
    broker->requestWriteData(0, 0x2044a, currentUptime.toData());
    broker->requestWriteInt(3, 0x130000, networkMode);
}

void COnOffPresCtrl::traceVersion(int release)
{
    CHBTrace t(&tiVersion);
    if (!release)
        t.info(sTrainName, systemInfo.trainName().c_str());
    else
        t.info(sReleaseVersion, systemInfo.releaseName().c_str(), systemInfo.majorVersion(), systemInfo.minorVersion(),
               systemInfo.buildNumber());
}

int COnOffPresCtrl::getPackageState(int package)
{
    CHBTrace t(&tiPackageState);
    int state = 0;
    switch (package) {
    case 23:
        t.info(sParkHdd, parkHddState);
        state = parkHddState;
        break;
    case 20:
        t.info(sMemIfs, memIfsState);
        state = memIfsState;
        break;
    case 25:
        t.info(sStopEject, stopEjectState);
        state = stopEjectState;
        break;
    case 24:
        t.info(sStartEject, startEjectState);
        state = startEjectState;
        break;
    }
    return state;
}

void COnOffPresCtrl::processBtShutdown(const SOnOffEvent *e)
{
    CHBTrace t(&tiBtShutdown);
    if (e->id == 0x80000007 && btShutdownDone == 0) {
        btShutdownDone = 1;
        if (e->type != 0x200)
            t.warning(sBtShutdownNok);
        else if (btShutdown->failed == 0)
            t.info(sBtShutdownOk);
        else
            t.info(sBtShutdownFailed);
        t.info(sFinalShutdownBt);
        CStarterHandler::getInstance()->startPackage(23);
    }
}

void writeDbDeleteFlag(COnOffPresCtrl *self) __asm__("FUN_088d9824");
void writeDbDeleteFlag(COnOffPresCtrl *self)
{
    CHBTrace t(&tiDbDeleteFlag);
    if (self->player || (self->player = findPresCtrl(sMMEPlayerPresCtrl)) != 0) {
        t.warning(sWritingDbDeleteFlag);
        int fd = hbOpen(sDbDeleteFlagPath, 0x101);
        if (fd != -1)
            hbClose(fd);
        else
            t.error(sDbDeleteFlagFailed);
        CPlayerListener *l = self;
        addPlayerListener(self->player, l);
    } else
        self->handlePersistenceDone(1);
}

void requestFinalSystemShutdown(COnOffPresCtrl *self) __asm__("FUN_088d9ef4");
void requestFinalSystemShutdown(COnOffPresCtrl *self)
{
    CHBTrace t(&tiFinalShutdown);
    hbTouch(sProperShutdownPath);
    if (self->btPresent) {
        self->btShutdownDone = 0;
        CBtListener *l = self;
        self->btShutdown->registerAttribute(0x80000007, l);
        t.info(sStartingBtShutdown);
        CBtListener *l2 = self;
        self->btShutdown->requestShutdown(l2);
    } else {
        t.info(sNoBtComponent);
        CStarterHandler::getInstance()->startPackage(23);
    }
}

void COnOffPresCtrl::watchdogWarning(int tid)
{
    CHBTrace t(&tiWatchdogWarning);
    int i = 0;
    const char *processName = 0;
    int osThread = 0;
    const char *name = 0;
    int pid = 0;
    CThreadList list = hbThreadList();
    for (i = 0; i < list.count(); i++) {
        SThreadInfo *e = list.at(i);
        if (tid == e->tid) {
            osThread = e->osThread;
            name = e->name;
            pid = e->pid;
            processName = e->processName;
            break;
        }
    }
    hbFprintf(&hbStderr, sWatchdogWarningLine, pid, processName, tid, osThread, name);
    t.error(sWatchdogWarning, pid, processName, tid, osThread, name);
    hbErrorLog(0, 5, sWatchdogWarning, pid, processName, tid, osThread, name);
    hbSystem(sWatchdogWarnDump);
}

void COnOffPresCtrl::threadTerminated(int tid)
{
    CHBTrace t(&tiThreadTerminated);
    int i = 0;
    int pid = 0;
    const char *processName = 0;
    int osThread = 0;
    const char *name = 0;
    CThreadList list = hbThreadList();
    for (i = 0; i < list.count(); i++) {
        SThreadInfo *e = list.at(i);
        if (tid == e->tid) {
            osThread = e->osThread;
            name = e->name;
            pid = e->pid;
            processName = e->processName;
            break;
        }
    }
    hbFprintf(&hbStderr, sThreadTerminatedLine, pid, processName, tid, osThread, name);
    t.error(sThreadTerminated, pid, processName, tid, osThread, name);
    hbSystem(sWatchdogTimeoutDump);
    stopWorker(worker);
    hbExit(-1);
}

void COnOffPresCtrl::processSoundEvent(const SOnOffEvent *e)
{
    CHBTrace t(&tiSoundEvent);
    if (e->type == 0x202 && e->id == 0xc0000014) {
        int state = soundStatus->state;
        int event = soundStatus->event;
        if (state == 2) {
            t.info(sSoundEvent, event);
            if (event) {
                if (fsm.isSoundActive())
                    fsm.setSound(1, 1);
                else {
                    fsm.setSound(1, 1);
                    fsm.trigger(22);
                }
            } else if (fsm.isSoundActive()) {
                fsm.setSound(0, 1);
                if (!fsm.isSoundActive())
                    fsm.trigger(21);
            }
        } else
            t.info(sSoundEventState, state);
    }
}

void COnOffPresCtrl::dumpUptime()
{
    CHBTrace t(&tiDumpUptime);
    CUptime &current = currentUptime;
    int start = current.start;
    current.elapsed = uptimeElapsed(&start);
    current.update(&uptimeTotal, &uptimeCount);
    t.info(sCurrentUptime);
    if (t.isEnabled(64))
        t.debug(sUptimeLine, current.toString().c_str());
    t.info(sLastUptime);
    if (t.isEnabled(64))
        t.debug(sUptimeLine, lastUptime.toString().c_str());
}
