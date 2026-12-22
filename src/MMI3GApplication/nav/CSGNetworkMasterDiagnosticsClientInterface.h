#ifndef CSGNETWORKMASTERDIAGNOSTICSCLIENTINTERFACE_H
#define CSGNETWORKMASTERDIAGNOSTICSCLIENTINTERFACE_H

#pragma interface

#include "CHBNetServiceInterfaces.h"

struct CSGNetworkMasterDiagnosticsAttributes {
    const int &configurationCount() const { return m_configurationCount; }
    const int &deviceCount() const { return m_deviceCount; }
    const int &rescanCount() const { return m_rescanCount; }
    const int &conflictCount() const { return m_conflictCount; }
    const int &noAnswerCount() const { return m_noAnswerCount; }
    const unsigned char &configuration() const { return m_configuration; }

    int m_configurationCount;
    int m_deviceCount;
    int m_rescanCount;
    int m_conflictCount;
    int m_noAnswerCount;
    unsigned char m_configuration;
};

struct CSGNetworkMasterDiagnosticsStubMessage : public CHBStubMessage {
    CSGNetworkMasterDiagnosticsAttributes &data() { return m_data; }

    CSGNetworkMasterDiagnosticsAttributes m_data;
};

class CSGNetworkMasterDiagnosticsClientStub : public CHBStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_08dede24");
    void updateConfiguration(unsigned char configuration) __asm__("FUN_08dedffc");

private:
    CSGNetworkMasterDiagnosticsStubMessage *createMessage(CHBStubClient &client) __asm__("FUN_08dedd50");
    const int &configurationCount() const { return m_attributes.m_configurationCount; }
    const int &deviceCount() const { return m_attributes.m_deviceCount; }
    const int &rescanCount() const { return m_attributes.m_rescanCount; }
    const int &conflictCount() const { return m_attributes.m_conflictCount; }
    const int &noAnswerCount() const { return m_attributes.m_noAnswerCount; }
    const unsigned char &configuration() const { return m_attributes.m_configuration; }

    CSGNetworkMasterDiagnosticsAttributes m_attributes;
    int m_configurationCountState;
    int m_deviceCountState;
    int m_rescanCountState;
    int m_conflictCountState;
    int m_noAnswerCountState;
    int m_configurationState;
};

struct CSGNetworkMasterDiagnosticsMessage : public CHBInterfaceMessage {
    const CSGNetworkMasterDiagnosticsMessage &data() const { return *this; }
    const int &result() const { return m_result; }

    int m_result;
};

class CSGNetworkMasterDiagnosticsClientProxy : public CHBInterfaceProxy {
public:
    void handleMessage(const CSGNetworkMasterDiagnosticsMessage &message) __asm__("FUN_08deef10");

private:
    int m_responseState;
    int m_result;
};

#endif
