#ifndef CHDDMGRSTUB_H
#define CHDDMGRSTUB_H

#pragma interface

#include "CHBStub.h"
#include "CHddMgrSmart.h"

class CHddTemperature {
public:
    CHddTemperature &operator=(const CHddTemperature &temperature) __asm__("FUN_08539438");

private:
    int m_data[2];
};

class CHddOperability {
public:
    CHddOperability &operator=(const CHddOperability &operability) __asm__("FUN_085393c0");

private:
    int m_data[2];
};

class CHddModes {
public:
    CHddModes &operator=(const CHddModes &modes) __asm__("FUN_08539a3a");

private:
    int m_data[5];
};

class CHddMgrFailure : public CHBStubMessage {
public:
    CHddMgrFailure(const CHBProcess &process, int result, unsigned id);

private:
    char m_data[628];
};

class CHddMgrAttributeMessage : public CHBStubMessage {
public:
    int m_driveState;
    int m_powerMode;
    CHddTemperature m_temperature;
    CHddOperability m_operability;
    CHddSmartValues m_smartValues;
    int m_driveStatus;
    int m_selfTest;
    CHddModes m_modes;
};

class CHddMgrStub : public CHBStub {
public:
    void requestFailed(unsigned id) __asm__("FUN_0853a9c4");
    void sendAttribute(unsigned id) __asm__("FUN_0853b98c");

private:
    CHddMgrAttributeMessage *createMessage(const CHBStubClient &client) __asm__("FUN_0853a984");
    const int &driveState() const { return m_driveState; }
    const int &powerMode() const { return m_powerMode; }

    int m_driveState;
    int m_powerMode;
    CHddTemperature m_temperature;
    CHddOperability m_operability;
    CHddSmartValues m_smartValues;
    int m_driveStatus;
    int m_selfTest;
    CHddModes m_modes;
    int m_driveStateValid;
    int m_powerModeValid;
    int m_temperatureValid;
    int m_operabilityValid;
    int m_smartValuesValid;
    int m_driveStatusValid;
    int m_selfTestValid;
    int m_modesValid;
};

#endif
