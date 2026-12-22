#ifndef CNAVSUBSYSIMPL_H
#define CNAVSUBSYSIMPL_H

#pragma interface

#include "CNavDeviceStatusControlCtrl.h"

class CHBTimer;
class CHBTimerListener;

int hbTimerEquals(int id, const CHBTimer *timer) __asm__("FUN_080949b0");
int hbLoadDaemonInterface(const char *name) __asm__("FUN_08c558e4");
int hbNotifyService(const char *name) __asm__("FUN_08085020");
void setNavigationStartTime(int delay) __asm__("FUN_08df17a0");
int navigationMilliseconds() __asm__("FUN_08df17c8");
int startupMilliseconds() __asm__("FUN_08df17e8");

enum CNavPowerDownStatus {
    NAV_SHUTDOWN_INIT = 0,
    NAV_SHUTDOWN_NOT_OK = 1,
    NAV_SHUTDOWN_TIMEOUT = 2,
    NAV_SHUTDOWN_OK = 3,
    NAV_SHUTDOWN_ACTIVE = 4
};

class CNavSubSystemConfiguration {
public:
    CHBString applicationName() const __asm__("FUN_08181ea0");
};

CNavSubSystemConfiguration *getNavSubSystemConfiguration() __asm__("FUN_08181e0c");

class CSNavOnOffShutDownServiceStub {
public:
    CSNavOnOffShutDownServiceStub();
    virtual ~CSNavOnOffShutDownServiceStub();
    virtual void dispatch(void *message);
    virtual void interfaceVersion();
    virtual void setShutdownStatus(const int &status);
    virtual void requestStartShutDown() = 0;
    virtual void requestCancelShutDown() = 0;

protected:
    const unsigned &shutdownStatus() const { return m_shutdownStatus; }

    char m_4[104];
    unsigned m_shutdownStatus;
    int m_statusState;
};

class CHBMOSTDeviceStub {
public:
    CHBMOSTDeviceStub();
    virtual ~CHBMOSTDeviceStub();
    virtual void dispatch(void *message);
    virtual void interfaceVersion();
    virtual void onConnected();
    virtual void onDisconnected();

private:
    int m_4[26];
};

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);
    ~CHBTimer();
    void start(int milliseconds, int repeats) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");

private:
    int m_0[4];
};

struct CHBTimerEvent {
    int m_0[5];
    int m_timer;
};

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void onTimer(const CHBTimerEvent &event) = 0;

private:
    int m_4[3];
};

class CSNCPowerOnOffClient {
public:
    CSNCPowerOnOffClient();
    virtual ~CSNCPowerOnOffClient();
    virtual void processEvent(const SNCUpdateEvent &event) = 0;

private:
    int m_4[3];
};

class CSNCPowerOnOffProxy {
public:
    void requestPowerDown() __asm__("FUN_08e4d690");
    void requestPowerOn() __asm__("FUN_08e4d6e0");
    void registerUpdate(unsigned id, CSNCPowerOnOffClient *client) __asm__("FUN_08e4d618");
    void unregisterUpdate(unsigned id, CSNCPowerOnOffClient *client) __asm__("FUN_08e4d62c");
    void release() __asm__("FUN_08e4d5d0");

    const unsigned &powerDownStatus() const { return m_powerDownStatus; }

    char m_0[100];
    unsigned m_powerDownStatus;
    int m_104;
    int m_updateState;
};

CSNCPowerOnOffProxy *getCSNCPowerOnOffProxy(const char *name) __asm__("FUN_08e4d5a4");

class CNavSubSysImpl : public CSNavOnOffShutDownServiceStub,
                       public CHBObject,
                       public CHBMOSTDeviceStub,
                       public CHBTimerListener,
                       public CSNCPowerOnOffClient,
                       public CSNCNavStatusControlClient {
public:
    CNavSubSysImpl();
    virtual ~CNavSubSysImpl();
    virtual void requestStartShutDown() __asm__("FUN_08304ce4");
    virtual void requestCancelShutDown() __asm__("FUN_08304c3c");
    virtual void requestStartNavigation() __asm__("FUN_08305534");
    virtual void vf8() __asm__("FUN_08304b14");
    virtual void vf9() __asm__("FUN_08304b22");
    virtual void onTimer(const CHBTimerEvent &event) __asm__("FUN_08305080");
    virtual void processEvent(const SNCUpdateEvent &event) __asm__("FUN_08304d9c");
    virtual void onUpdate(const SNCUpdateEvent &event) __asm__("FUN_08305010");
    virtual void startNavDevice() __asm__("FUN_0830537c");
    virtual void vf14() __asm__("FUN_08305344");
    virtual void vf15() __asm__("FUN_0830530c");
    virtual void vf16() __asm__("FUN_083052d4");
    virtual void vf17() __asm__("FUN_0830529c");
    virtual void vf18() __asm__("FUN_08305264");

private:
    enum ComponentKind {
        DAEMON_INTERFACE = 0,
        MOST_DEVICE = 1
    };

    void traceShutdownStatus() __asm__("FUN_08304b30");
    void traceText(int level, const char *text) __asm__("FUN_08304bd8");
    void updateStateOfOperation() __asm__("FUN_08304eb8");
    void updateDiskStatus() __asm__("FUN_08304f58");
    void updateDiskInsertStatus() __asm__("FUN_08304fac");
    void loadComponent(int kind, const char *name, int isRequired) __asm__("FUN_08305198");
    void startNavCore() __asm__("FUN_083054fc");
    void registerPowerOnOff(unsigned id, CSNCPowerOnOffClient *client) { m_powerOnOff->registerUpdate(id, client); }
    void registerStatusControl(unsigned id, CSNCNavStatusControlClient *client)
    {
        m_statusControl->registerUpdate(id, client);
    }

    CSNCPowerOnOffProxy *m_powerOnOff;
    CSNCNavStatusControlProxy *m_statusControl;
    int m_isEnabled;
    int m_isStarted;
    CHBTimer m_startTimer;
    CHBTimer m_shutdownTimer;
    CHBTimer m_cancelTimer;
    CHBTimer m_delayTimer;
    int m_isDelaying;
    int m_delayedRequest;
    CHBLogger m_logger;
    unsigned m_powerDownStatus;
    int m_stateOfOperation;
    int m_wasOperable;
    unsigned char m_diskStatus;
    unsigned char m_diskInsertStatus;
};

#endif
