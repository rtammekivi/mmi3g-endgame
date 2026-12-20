#ifndef CONOFFDEVCTRL_H
#define CONOFFDEVCTRL_H

#include "CHBTrace.h"

struct CHBTimer {
    int operator==(const CHBTimer &timer) const __asm__("FUN_080949b0");
    void stop() __asm__("FUN_08094a38");
    void start(int ms, int once) __asm__("FUN_08094afc");
};

struct CHBFile {
    int isOpen() __asm__("FUN_08082e38");
    int open(const char *name, int flags) __asm__("FUN_0807ff70");
    int write(const void *buf, int len, int timeout) __asm__("FUN_0808017c");
};

struct SOnOffIPCState {
    unsigned char terminalFlags;
    int dirty;
};

class COnOffBase {
public:
    virtual void b0();
    virtual void b1();
    virtual void b2();
    virtual void b3();
    virtual void b4();
    virtual void b5();
    virtual void b6();
    virtual void b7();
    virtual void b8();
    virtual void b9();
    virtual void b10();
    virtual void b11();
    virtual void b12();
    virtual void b13();
    virtual void b14();
    virtual void b15();
    virtual void b16();
    virtual void b17();
    virtual void b18();
    virtual void b19();
    virtual void b20();
    virtual void b21();
    virtual void b22();
    virtual void b23();
    virtual void b24();
    virtual void b25();
    virtual void setShutdownPending(const int &v);
    char pad[16];
};

class IOnOffSink {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void setSuspendStatus(unsigned char v);
    virtual void setDisplayStatus(unsigned char v);
    virtual void setSystemState(const int &state);
    virtual void setSpecialMode(int mode);
    virtual void v8();
    virtual void shutdownReasonChanged(const int &reason);
    virtual void setHardwareHigh(unsigned char v);
    virtual void setHardwareLow(unsigned char v);
    virtual void setSpecialResult(int v);
    virtual void setDisplayMode(const int &mode);
    virtual void setShutdownReason(const int &reason);
    virtual void setMostShutDownState(const int &mode);
    virtual void v16();
    virtual void displayOn(int on);
    virtual void v18();
    virtual void setDimLevel(unsigned char v);
    char pad[0x7c];
    int m_systemState;
    const int &systemState() const { return m_systemState; }
    int pad84;
    int m_versionChecked;
    const int &versionChecked() const { return m_versionChecked; }
    char padA[0xa1 - 0x8c];
    unsigned char m_watchdogMinutes;
    char padB[0xe4 - 0xa2];
};

struct STimerEvent {
    char pad[20];
    CHBTimer *timer;
};

struct SOnOffIPCData {
    unsigned char interfaceVersion;
    unsigned char keyboardInput;
    unsigned char terminalStatus;
    unsigned char mostLightStatus;
    unsigned char shutDownRequest;
    unsigned char mostShutDownState;
    unsigned char displayStatus;
    unsigned char suspendStatus;
    unsigned char specialData[4];
    unsigned char specialMode;
    unsigned char hardwareHigh;
    unsigned char hardwareLow;
    unsigned char voltageStatus;
    unsigned char pad16;
    unsigned char id;
    unsigned char finalShutdownFlag;
    unsigned char logFileEvent;
};

struct SOnOffIPCEvent {
    char pad[20];
    SOnOffIPCData data;
};

class COnOffDevCtrl : public COnOffBase, public IOnOffSink {
public:
    char pad1[0x118 - 0xf8];
    unsigned short m_ipcThread;
    short pad2;
    CHBTimer m_timer;
    char pad3[0x12c - 0x120];
    int m_resetReason;
    int m_shutdownRequested;
    int m_idLocked;
    int m_mostOnOffMode;
    SOnOffIPCState m_ipcState;
    unsigned char m_interfaceVersion;
    unsigned char m_mainCPUStatus;
    unsigned char m_displayStatus;
    unsigned char m_shutDownRequest;
    unsigned char m_suspendRequest;
    unsigned char m_response;
    unsigned char m_requestMostOnOff;
    unsigned char m_specialMode;
    unsigned char m_id;
    unsigned char m_finalShutdownFlag;
    unsigned char m_14e;
    unsigned char m_lastKeyboardInput;
    unsigned char m_lastTerminalStatus;
    unsigned char m_lastMostLightStatus;
    unsigned char m_lastShutDownRequest;
    unsigned char m_lastMostShutDownState;
    unsigned char m_lastDisplayStatus;
    unsigned char m_lastSuspendStatus;
    unsigned char m_lastSpecialData[4];
    unsigned char m_lastSpecialMode;
    unsigned char m_hardwareHigh;
    unsigned char m_hardwareLow;
    unsigned char m_lastVoltageStatus;
    unsigned char m_15e;
    unsigned char pad15f;
    unsigned char m_lastFinalShutdownFlag;
    unsigned char m_lastLogFileEvent;
    char pad6[0x164 - 0x162];
    CHBFile m_ipc;

    void sendMainCPUStatus(int v) __asm__("FUN_085fe548");
    void sendSpecialMode(int v) __asm__("FUN_085fe5d8");
    void sendFinalShutdownFlag(int v) __asm__("FUN_085fe620");
    void processMostShutDownState(const SOnOffIPCData *d) __asm__("FUN_085fd9d8");
    void requestSetSWDLMode(const int &on) __asm__("FUN_085ff168");
    void requestSetCustomerDownloadMode(const int &on) __asm__("FUN_085ff240");
    void requestSetMMIState(const int &state) __asm__("FUN_085ff448");
    void processBoardVoltage(const SOnOffIPCData *d) __asm__("FUN_085fd8fc");
    void processMostLight(const SOnOffIPCData *d) __asm__("FUN_085fe1ac");
    void sendRequestMostOnOff(int v) __asm__("FUN_085fdd08");
    void processShutDownRequest(const SOnOffIPCData *d) __asm__("FUN_085fd790");
    void requestReset(const int &reason) __asm__("FUN_085febec");
    void sendIPCData() __asm__("FUN_085fdbbc");
    void setHardware(unsigned char lo, unsigned char hi);
    void processEvent(const SOnOffIPCEvent *ev) __asm__("FUN_085fe75c");
    int processSpecialMode(const SOnOffIPCData *d) __asm__("FUN_085fe298");
    void processKey(const SOnOffIPCData *d) __asm__("FUN_085fdf6c");
    void processTerminalStatus(const SOnOffIPCData *d) __asm__("FUN_085fdde0");
    void processLogFileEvent(const SOnOffIPCData *d) __asm__("FUN_085fda84");
    void sendShutDownRequest(unsigned char v) __asm__("FUN_085fdd98");
    void sendDisplayStatus(unsigned char v) __asm__("FUN_085fe590");
    void sendResponse(int v) __asm__("FUN_085fdd50");
    void processTimerEvent(STimerEvent *e) __asm__("FUN_085fe4b0");
    void flushIrcFiles() __asm__("FUN_085fe668");
    void processFinalShutdown(const SOnOffIPCData *d) __asm__("FUN_085fe6c4");
    void requestDisplayOn(const int &on) __asm__("FUN_085ff054");
    void requestSetBiosCtrlModeResult(const int &result) __asm__("FUN_085ff0d8");
    void requestTerminateIOCCommunication() __asm__("FUN_085ff778");
    void requestSetDimLevel(const unsigned char &v) __asm__("FUN_085ff920");
    void requestBEMShutDown() __asm__("FUN_085fee18");
    void requestTemprShutDown() __asm__("FUN_085fef18");
    void requestSetSystemWatchdog(const int &mode) __asm__("FUN_085ff988");
};

extern const char sOnOffFile[] __asm__("s_0959c748");
extern char vtOnOff[] __asm__("d_0959c038");
extern char vtOnOffSink[] __asm__("d_0959c0c0");
extern char vtOnOffF8[] __asm__("d_0959c18c");
extern char vtOnOff108[] __asm__("d_0959c1a0");
void hbFileDtor(CHBFile *f) __asm__("FUN_0807ff4c");
void hbTimerDtor(CHBTimer *t) __asm__("FUN_08094ab4");
void onOff108Dtor(char *p) __asm__("FUN_085ffadc");
void onOffF8Dtor(char *p) __asm__("FUN_080857fc");
void onOffSinkDtor(char *p) __asm__("FUN_0876a4e0");
void onOffBaseDtor(char *p) __asm__("FUN_080753b4");
int hbCancelThread(unsigned short id) __asm__("FUN_080836a4");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

#endif
