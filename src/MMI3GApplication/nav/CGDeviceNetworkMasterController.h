#ifndef CGDEVICENETWORKMASTERCONTROLLER_H
#define CGDEVICENETWORKMASTERCONTROLLER_H

#pragma interface

#include "CHBLogFuncBase.h"
#include "CHBMOSTServiceAddress.h"

class CHBMOSTPropertyListener;

class CHBNetworkMasterProperty {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void invalidate();
    void setPendingError(unsigned char code) __asm__("FUN_08099b74");
    void setErrorData(const CHBMessageStream &data) __asm__("FUN_08099bc4");
    void setTarget(int target) __asm__("FUN_08099c64");
    int send() __asm__("FUN_08099b1a");
    void registerClient(CHBMOSTPropertyListener *client) __asm__("FUN_08099e90");
};

class CHBConfigurationProperty : public CHBNetworkMasterProperty {
public:
    int setState(int state) __asm__("FUN_08de6278");
    int setDelta(const CHBMessageStream &delta) __asm__("FUN_08de62d4");

private:
    int m_4[105];
};

class CHBCentralRegistryProperty : public CHBNetworkMasterProperty {
public:
    int hasFilter() const __asm__("FUN_08de64f8");
    const CHBMessageStream &filter() const __asm__("FUN_08de64dc");
    int setEntries(const CHBMessageStream &entries) __asm__("FUN_08de6514");

private:
    int m_4[116];
};

class CHBContextProperty : public CHBNetworkMasterProperty {
private:
    int m_4[88];
};

class CHBMaxNodeProperty : public CHBNetworkMasterProperty {
public:
    int setNode(unsigned char node) __asm__("FUN_08de67b8");

private:
    int m_4[88];
};

class CGDeviceNetworkMaster {
public:
    CHBConfigurationProperty &configuration() { return m_configuration; }
    CHBCentralRegistryProperty &centralRegistry() { return m_centralRegistry; }
    CHBContextProperty &context() { return m_context; }
    CHBMaxNodeProperty &maxNode() { return m_maxNode; }

private:
    int m_0[46];
    CHBConfigurationProperty m_configuration;
    CHBCentralRegistryProperty m_centralRegistry;
    CHBContextProperty m_context;
    CHBMaxNodeProperty m_maxNode;
};

class CGNetworkMasterBrokerListener;
class CGNetworkMasterControlListener;

class CHBMOSTServiceBroker {
public:
    void request(int id, CGNetworkMasterBrokerListener *listener) __asm__("FUN_0808a094");
    void release() __asm__("FUN_0808a034");
    const CHBMOSTServiceAddressList &services() const { return m_services; }
    int servicesState() const { return m_servicesState; }

private:
    int m_0[83];
    CHBMOSTServiceAddressList m_services;
    int m_364[24];
    int m_servicesState;
};

class CHBMOSTControl {
public:
    void request(int id, CGNetworkMasterControlListener *listener) __asm__("FUN_08088618");
    void release() __asm__("FUN_080885b8");
    const unsigned char &maxNode() const { return m_maxNode; }
    const int &communicationState() const { return m_communicationState; }
    int maxNodeState() const { return m_maxNodeState; }
    int communicationStatus() const { return m_communicationStatus; }

private:
    int m_0[25];
    unsigned char m_maxNode;
    int m_communicationState;
    int m_maxNodeState;
    int m_communicationStatus;
};

struct CHBProxyResponse {
    int m_0[7];
    unsigned id;
};

struct CHBPropertyEvent {
    int m_0[5];
    int opType;
    unsigned short fblockKey;
    unsigned short functionId;
    int m_28[2];
    int source;
};

class CGDeviceNetworkMasterController;

class CHBMOSTPropertyListener {
public:
    virtual ~CHBMOSTPropertyListener();
    virtual void vf08();
    virtual void processUnknown(const CHBPropertyEvent &event);

private:
    int m_4[3];
};

class CGNetworkMasterPropertyListener : public CHBMOSTPropertyListener {
public:
    CGNetworkMasterPropertyListener(CGDeviceNetworkMasterController *controller);
    virtual ~CGNetworkMasterPropertyListener();
    void processEvent(const CHBPropertyEvent &event) __asm__("FUN_08dd9bc0");
    void processRequest(const CHBPropertyEvent &event) __asm__("FUN_08dda784");
    void processCentralRegistry(const CHBPropertyEvent &event) __asm__("FUN_08dda300");
    void processContext(const CHBPropertyEvent &event) __asm__("FUN_08dd9e14");
    void disconnect() __asm__("FUN_08dd9aec");
    void connect() __asm__("FUN_08dd9b48");
    void processMaxNode(const CHBPropertyEvent &event) __asm__("FUN_08dd9c1c");
    void processConfiguration(const CHBPropertyEvent &event) __asm__("FUN_08dd9c9c");
    void appendRegistryEntry(const CHBMOSTServiceAddress &address, CHBMessageStream &stream, const int &scope)
        __asm__("FUN_08dd9d9c");

private:
    CGDeviceNetworkMasterController *m_controller;
};

class CGNetworkMasterBrokerListener {
public:
    CGNetworkMasterBrokerListener(CGDeviceNetworkMasterController *controller);
    virtual ~CGNetworkMasterBrokerListener();
    void processResponse(const CHBProxyResponse &response) __asm__("FUN_08dd9f10");

private:
    int m_4[3];
    CGDeviceNetworkMasterController *m_controller;
};

class CGNetworkMasterControlListener {
public:
    CGNetworkMasterControlListener(CGDeviceNetworkMasterController *controller);
    virtual ~CGNetworkMasterControlListener();
    void processResponse(const CHBProxyResponse &response) __asm__("FUN_08dda010");
    void updateMaxNode() __asm__("FUN_08dd9fe0");
    void updateConfiguration() __asm__("FUN_08dd9ff8");

private:
    int m_4[3];
    CGDeviceNetworkMasterController *m_controller;
};

class CHBMOSTDeviceFactory {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual CGDeviceNetworkMaster *createNetworkMaster(int threadId, CGNetworkMasterPropertyListener *listener);
};

class CGDeviceNetworkMasterController {
public:
    CGDeviceNetworkMasterController(CHBMOSTDeviceFactory *factory, void *context, const char *brokerName,
                                    const char *controlName);
    virtual ~CGDeviceNetworkMasterController();

    CGDeviceNetworkMaster *device() const { return m_device; }
    CHBMOSTServiceBroker *broker() const { return m_broker; }
    CHBMOSTControl *control() const { return m_control; }
    void setConnected(int isConnected) { m_isConnected = isConnected; }
    void updateMaxNode() __asm__("FUN_08dd99fc");
    void updateConfiguration() __asm__("FUN_08dd9a6c");

private:
    bool writeMaxNode();
    bool writeConfiguration();

    int m_isConnected;
    CHBMOSTDeviceFactory *m_factory;
    const char *m_brokerName;
    const char *m_controlName;
    CHBMOSTServiceBroker *m_broker;
    CHBMOSTControl *m_control;
    void *m_context;
    CGNetworkMasterPropertyListener m_propertyListener;
    CGNetworkMasterBrokerListener m_brokerListener;
    CGNetworkMasterControlListener m_controlListener;
    CGDeviceNetworkMaster *m_device;
};

#endif
