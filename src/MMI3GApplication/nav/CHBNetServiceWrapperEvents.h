#ifndef CHBNETSERVICEWRAPPEREVENTS_H
#define CHBNETSERVICEWRAPPEREVENTS_H

#pragma interface

#include "CHBMOSTInformation.h"

class CHBNetServiceErrorEvent;
class CHBNetServiceTimeoutEvent;

struct CHBMOSTServiceEvent {
    enum { REGISTER = 1, DEREGISTER, INSTANCE_CHANGED };

    int m_0[5];
    unsigned char type;
    unsigned short fblockKey;
    unsigned char instanceId;
};

struct CHBServiceStatusEvent {
    int m_0[6];
    int type;
    int status;
};

struct CHBMostMessageHeader;

struct CHBMostOutMessage {
    CHBMostOutMessage();
    ~CHBMostOutMessage();

    int deviceId() const { return address[1] | address[0] << 8; }
    int functionId() const { return function[1] | function[0] << 8; }
    int dataLength() const { return length[1] | length[0] << 8; }
    int fblockKey() const { return instanceId | fblockId << 8; }
    const int &status() const { return m_status; }
    const unsigned char &fblock() const { return fblockId; }
    const unsigned char &instance() const { return instanceId; }
    const unsigned char &operation() const { return opType; }
    void setFBlock(unsigned char id) { fblockId = id; }
    void setInstance(unsigned char id) { instanceId = id; }
    void setOperation(unsigned char type) { opType = type; }
    void setStatus(int handle, int code)
    {
        m_status = handle;
        m_40 = code;
    }
    void setDeviceId(unsigned short deviceId)
    {
        address[0] = deviceId >> 8;
        address[1] = deviceId;
    }
    void setFunctionId(unsigned short functionId)
    {
        function[0] = functionId >> 8;
        function[1] = functionId;
    }
    void setDataLength(unsigned short size)
    {
        length[0] = size >> 8;
        length[1] = size;
    }

    CHBMostOutMessage &copyHeader(const CHBMostOutMessage &other) __asm__("FUN_0808d22c");
    CHBMostOutMessage &copyHeader(const CHBMostMessageHeader &header) __asm__("FUN_0808d22c");
    CHBMostOutMessage &assign(const CHBMostOutMessage &other) __asm__("FUN_0808cde8");
    CHBMostOutMessage &operator=(const CHBMostOutMessage &other)
    {
        copyHeader(other);
        data = other.data;
        m_status = other.m_status;
        m_40 = other.m_40;
        return *this;
    }

    unsigned char address[2];
    unsigned char fblockId;
    unsigned char instanceId;
    unsigned char function[2];
    unsigned char opType;
    unsigned char length[2];
    CHBMessageStream data;
    int m_status;
    int m_40;
};

struct CHBFBlockId {
    CHBFBlockId(unsigned short key)
    {
        instanceId = key;
        fblockId = key >> 8;
    }

    unsigned char fblockId;
    unsigned char instanceId;
};

class CHBMOSTServiceBrokerListener {
public:
    CHBMOSTServiceBrokerListener();
    virtual ~CHBMOSTServiceBrokerListener();
    virtual void processEvent(const CHBMOSTServiceEvent &event);

private:
    int m_4[3];
};

class CHBServiceStatusListener {
public:
    CHBServiceStatusListener();
    virtual ~CHBServiceStatusListener();
    virtual void processEvent(const CHBServiceStatusEvent &event);

private:
    int m_4[3];
};

class CHBNetServiceErrorListener {
public:
    CHBNetServiceErrorListener();
    virtual ~CHBNetServiceErrorListener();
    virtual void processEvent(const CHBNetServiceErrorEvent &event);

private:
    int m_4[3];
};

class CHBNetServiceTimeoutListener {
public:
    CHBNetServiceTimeoutListener();
    virtual ~CHBNetServiceTimeoutListener();
    virtual void processEvent(const CHBNetServiceTimeoutEvent &event);

private:
    int m_4[3];
};

class CHBSyncJobMap {
public:
    CHBSyncJobMap(int allowDuplicates);
    ~CHBSyncJobMap();

    struct Entry {
        CHBString handle;
        int token;
    };

    int insert(const CHBString &handle, const int &token) __asm__("FUN_08ddfdec");
    int find(const CHBString &handle) const __asm__("FUN_0861eab8");
    Entry &at(int index) __asm__("FUN_08ddf380");
    void removeAt(int index) __asm__("FUN_086a2c88");

private:
    int m_0[7];
};

class CHBMOSTServiceList : public CHBMOSTServiceAddressList {
public:
    CHBMOSTServiceList(int allowDuplicates);
    ~CHBMOSTServiceList();
};

class CHBNetServiceWrapper : public CHBMOSTServiceBrokerListener,
                             public CHBServiceStatusListener,
                             public CHBMostEventListener,
                             public CHBNetServiceErrorListener,
                             public CHBNetServiceTimeoutListener {
public:
    CHBNetServiceWrapper(CHBMOSTInformation *information, CHBMOSTDiagnostics *diagnostics);
    virtual ~CHBNetServiceWrapper();
    virtual void processEvent(const CHBMOSTServiceEvent &event) __asm__("FUN_08ddf534");
    virtual void processEvent(const CHBServiceStatusEvent &event) __asm__("FUN_08ddf650");
    virtual void processEvent(const CHBMostChipEvent &event) __asm__("FUN_08ddf9b0");
    virtual void processEvent(const CHBNetServiceErrorEvent &event) __asm__("FUN_08dde544");
    virtual void processEvent(const CHBNetServiceTimeoutEvent &event) __asm__("FUN_08dde5b0");

    unsigned short deviceId() const { return m_deviceId; }
    int transmit(const CHBMostOutMessage &message) __asm__("FUN_08dde81c");
    void sendMessage(unsigned short deviceId, unsigned char fblockId, unsigned char instanceId,
                     unsigned short functionId, unsigned char opType, unsigned short size, const unsigned char *data)
        __asm__("FUN_08dde974");
    void initialize(int mode, int configuration) __asm__("FUN_08ddf0a0");
    void shutdown(int mode) __asm__("FUN_08dde604");
    void triggerInternalError(int error) __asm__("FUN_08dde64c");
    void reportInternalError(int error) __asm__("FUN_08dde68c");
    void setRegistryValid(int isValid) __asm__("FUN_08dde6cc");
    void changeFBlockRequest(const CHBMOSTServiceAddress &address, int instanceId) __asm__("FUN_08ddeb00");
    void getAllocationTable(const unsigned char &start, const unsigned char &length) __asm__("FUN_08ddeb78");
    void setConfigurationState(unsigned char state) __asm__("FUN_08dded74");
    int connectPacketizer(unsigned short deviceId, unsigned char fblockId, unsigned char instanceId,
                          unsigned short functionId, unsigned char opType) __asm__("FUN_08ddefb4");
    int disconnectPacketizer(unsigned short deviceId, unsigned char fblockId, unsigned char instanceId,
                             unsigned short functionId, unsigned char opType) __asm__("FUN_08ddefe8");
    void requestNetBlock(unsigned short deviceId, int position) __asm__("FUN_08ddef00");
    void setExclusiveMessageTransmissionMode(const int &mode) __asm__("FUN_08ddf01c");
    int isOwnFBlock(const CHBFBlockId &id) __asm__("FUN_08ddea20");
    int isRemoteFBlock(const CHBFBlockId &id) __asm__("FUN_08ddea90");

    void syncDeinitResource(const CHBString &handle) __asm__("FUN_08ddfe28");
    void syncInitResource(const CHBString &handle, int channelCount, int blockWidth) __asm__("FUN_08ddff64");

private:
    void onAllocTableResult(unsigned char start, const CHBMessageStream &table) __asm__("FUN_08dde464");
    void onInitialized(int isInitialized) __asm__("FUN_08dde4d0");
    void onNetOn(unsigned mpr, unsigned sbc) __asm__("FUN_08dde784");
    void onNetOff() __asm__("FUN_08ddee08");
    void onSyncDeinitResourceCompleted(const CHBString &handle, int result, const CHBMessageStream &details) __asm__("FUN_08ddf7c4");
    void onSyncInitResourceCompleted(const CHBString &handle, const CHBString &connection, int result,
                                     const CHBMessageStream &details, const CHBMessageStream &channels) __asm__("FUN_08ddf898");

    unsigned short m_deviceId;
    int m_isSlave;
    CHBMOSTInformation *m_information;
    int m_buffer[15];
    unsigned short m_threadId;
    CHBMOSTServiceBrokerProxy *m_broker;
    CHBMOSTServiceList m_services;
    int m_isSyncAvailable;
    unsigned char m_boundary;
    int m_200;
    int m_204;
    CHBMOSTDiagnostics *m_diagnostics;
    CHBSyncJobMap m_syncJobs;
};

#endif
