#ifndef CGNETWORKMASTERDIAGNOSTICS_H
#define CGNETWORKMASTERDIAGNOSTICS_H

#pragma interface

#include "CHBString.h"

struct CGRegistryAttribute {
    int m_0[9];
    int status;
    int result;
};

class CGNetworkMasterDiagProxy {
public:
    const CGRegistryAttribute &registry() const { return m_registry; }

private:
    int m_0[16];
    CGRegistryAttribute m_registry;
};

CGNetworkMasterDiagProxy *networkMasterDiagProxy(const char *name) __asm__("FUN_08deec28");

class CGDeviceScannerControl {
public:
    void setDeviceConfigurationInvalid() __asm__("FUN_08ddd368");
};

struct CGNetworkMasterEvent {
    int m_0[6];
    int functionId;
    int status;
};

class CGNetworkMasterDiagnosticsStub {
public:
    virtual ~CGNetworkMasterDiagnosticsStub();
    virtual void vf08();
    virtual void vf0c();
    virtual void updateConfiguration(int client);
    virtual void updateRegistry(int client);
    virtual void updateDevices(int client);
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void responseTriggerConfigurationNotOk(const int &result);
    void registerStub() __asm__("FUN_08dd639c");
    void sendUpdate(int attribute) __asm__("FUN_08dd676c");

protected:
    const int &configurationClients() const { return m_configurationClients; }
    const int &registryClients() const { return m_registryClients; }
    const int &devicesClients() const { return m_devicesClients; }

    int m_4[26];
    int m_configurationClients;
    int m_registryClients;
    int m_devicesClients;
    int m_120[14];
};

class CGNetworkMasterDiagnostics : public CGNetworkMasterDiagnosticsStub {
public:
    void connect(const CHBString &networkMasterName) __asm__("FUN_08dd6490");
    void requestTriggerConfigurationNotOk() __asm__("FUN_08dd6504");
    void responseStoreDefaultRegistry(const int &result) __asm__("FUN_08dd6608");
    void responseError(int status) __asm__("FUN_08dd6678");
    void responseTriggered(int functionId) __asm__("FUN_08dd669c");
    void processEvent(const CGNetworkMasterEvent &event) __asm__("FUN_08dd66d0");

private:
    CGNetworkMasterDiagProxy *m_networkMaster;
    CGDeviceScannerControl *m_deviceScanner;
};

#endif
