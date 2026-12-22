#ifndef CGMOSTSUBSYSTEM_H
#define CGMOSTSUBSYSTEM_H

#pragma interface

#include "CGDeviceNetworkMasterController.h"
#include "CGDeviceScanner.h"

class CHBMOSTInformationStub {
public:
    CHBMOSTInformationStub();
    virtual ~CHBMOSTInformationStub();
    virtual void vf08();
    virtual void vf0c();
    virtual void updateNetworkState(const int &state);
    virtual void vf14();
    virtual void vf18();

private:
    int m_4[28];
};

class CHBNetServiceStub {
public:
    CHBNetServiceStub();
    virtual ~CHBNetServiceStub();
    virtual void vf08();
    virtual void vf0c();
    virtual void updateAvailability(int client);
    virtual void vf14();
    virtual void requestShutdown(const int &mode);
    virtual void requestInternalError(const int &error);
    virtual void requestInitialize(const int &mode, const int &configuration);
    virtual void responseShutdown(const int &result);
    virtual void responseInternalError(const int &result);
    virtual void responseInitialized(const int &result);
    virtual void vf30();
    virtual void vf34();
    void updateFallbackMode(const int &isFallback) __asm__("FUN_08c56be4");

private:
    int m_4[30];
};

class CHBSyncRoutingStub {
public:
    CHBSyncRoutingStub();
    virtual ~CHBSyncRoutingStub();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void requestInitResource();
    virtual void requestDeinitResource();
    virtual void requestAllocationTable();
    virtual void requestChannelCount();
    virtual void responseInitResource();
    virtual void responseDeinitResource();
    virtual void responseAllocationTable();
    virtual void responseChannelCount();
    virtual void vf38();
    virtual void vf3c();

private:
    int m_4[29];
};

class CHBMOSTAddressStub {
public:
    CHBMOSTAddressStub();
    virtual ~CHBMOSTAddressStub();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();

private:
    int m_4[26];
};

class CHBNetBlockInformationStub {
public:
    CHBNetBlockInformationStub();
    virtual ~CHBNetBlockInformationStub();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void requestDeviceInfo();
    virtual void requestSetNetBlock(const unsigned short &deviceId, const unsigned char &instanceId,
                                    const CHBMessageStream &data);
    virtual void requestNetBlock(const unsigned short &deviceId, const int &position);
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    void updateFallbackMode(const int &isFallback) __asm__("FUN_08de9d18");

private:
    int m_4[37];
};

class CHBSubsystemBase {
public:
    CHBSubsystemBase();
    virtual ~CHBSubsystemBase();

private:
    int m_4[4];
};

class CHBSubsystemConfiguration {
public:
    CHBSubsystemConfiguration();
    ~CHBSubsystemConfiguration();

private:
    int m_0[4];
};

class CGNetworkMasterDiagnosticsHandler : public CHBNetworkMasterDiagStub {
public:
    CGNetworkMasterDiagnosticsHandler(CHBMOSTDeviceFactory *factory);
    ~CGNetworkMasterDiagnosticsHandler();
    void setDeviceScanner(CGDeviceScanner *scanner) { m_deviceScanner = scanner; }

private:
    int m_0[45];
    CGDeviceScanner *m_deviceScanner;
};

class CHBNetBlockInformationHandler {
public:
    CHBNetBlockInformationHandler(CHBMOSTInformation *information, CHBNetServiceWrapper *netService);
    ~CHBNetBlockInformationHandler();
    void setFallbackMode(int isFallback) __asm__("FUN_08dd8560");

private:
    int m_0[16];
};

class CHBMOSTSubsystemFactory : public CHBMOSTDeviceFactory {
public:
    virtual void setNetworkMasterController(CGDeviceNetworkMasterController *controller);
};

class CGMOSTSubSystem : public CHBMOSTInformationStub,
                        public CHBNetServiceStub,
                        public CHBSyncRoutingStub,
                        public CHBMOSTAddressStub,
                        public CHBNetBlockInformationStub,
                        public CHBSubsystemBase,
                        public CHBServiceStatusListener,
                        public CHBMostEventListener,
                        public CHBMOSTServiceBrokerListener,
                        public CHBNetServiceErrorListener,
                        public CHBNetServiceTimeoutListener,
                        public CHBMostMessageListener {
public:
    CGMOSTSubSystem(CHBMOSTSubsystemFactory *factory);
    virtual ~CGMOSTSubSystem();
    virtual void requestInitialize(const int &mode, const int &configuration) __asm__("FUN_08dd49f4");
    virtual void requestShutdown(const int &mode);
    virtual void requestInternalError(const int &error);
    virtual void requestInitResource();
    virtual void requestDeinitResource();
    virtual void requestAllocationTable();
    virtual void requestChannelCount();
    virtual void requestDeviceInfo();
    virtual void requestSetNetBlock(const unsigned short &deviceId, const unsigned char &instanceId,
                                    const CHBMessageStream &data) __asm__("FUN_08dd4c54");
    virtual void requestNetBlock(const unsigned short &deviceId, const int &position) __asm__("FUN_08dd4dd4");
    virtual void processEvent(const CHBServiceStatusEvent &event) __asm__("FUN_08dd6010");
    virtual void processEvent(const CHBMostChipEvent &event) __asm__("FUN_08dd4e04");
    virtual void processEvent(const CHBMOSTServiceEvent &event);
    virtual void processEvent(const CHBNetServiceErrorEvent &event);
    virtual void processEvent(const CHBNetServiceTimeoutEvent &event);
    virtual void processExternalMessage(const CHBMostReceivedEvent &event);

private:
    void initialize() __asm__("FUN_08dd4cf8");
    void setFallbackMode(int isFallback) __asm__("FUN_08dd4ca8");
    void dumpPublicRegistry() __asm__("FUN_08dd5dc4");
    void dumpRegistry() __asm__("FUN_08dd5e88");
    void dumpLogDevRegistry() __asm__("FUN_08dd5f48");
    CHBMOSTInformation *information() { return reinterpret_cast<CHBMOSTInformation *>(this); }

    CHBSubsystemConfiguration m_configuration;
    CHBMOSTSubsystemFactory *m_factory;
    int m_isMonitored;
    CHBMOSTServiceBrokerProxy *m_broker;
    CHBMOSTDiagnostics m_diagnostics;
    CGNetworkMasterDiagnosticsHandler m_networkMasterDiagnostics;
    CHBNetServiceWrapper m_netService;
    CGDeviceScanner *m_deviceScanner;
    CHBNetworkMasterShadow *m_networkMaster;
    CHBMOSTMsgDispatcher m_dispatcher;
    CGDeviceNetworkMasterController *m_networkMasterController;
    CHBNetBlockInformationHandler m_netBlockInformation;
};

#endif
