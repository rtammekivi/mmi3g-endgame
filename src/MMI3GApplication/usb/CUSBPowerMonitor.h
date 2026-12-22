#ifndef CUSBPOWERMONITOR_H
#define CUSBPOWERMONITOR_H

#pragma interface

#include "CHBTrace.h"

enum EUSBPowerState {
    USB_POWER_ON = 1,
    USB_POWER_OFF = 2
};

class CUSBPowerEvent {
public:
    CUSBPowerEvent(const int &type);
    CUSBPowerEvent(const int &type, EUSBPowerState powerState);
    CUSBPowerEvent(const int &type, int error);
    CUSBPowerEvent(const int &type, int overcurrent, int port, int value);
    ~CUSBPowerEvent();
    void send() __asm__("FUN_089c3078");

private:
    int m_type;
    EUSBPowerState m_powerState;
    int m_overcurrent;
    int m_port;
    int m_value;
    int m_error;
};

struct CUSBOvercurrentStatus {
    int m_port;
    int m_value;
    int m_overcurrent;
};

class CUSBPowerMonitor {
public:
    int requestPowerState() __asm__("FUN_089c3098");
    int waitForOvercurrent() __asm__("FUN_089c357c");
    int switchPower() __asm__("FUN_089c3798");

private:
    int isStopped() const { return m_stopped != 0; }

    int m_0[5];
    int m_stopped;
    int m_18[3];
    int m_powerOn;
    int m_28;
    int m_device;
};

#endif
