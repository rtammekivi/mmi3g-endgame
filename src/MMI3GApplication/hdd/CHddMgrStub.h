#ifndef CHDDMGRSTUB_H
#define CHDDMGRSTUB_H

#pragma interface

#include "CHBStub.h"
#include "CHddMgrTypes.h"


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
    CHddOperation m_operation;
    CHddTemperature m_temperature;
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
    CHddOperation m_operation;
    CHddTemperature m_temperature;
    CHddSmartValues m_smartValues;
    int m_driveStatus;
    int m_selfTest;
    CHddModes m_modes;
    int m_driveStateValid;
    int m_powerModeValid;
    int m_operationValid;
    int m_temperatureValid;
    int m_smartValuesValid;
    int m_driveStatusValid;
    int m_selfTestValid;
    int m_modesValid;
};

#endif
