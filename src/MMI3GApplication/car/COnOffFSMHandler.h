#ifndef CONOFFFSMHANDLER_H
#define CONOFFFSMHANDLER_H

#include "CHBTrace.h"

class CHBTimerListener;
class COnOffFSMBase40;

class CHBTimer {
public:
    CHBTimer(COnOffFSMBase40 *listener);
    void stop() __asm__("FUN_08094a38");
    void start(int ms, int singleShot) __asm__("FUN_08094afc");
    int isActive() const { return m_12 != 0; }
    int getNextFireTime() const { return m_8; }
    int operator==(const CHBTimer &timer) const __asm__("FUN_080949b0");

    int m_0;
    int m_4;
    int m_8;
    int m_12;
};

void traceTimerStop(int timer, int a, int b) __asm__("FUN_09027920");
void traceTimerStart(int timer, int value, int a, int b) __asm__("FUN_090278e4");

class CSGEvent {
public:
    int m_0[5];
    const CHBTimer *timer;
};

class COnOffDevice {
public:
    COnOffDevice();
    int open(const char *path, int flags) __asm__("FUN_0807ff70");
    int close() __asm__("FUN_0808001c");
    int devctl(int dcmd, void *data, int size, int a, int b) __asm__("FUN_0808028c");
    int error() __asm__("FUN_08082e10");
    int isOpen() __asm__("FUN_08082e38");

    int m_0[3];
};

class COnOffEvent {
public:
    int m_0[6];
    int m_type;
    int m_id;
};

class COnOffResponse {
public:
    int m_0[7];
    int m_result;
};

class COnOffFSMBase0 {
public:
    COnOffFSMBase0();
    virtual void v0();
    virtual void v1();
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
    int m_4;
};

class COnOffFSMBase8 {
public:
    COnOffFSMBase8();
    virtual void b8v0();
    virtual void b8v1();
    virtual void b8v2();
    int m_8[3];
};

class COnOffFSMBase24 {
public:
    COnOffFSMBase24();
    virtual void b24v0();
    virtual void b24v1();
    virtual void b24v2();
    int m_24[3];
};

class COnOffFSMBase40 {
public:
    COnOffFSMBase40();
    virtual void b40v0();
    int m_40[3];
};

class COnOffShutdown {
public:
    void requestCancelShutdown() __asm__("FUN_08df65b0");
};

class COnOffPowerInfo {
public:
    virtual void p0();
    virtual void p1();
    virtual void p2();
    virtual void p3();
    virtual void p4();
    virtual void p5();
    virtual void p6();
    virtual void p7();
    virtual void p8();
    virtual void p9();
    virtual void setCriticalVoltageMode(int on);
    const int &powerState() const { return m_powerState; }

    char m_4[0x88];
    int m_powerState;
    char m_90[0x214];
};

class COnOffOwner {
public:
    virtual void o0();
    virtual void o1();
    virtual void o2();
    virtual void o3();
    virtual void o4();
    virtual void o5();
    virtual void o6();
    virtual void o7();
    virtual void o8();
    virtual void o9();
    virtual void o10();
    virtual void o11();
    virtual void o12();
    virtual void o13();
    virtual void o14();
    virtual void o15();
    virtual void o16();
    virtual void o17();
    virtual void o18();
    virtual void o19();
    virtual void o20();
    virtual void notify(const int &state);
    void handlePersistenceDone(int count) __asm__("FUN_088d80ec");
    COnOffPowerInfo &powerInfo() { return m_powerInfo; }

    char m_4[0xcc];
    COnOffPowerInfo m_powerInfo;
    COnOffShutdown m_shutdown;
};

class COnOffPersistenceData {
public:
    COnOffPersistenceData();
    unsigned char &operator[](int i) __asm__("FUN_0835cd80");
    COnOffPersistenceData &operator=(const COnOffPersistenceData &other) __asm__("FUN_08444368");

    int m_0[4];
};

class COnOffDevCtrl {
public:
    void requestReset(const int &mode) __asm__("FUN_0876b7b8");
    void f7ec(int v) __asm__("FUN_0876b7ec");
    void f820() __asm__("FUN_0876b820");
    void f848() __asm__("FUN_0876b848");
    void f870() __asm__("FUN_0876b870");
    void f898(const int &v) __asm__("FUN_0876b898");
    void setPowerState(const int &state) __asm__("FUN_0876b8d0");
    void f908(int v) __asm__("FUN_0876b908");
    void f940() __asm__("FUN_0876b940");
    void f968() __asm__("FUN_0876b968");
    void fba50(int v) __asm__("FUN_0876ba50");
    void stopTimer(int wait) __asm__("FUN_0876bba8");
    void fba28() __asm__("FUN_0876ba28");
    void fba88(int v) __asm__("FUN_0876ba88");
    void fbaf8() __asm__("FUN_0876baf8");
    void fbc18(unsigned char minutes) __asm__("FUN_0876bc18");
    void fbc50(const int &v) __asm__("FUN_0876bc50");
    void fbbe0(const int &v) __asm__("FUN_0876bbe0");
};

class COnOffPersistencySys {
public:
    char m_0[100];
    int m_startupMode;
    int m_104[3];
    int m_state;

    const int &startupMode() const { return m_startupMode; }

    void request(int id, COnOffFSMBase24 *listener) __asm__("FUN_090304c0");
    int store(COnOffFSMBase24 *listener) __asm__("FUN_0903058c");
    int reclaims(COnOffFSMBase24 *listener, int on) __asm__("FUN_0903053c");
};

class COnOffPersistence {
public:
    void request(int id, COnOffFSMBase8 *client) __asm__("FUN_087195f0");
    void requestReadInt(int nameSpace, long long key) __asm__("FUN_087196d0");
    void requestWriteData(int nameSpace, long long key, const COnOffPersistenceData &data) __asm__("FUN_08719c9c");

    const int &result() const { return m_result; }
    const long long &key() const { return m_key; }
    const int &error() const { return m_error; }
    const int &intValue() const { return m_intValue; }

    char m_0[0x94];
    int m_result;
    long long m_key;
    int m_error;
    int m_intValue;
    COnOffPersistenceData m_data;
    void requestReadData(int nameSpace, long long key) __asm__("FUN_08719718");
    void requestWriteInt(int nameSpace, long long key, int value) __asm__("FUN_08719684");
};

class COnOffFSMHandler;

class CInfotainmentRecorder {
public:
    void setCriticalVoltage(const int &mode) __asm__("FUN_0917fe3c");
};

class COnOffData {
public:
    COnOffData(COnOffFSMHandler *fsm);
    void setStorePersistence(const int &v) { m_storePersistence = v; }
    void setPowerDownDelayIsEnabled(const int &v) { m_powerDownDelayIsEnabled = v; }
    void f88ece3c() __asm__("FUN_088ece3c");
    const int &getPowerDownDelayIsEnabled() const { return m_powerDownDelayIsEnabled; }
    const int &getResetMode() const { return m_resetMode; }
    void f88ec484() __asm__("FUN_088ec484");
    void f88ee40c(const int &v) __asm__("FUN_088ee40c");
    const int &getCriticalShutdownInProgress() const { return m_criticalShutdownInProgress; }
    const int &getCurrentPersistencyStatus() const { return m_currentPersistencyStatus; }
    const int &getRbDiagnosisIsActive() const { return m_rbDiagnosisIsActive; }
    const int &getShutdownInProgress() const { return m_shutdownInProgress; }
    const int &getQCriticalIsPending() const { return m_qCriticalIsPending; }
    void set118(const int &v) { m_118 = v; }
    const int &get114() const { return m_114; }
    void setCriticalShutdownInProgress(const int &v) { m_criticalShutdownInProgress = v; }
    void set124(const int &v) { m_124 = v; }
    const int &getPhoneActivity() const { return m_phoneActivity; }
    void setPhoneActivity(const int &v) { m_phoneActivity = v; }
    void setQCriticalIsPending(const int &v) { m_qCriticalIsPending = v; }
    const int &getCriticalVoltageOffIsPending() const { return m_criticalVoltageOffIsPending; }
    const int &getCriticalVoltageStandbyIsPending() const { return m_criticalVoltageStandbyIsPending; }
    const int &getCriticalTemperatureIsPending() const { return m_criticalTemperatureIsPending; }
    void setCriticalVoltageOffIsPending(const int &v) { m_criticalVoltageOffIsPending = v; }
    void setCriticalVoltageStandbyIsPending(const int &v) { m_criticalVoltageStandbyIsPending = v; }
    void setCriticalTemperatureIsPending(const int &v) { m_criticalTemperatureIsPending = v; }
    void set114(const int &v) { m_114 = v; }
    void set11c(const int &v) { m_11c = v; }
    void setStandbyNoMostIsEnabled(const int &v) { m_standbyNoMostIsEnabled = v; }
    void setCurrentPersistencyStatus(const int &v) { m_currentPersistencyStatus = v; }
    void setTransportFromDiagnose(const int &v) { m_transportFromDiagnose = v; }
    void setDiagnoseFromTransport(const int &v) { m_diagnoseFromTransport = v; }
    void setShutdownInProgress(const int &v) { m_shutdownInProgress = v; }
    const int &getCdlIsActive() const { return m_cdlIsActive; }
    void setCdlIsActive(const int &v) { m_cdlIsActive = v; }
    void setMostLockIsStable(const int &v) { m_mostLockIsStable = v; }
    void setDiagnosisIsActive(const int &v) { m_diagnosisIsActive = v; }
    void setRbDiagnosisIsActive(const int &v) { m_rbDiagnosisIsActive = v; }
    void setShutdownRequestIsPending(const int &v) { m_shutdownRequestIsPending = v; }
    const int &getDiagnosisIsActive() const { return m_diagnosisIsActive; }
    const int &getMostLockIsStable() const { return m_mostLockIsStable; }
    int m_038;
    int m_03c;
    int m_040;
    int m_044;
    int m_048;
    int m_04c;
    int m_050;
    int m_054;
    int m_058;
    int m_05c;
    int m_060;
    int m_064;
    int m_068;
    int m_06c;
    int m_070;
    int m_074;
    int m_078;
    int m_07c;
    int m_080;
    int m_084;
    int m_088;
    int m_08c;
    int m_090;
    int m_094;
    int m_098;
    int m_09c;
    int m_0a0;
    int m_0a4;
    int m_0a8;
    int m_0ac;
    int m_0b0;
    int m_0b4;
    int m_0b8;
    int m_0bc;
    int m_0c0;
    int m_0c4;
    int m_0c8;
    int m_0cc;
    int m_0d0;
    int m_0d4;
    int m_0d8;
    int m_0dc;
    int m_0e0;
    int m_0e4;
    int m_0e8;
    int m_0ec;
    int m_0f0;
    int m_0f4;
    int m_0f8;
    int m_0fc;
    int m_100;
    int m_104;
    int m_108;
    int m_10c;
    int m_110;
    int m_114;
    int m_118;
    int m_11c;
    int m_120;
    int m_124;
    int m_resetMode;
    int m_diagnoseFromTransport;
    int m_transportFromDiagnose;
    int m_storePersistence;
    int m_criticalShutdownInProgress;
    int m_qCriticalIsPending;
    int m_criticalVoltageOffIsPending;
    int m_criticalVoltageStandbyIsPending;
    int m_criticalTemperatureIsPending;
    int m_shutdownRequestIsPending;
    int m_diagnosisIsActive;
    int m_rbDiagnosisIsActive;
    int m_swdlIsActive;
    int m_cdlIsActive;
    int m_phoneActivity;
    int m_powerDownDelayIsEnabled;
    int m_168;
    int m_shutdownInProgress;
    int m_currentPersistencyStatus;
    int m_mostLockIsStable;
    int m_standbyNoMostIsEnabled;
};

class COnOffFSMHandler : public COnOffFSMBase0, public COnOffFSMBase8, public COnOffFSMBase24, public COnOffFSMBase40 {
public:
    COnOffFSMHandler(COnOffOwner *owner);
    virtual void h31();
    virtual void h32();
    virtual void h33();
    virtual void h34();
    virtual void h35();
    virtual void h36();
    virtual void h37();
    virtual void h38();
    virtual void h39();
    virtual void h40();
    virtual void h41();
    virtual void h42();
    virtual void h43();
    virtual void h44();
    virtual void h45();
    virtual void h46();
    virtual void h47();
    virtual void h48();
    virtual void h49();
    virtual void h50();
    virtual void h51();
    virtual void h52();
    virtual void h53();
    virtual void h54();
    virtual void h55();
    void clear170() __asm__("FUN_088e1254");
    void clear130() __asm__("FUN_088e1f44");
    void f10c0() __asm__("FUN_088e10c0");
    void f2570() __asm__("FUN_088e2570");
    void setDisplayState(const int &v) { m_displayState = v; }
    void set274(const int &v) { m_274 = v; }

    void generateShutdownEvent() __asm__("FUN_088e1d10");
    void generateInteractionEvent(const int &event) __asm__("FUN_088e1c4c");
    const int &get19c() const { return m_19c; }
    const int &get1a0() const { return m_1a0; }
    const int &get1a4() const { return m_1a4; }

    void checkMmeLauncher() __asm__("FUN_088e31d8");
    void writeStartShutdownPersistence() __asm__("FUN_088e33b4");
    void setQMessageActivity(int active) __asm__("FUN_088e2bb0");

    void f1054() __asm__("FUN_088e1054");
    void f1594() __asm__("FUN_088e1594");
    void f1150(const int &event) __asm__("FUN_088e1150");
    void f2d0c() __asm__("FUN_088e2d0c");
    void restartStandbyTimer() __asm__("FUN_088e0de8");
    void startTransportModeTimer() __asm__("FUN_088e21d4");

    void requestSys(COnOffFSMBase24 *l, int id) { m_persistencySys->request(id, l); }
    void requestPersistence(COnOffFSMBase8 *c, int id) { m_persistence->request(id, c); }
    void setReclaims(COnOffFSMBase24 *l, int on) { m_persistencySys->reclaims(l, on); }
    void f3c5c(int v) __asm__("FUN_088e3c5c");
    void prepareSpecialModeEvent(const int &nextMode, const int &resetMode) __asm__("FUN_088e4240");
    int persistenceAllowed() __asm__("FUN_088e1a98");
    void restartFromShutDown(const int &mode) __asm__("FUN_088e3fdc");
    void f3ddc() __asm__("FUN_088e3ddc");
    void phoneActivity(int activity, int external) __asm__("FUN_088e2c2c");
    void writeDefaultPersistence() __asm__("FUN_088e4c64");
    void doBiosControl() __asm__("FUN_088e1644");

    void writeFactoryPersistence() __asm__("FUN_088e4b88");
    void stopOff2Timer() __asm__("FUN_088e2d98");
    void requestOff() __asm__("FUN_088e16f4");

    int f23f4() __asm__("FUN_088e23f4");
    void doCriticalShutdownLeave(const int &mode) __asm__("FUN_088e2448");
    void updateStandbyMinutes() __asm__("FUN_088e0740");
    void f14a8() __asm__("FUN_088e14a8");

    void leavePowerDownDelay() __asm__("FUN_088e1d8c");
    void restartFromShutdown() __asm__("FUN_088e3ce0");
    void powerOn() __asm__("FUN_088e0f2c");

    void startPowerDownDelay() __asm__("FUN_088e2e7c");
    void requestPowerDownDelay() __asm__("FUN_088e2f80");
    void checkShutdown(const int &event) __asm__("FUN_088e3084");

    void processPersistenceResponse(const COnOffResponse &response) __asm__("FUN_088e37b4");
    void requestTransportMode() __asm__("FUN_088e139c");
    void requestCriticalShutdown() __asm__("FUN_088e17d8");

    void requestReset() __asm__("FUN_088e18fc");
    void processPersistenceEventDB(int updateId, int key) __asm__("FUN_088e2964");

    void enterOff1() __asm__("FUN_088e22ec");
    void processPersistenceEvent(const COnOffEvent &event) __asm__("FUN_088e5238");
    void processPersistenceEventSIS(int id, int key) __asm__("FUN_088e2804");
    void processPersistenceEventData(int id, int key) __asm__("FUN_088e4d2c");

    void resumePowerDownDelay() __asm__("FUN_088e2044");
    void start() __asm__("FUN_088e587c");
    void f5558() __asm__("FUN_088e5558");

    void restartFromShutdown(const int &transport) __asm__("FUN_088e3e68");

    void leavePowerDownDelay(const int &event) __asm__("FUN_088e40b8");
    void setDefaultTimerValues() __asm__("FUN_088e0518");

    void leavePhoneActivity(const int &state) __asm__("FUN_088e260c");
    void enterPhoneActivity(const int &state) __asm__("FUN_088e38c8");

    void traceAttributes() __asm__("FUN_088e4368");

    void updateSystemFlags(int state) __asm__("FUN_088dfaa8");
    void systemStateChange(int state) __asm__("FUN_088dfb40");
    int f0dc94() __asm__("FUN_088dfc94");
    void setSystemStateChangeInNormalMode(int newState) __asm__("FUN_088dfd0c");
    void processTimerEvent(const CSGEvent &ev) __asm__("FUN_088e3440");
    void criticalShutdownInProgress(int event) __asm__("FUN_088df98c");
    void processEvent(int event) __asm__("FUN_088e0824");
    void setSystemStateChangeInQMode(int newState) __asm__("FUN_088e00e4");

    COnOffData m_data;
    COnOffOwner *m_owner;
    COnOffDevCtrl *m_onOffDevCtrl;
    COnOffPersistence *m_persistence;
    void *m_displayManagement;
    void *m_videoManagement;
    CInfotainmentRecorder *m_infotainmentRecorder;
    COnOffPersistencySys *m_persistencySys;
    int m_198;
    int m_19c;
    int m_1a0;
    int m_1a4;
    int m_1a8;
    int m_1ac;
    CHBTimer m_standbyTimer;
    CHBTimer m_off1Timer;
    CHBTimer m_off2Timer;
    CHBTimer m_powerDownDelayTimer;
    CHBTimer m_off2PowerDownDelayTimer;
    CHBTimer m_transportModeTimer;
    CHBTimer m_timer210;
    CHBTimer m_timer220;
    CHBTimer m_timer230;
    int m_off1Value;
    int m_off2Value;
    int m_standbyValue;
    int m_powerDownValue;
    int m_off2PowerDownValue;
    int m_powerDownDelayValue;
    int m_transportModeValue;
    int m_currentOff2Value;
    int m_displayState;
    int m_vehicleModelD3;
    int m_powerdownStartTime;
    int m_off2StartTime;
    int m_270;
    int m_274;
    int m_278;
    int m_27c;
    int m_280;
    int m_284;
    int m_288;
    int m_28c;
    int m_290;
    COnOffPersistenceData m_persistData;
    CHBTimer m_mmeBusyTimer;
    COnOffDevice m_mmeLauncher;
    int m_2c0;
};

#endif
