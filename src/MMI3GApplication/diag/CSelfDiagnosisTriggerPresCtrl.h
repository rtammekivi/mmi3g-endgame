#ifndef CSELFDIAGNOSISTRIGGERPRESCTRL_H
#define CSELFDIAGNOSISTRIGGERPRESCTRL_H

#pragma interface

#include "CHBTrace.h"
#include "CHBString.h"
#include "CSGTelephonyDevicePhoneClientBase.h"
#include "CSGErrorMemoryAppClientBase.h"

enum {
    DTC_ANTENNA_SHORT = 62,
    DTC_ANTENNA_OPEN = 63
};

class CHBTimerHandler {
public:
    CHBTimerHandler();
    virtual ~CHBTimerHandler();
    virtual void processEvent() = 0;

private:
    int m_data[3];
};

class CHBTimer {
public:
    CHBTimer(CHBTimerHandler *handler);
    ~CHBTimer();
    void start(int period, int count) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");

private:
    int m_data[4];
};

class CErrorCodeList {
public:
    CErrorCodeList();
    ~CErrorCodeList();
    const int &operator[](int i) const __asm__("FUN_080d3950");
    void append(const int &code) __asm__("FUN_0806bec8");
    int count() const { return m_count; }

private:
    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
};

struct CInterfaceVersion {
    CInterfaceVersion(const CInterfaceVersion &other);

    int m_data[3];
};

class CErrorEnvironment {
public:
    CErrorEnvironment();
    ~CErrorEnvironment();

private:
    int m_data;
};

class CSelfDiagnosisTriggerStub {
public:
    CSelfDiagnosisTriggerStub();
    virtual ~CSelfDiagnosisTriggerStub();
    virtual void onMessage(CHBMessage *msg);
    virtual CInterfaceVersion getInterfaceVersion();
    virtual void updateTriggerMode(const int &mode) __asm__("FUN_091a4aa0");
    virtual void updateDiagMode(const int &mode) __asm__("FUN_091a4a68");
    virtual void requestSetTriggerMode(const int &mode) = 0;
    virtual void requestSetDiagMode(const int &mode) = 0;
    virtual void clientAttached() __asm__("FUN_0895c3b4");
    virtual void clientDetached() __asm__("FUN_0895c3c2");
    const int &triggerMode() const { return m_triggerMode; }

protected:
    int m_0[27];
    int m_triggerMode;
    int m_116[2];
};

class CErrorMemoryListener {
public:
    CErrorMemoryListener();
    virtual ~CErrorMemoryListener();
    virtual void onMessage(CHBMessage *msg);
    virtual CInterfaceVersion getInterfaceVersion();
    virtual void errorStatusChanged(const CErrorCodeList &codes, const int &status) = 0;
    virtual void clientAttached();
    virtual void clientDetached();

private:
    int m_data[26];
};

class CConsoleClient {
public:
    CConsoleClient();
    virtual ~CConsoleClient();

private:
    int m_data[4];
};

class CSelfDiagnosisTriggerPresCtrl : public CSelfDiagnosisTriggerStub,
                                      public CSGTelephonyDevicePhoneClientBase,
                                      public CSGErrorMemoryAppClientBase,
                                      public CErrorMemoryListener,
                                      public CConsoleClient,
                                      public CHBTimerHandler {
public:
    CSelfDiagnosisTriggerPresCtrl();
    virtual ~CSelfDiagnosisTriggerPresCtrl();
    virtual CInterfaceVersion getInterfaceVersion() __asm__("FUN_0895c494");
    virtual void requestSetTriggerMode(const int &mode) __asm__("FUN_0895c4b8");
    virtual void requestSetDiagMode(const int &mode) __asm__("FUN_0895c560");
    virtual void errorStatusChanged(const CErrorCodeList &codes, const int &status) __asm__("FUN_0895cdc8");
    virtual void processEvent() __asm__("FUN_0895c5ec");
    virtual void responseAntennaState(const int &error, const unsigned &state) __asm__("FUN_0895c6c0");
    virtual void responseError(const int &error) __asm__("FUN_0895ca18");
    virtual void notify1() __asm__("FUN_0895c438");
    virtual void notify2() __asm__("FUN_0895c474");

private:
    CHBTimer *m_timer;
    unsigned m_seconds;
    int m_pending;
    int m_firstState;
    int m_openStatus;
    int m_shortStatus;
};

#endif
