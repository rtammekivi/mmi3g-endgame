#ifndef CIOCPRESCTRLFOTTEMPERATURE_H
#define CIOCPRESCTRLFOTTEMPERATURE_H

#pragma interface

#include "CIOCPresCtrlDevices.h"
#include "CSGOnOffClientBase.h"

class CSGOnOffBroker {
public:
    static void release(const char *name) __asm__("FUN_0876b6b0");
};

class CFotStatus : public CSGOnOffClientBaseBroker {
public:
    const int &value() const { return m_value; }
    int state() const { return m_state; }

private:
    int m_0[32];
    int m_value;
    int m_84[14];
    int m_state;
};

class CFotTemperatureAccess {
public:
    int stop() __asm__("FUN_08c5d4d0");
    void detach(CLogDevClient *client) __asm__("FUN_08c6e32c");
};

class CFotTemperatureDevice {
public:
    CFotTemperatureAccess *access() __asm__("FUN_08754e54");
    void detach(CLogDevClient *client) __asm__("FUN_08c6f068");
};

class CIOCPresCtrlFotTemperature : public CIOCPresCtrlDevice, public CLogDevClient, public CHBClient_0876c280 {
public:
    virtual ~CIOCPresCtrlFotTemperature();
    virtual void requestReadInt(const long long &key);
    virtual void requestReadArray(const long long &key);
    virtual void onEvent();
    virtual void onMessage(CHBMessage *message);

private:
    CSPHPersistenceStub *m_stub;
    CFotTemperatureDevice *m_device;
    CFotStatus *m_boloMode;
    int m_connected;
    int m_temperature;
};

#endif
