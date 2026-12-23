#ifndef CGNETWORKMASTERDIAGNOSTICS_H
#define CGNETWORKMASTERDIAGNOSTICS_H

#pragma interface

#include "CHBString.h"

class CHBMOSTDeviceFactory;

struct CGRegistryAttribute {
    int m_0[9];
    int status;
    int result;
};

class CGNetworkMasterDiagListener;

class CGNetworkMasterDiagProxy {
public:
    void removeListener(CGNetworkMasterDiagListener *listener) __asm__("FUN_08deec9c");
    void release() __asm__("FUN_08deec54");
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
    CGNetworkMasterDiagnosticsStub();
    virtual ~CGNetworkMasterDiagnosticsStub();
    virtual void vf08();
    virtual void vf0c();
    virtual void updateConfiguration(int client) __asm__("FUN_08dee128");
    virtual void updateRegistry(int client) __asm__("FUN_08dee0ec");
    virtual void updateDevices(int client) __asm__("FUN_08dee0b0");
    virtual void updateRescan(int client) __asm__("FUN_08dee074");
    virtual void updateMonitoring(int client) __asm__("FUN_08dee038");
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void responseTriggerConfigurationNotOk(const int &result);
    virtual void vf34();
    virtual void vf38();
    void sendUpdate(int attribute) __asm__("FUN_08dd676c");

protected:
    const int &configurationClients() const { return m_configurationClients; }
    const int &registryClients() const { return m_registryClients; }
    const int &devicesClients() const { return m_devicesClients; }

    int m_4[26];
    int m_configurationClients;
    int m_registryClients;
    int m_devicesClients;
    int m_120[9];
};

class CGNetworkMasterDiagListener {
public:
    CGNetworkMasterDiagListener();
    virtual ~CGNetworkMasterDiagListener();
    virtual void processEvent(const CGNetworkMasterEvent &event);

private:
    int m_4[3];
};

class CGNetworkMasterDiagnostics : public CGNetworkMasterDiagnosticsStub, public CGNetworkMasterDiagListener {
public:
    CGNetworkMasterDiagnostics(CHBMOSTDeviceFactory *factory);
    virtual ~CGNetworkMasterDiagnostics();
    void disconnect() __asm__("FUN_08dd639c");
    void connect(const CHBString &networkMasterName) __asm__("FUN_08dd6490");
    void requestTriggerConfigurationNotOk() __asm__("FUN_08dd6504");
    void responseStoreDefaultRegistry(const int &result) __asm__("FUN_08dd6608");
    void responseError(int status) __asm__("FUN_08dd6678");
    void responseTriggered(int functionId) __asm__("FUN_08dd669c");
    virtual void processEvent(const CGNetworkMasterEvent &event) __asm__("FUN_08dd66d0");

private:
    CHBMOSTDeviceFactory *m_factory;
    CGNetworkMasterDiagProxy *m_networkMaster;
    CGDeviceScannerControl *m_deviceScanner;
};

#endif
