#ifndef CSELFDIAGNOSISTRIGGERPRESCTRL_H
#define CSELFDIAGNOSISTRIGGERPRESCTRL_H

#pragma interface

#include "CHBTrace.h"

enum {
    DTC_ANTENNA_SHORT = 62,
    DTC_ANTENNA_OPEN = 63
};

class CHBTimer {
public:
    void start(int period, int count) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");
};

class CErrorCodeList {
public:
    const int &operator[](int i) const __asm__("FUN_080d3950");
    int count() const { return m_count; }

private:
    int m_count;
};

class CErrorEnvironment {
public:
    CErrorEnvironment();
    ~CErrorEnvironment();

private:
    int m_data;
};

class CNadPhoneClient {
public:
    virtual void client0();
    int requestAntennaState() __asm__("FUN_0895c3d0");

private:
    int m_0[6];
};

class CErrorMemoryClient {
public:
    virtual void client0();
    void setStatus(int code, const int &status, const CErrorEnvironment &environment) __asm__("FUN_08589080");

private:
    int m_0[40];
};

class CSelfDiagnosisTriggerStub {
public:
    virtual void stub0();
    virtual void stub1();
    virtual void stub2();
    virtual void stub3();
    virtual void updateTriggerMode(const int &mode);
    virtual void updateDiagMode(const int &mode);
    const int &triggerMode() const { return m_triggerMode; }

protected:
    int m_0[27];
    int m_triggerMode;
    int m_116[2];
};

class CSelfDiagnosisTriggerPresCtrl : public CSelfDiagnosisTriggerStub,
                                      public CNadPhoneClient,
                                      public CErrorMemoryClient {
public:
    void requestSetTriggerMode(const int &mode) __asm__("FUN_0895c4b8");
    void requestSetDiagMode(const int &mode) __asm__("FUN_0895c560");
    void errorStatusChanged(const CErrorCodeList &codes, const int &status) __asm__("FUN_0895cdc8");
    void processEvent() __asm__("FUN_0895c5ec");
    void responseAntennaState(const int &error, const unsigned &state) __asm__("FUN_0895c6c0");

private:
    int m_316[2];
    CHBTimer *m_timer;
    unsigned m_seconds;
    int m_pending;
    int m_firstState;
    int m_openStatus;
    int m_shortStatus;
};

#endif
