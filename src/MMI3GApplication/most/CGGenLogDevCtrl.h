#ifndef CGGENLOGDEVCTRL_H
#define CGGENLOGDEVCTRL_H

#include "CGSyncSrcSRM.h"

#pragma interface

extern const CHBTraceInfo generalCtrlInfo __asm__("d_09d7d970");
extern const char generalCtrlFile[] __asm__("d_09980850");

enum {
    REASON_STATUS = 1,
    REASON_ERROR = 4,
    REASON_RESULT = 7,
    REASON_TIMEOUT = 8,
    REASON_CONNECTED = 11,
    REASON_DISCONNECTED = 12,
    REASON_INTERNAL_ERROR = 14
};

enum {
    FUNCTION_ALLOCATE = 0x101,
    FUNCTION_DEALLOCATE = 0x102,
    FUNCTION_CONNECT = 0x111,
    FUNCTION_DISCONNECT = 0x112,
    FUNCTION_EXT_ALLOCATE = 0xfe1,
    FUNCTION_EXT_DEALLOCATE = 0xfe2
};

enum {
    PENDING_NONE = 0,
    PENDING_ALLOCATE = 1,
    PENDING_DEALLOCATE = 2
};

struct CLogDevEvent {
    int m_0[5];
    int m_reason;
    unsigned short m_24;
    unsigned short m_function;
};

struct CLogDevAddress {
    char m_0[66];
    unsigned short m_66;
};

class CByteAttribute {
public:
    unsigned char value() const { return get(); }

private:
    int get() const __asm__("FUN_0809d03c");

    int m_0[6];
};

class CIntAttribute {
public:
    int value() const __asm__("FUN_0809d03c");

private:
    int m_0[6];
};

class CPayloadAttribute {
public:
    const CMostPayload &value() const __asm__("FUN_0809baa4");

private:
    int m_0[6];
};

class CLogDevMethod {
public:
    int addListener(void *listener) __asm__("FUN_08c6dc20");
    int startNotificationCheck() __asm__("FUN_08c6d43a");
    int isErrorPending() const __asm__("FUN_0843cf3c");
    int errorCode() __asm__("FUN_080b40c0");
    CMostPayload errorData() __asm__("FUN_08409f90");
    void clear() __asm__("FUN_0836dbf4");

private:
    char m_0[432];
};

class CLogDevDiagnostics {
public:
    virtual void v0();
    virtual void v1();
    virtual void allocateStarted(unsigned device, unsigned block, unsigned instance, unsigned source);
    virtual void allocateDone(unsigned device, unsigned block, unsigned instance, unsigned source, const CMostPayload &channels);
    virtual void allocateFailed(unsigned code, const CMostPayload &data, unsigned device, unsigned block, unsigned instance, unsigned source);
    virtual void allocateTimeout(unsigned device, unsigned block, unsigned instance, unsigned source);
    virtual void deallocateStarted(unsigned device, unsigned block, unsigned instance, unsigned source);
    virtual void deallocateDone(unsigned device, unsigned block, unsigned instance, unsigned source);
    virtual void deallocateFailed(unsigned code, const CMostPayload &data, unsigned device, unsigned block, unsigned instance, unsigned source);
    virtual void deallocateTimeout(unsigned device, unsigned block, unsigned instance, unsigned source);
    virtual void sourceConnectStarted(unsigned device, unsigned block, unsigned instance, unsigned source, const CMostPayload &channels);
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void sourceDisconnectStarted(unsigned device, unsigned block, unsigned instance, unsigned source);
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void connectStarted(unsigned device, unsigned block, unsigned instance, unsigned sink, const CMostPayload &channels);
    virtual void connectDone(unsigned device, unsigned block, unsigned instance, unsigned sink);
    virtual void connectFailed(unsigned code, const CMostPayload &data, unsigned device, unsigned block, unsigned instance, unsigned sink);
    virtual void connectTimeout(unsigned device, unsigned block, unsigned instance, unsigned sink);
    virtual void disconnectStarted(unsigned device, unsigned block, unsigned instance, unsigned sink);
    virtual void disconnectDone(unsigned device, unsigned block, unsigned instance, unsigned sink);
    virtual void disconnectFailed(unsigned code, const CMostPayload &data, unsigned device, unsigned block, unsigned instance, unsigned sink);
    virtual void disconnectTimeout(unsigned device, unsigned block, unsigned instance, unsigned sink);
};

class CLogDevStateClient {
public:
    virtual void ready(unsigned address);
    virtual void disconnected(unsigned address);
};

class CLogDevStateClients {
public:
    CLogDevStateClients();
    ~CLogDevStateClients();
    int count() const { return m_count; }
    CLogDevStateClient *&at(int index) __asm__("FUN_0805f3e4");

private:
    int m_count;
    int m_4[3];
};

class CSinkConnectClient : public CLogDevStateClient {
public:
    virtual void connectResult(int address, int sink, int success);
    virtual void disconnectResult(int address, int sink, int success);
};

class CSourceAllocateClient : public CLogDevStateClient {
public:
    virtual void v2();
    virtual void allocateResult(int address, int net, int instance, unsigned char source, const CChannelList &channels, unsigned char delay, int success);
    virtual void v4();
    virtual void deallocateResult(int address, int net, int instance, unsigned char source, int success);
};

class CLogDevDataMap {
public:
    CLogDevDataMap();
    ~CLogDevDataMap();
    int find(const unsigned char &key) const __asm__("FUN_0874bde8");
    struct CEntry {
        unsigned char m_key;
        unsigned char *m_data;
    };
    CEntry &at(int index) __asm__("FUN_0874bc4c");

private:
    int m_0[7];
};

struct CSinkConnection {
    CSinkConnection();
    ~CSinkConnection();

    unsigned char m_delay;
    CMostPayload m_channels;
};

class CConnectMethod : public CLogDevMethod {
public:
    int setSink(unsigned sink) __asm__("FUN_0903bcfc");
    int setDelay(unsigned delay) __asm__("FUN_0903bd54");
    int setChannels(const CMostPayload &channels) __asm__("FUN_0903bdac");
    int send() __asm__("FUN_0903f6e0");

    char m_432[92];
    CByteAttribute m_524;
};

class CDisconnectMethod : public CLogDevMethod {
public:
    int setSink(unsigned sink) __asm__("FUN_0903be04");
    int send() __asm__("FUN_0903f99c");

    CByteAttribute m_432;
};

class CGGenLogDevCtrl;

CLogDevAddress *findLogDev(int address, CGGenLogDevCtrl *ctrl, int flags) __asm__("FUN_0903cf30");
CConnectMethod *connectMethod(CLogDevAddress *device) __asm__("FUN_09040ed8");
CDisconnectMethod *disconnectMethod(CLogDevAddress *device) __asm__("FUN_09040eec");

class CLogDevEventClient {
public:
    CLogDevEventClient();
    virtual ~CLogDevEventClient();

private:
    int m_4[3];
};

class CLogDevEventHandler {
public:
    CLogDevEventHandler();
    virtual void onEvent();
};

class CGGenLogDevCtrl : public CLogDevEventClient, public CLogDevEventHandler {
public:
    CGGenLogDevCtrl(int address, CLogDevDiagnostics *diagnostics);
    virtual ~CGGenLogDevCtrl();
    virtual void v2();
    virtual void v3();
    virtual int isInternal();
    virtual unsigned short device();
    virtual int maxRetries(const unsigned char &code, const CMostPayload &data);
    virtual void v7();
    virtual void processDisconnected() __asm__("FUN_0903d434");
    virtual int connectErrorRetries(const unsigned char &code, const CMostPayload &data);
    virtual int disconnectErrorRetries(const unsigned char &code, const CMostPayload &data);
    virtual int connectTimeoutRetries();
    virtual int disconnectTimeoutRetries();

    int connect(CSinkConnectClient *client, int sink, int delay, const char *channels, int count) __asm__("FUN_0903c150");
    int disconnect(CSinkConnectClient *client, int sink) __asm__("FUN_0903c26c");
    void raiseReady() __asm__("FUN_0903d000");
    unsigned quantity(unsigned char source) __asm__("FUN_0903d29c");

protected:
    CGGenLogDevCtrl *self() __asm__("FUN_0903bea8");
    int raiseConnect(CSinkConnectClient *client, int sink, int delay, const CMostPayload &channels) __asm__("FUN_0903bf4c");
    int raiseDisconnect(CSinkConnectClient *client, int sink) __asm__("FUN_0903c070");
    void processConnectResult(const CLogDevEvent &event) __asm__("FUN_0903c3d4");
    void processDisconnectResult(const CLogDevEvent &event) __asm__("FUN_0903c4e0");
    void processConnectTimeout() __asm__("FUN_0903c620");
    void processDisconnectTimeout() __asm__("FUN_0903c720");
    void processConnectError(const CLogDevEvent &event) __asm__("FUN_0903c810");
    void processDisconnectError(const CLogDevEvent &event) __asm__("FUN_0903c9a0");
    void processConnected() __asm__("FUN_0903c2f4");
    void processEvent(const CLogDevEvent &event) __asm__("FUN_0903cb24");
    int deallocateNetType(int net) __asm__("FUN_0903ce38");
    int allocateNetType(int net) __asm__("FUN_0903ceb4");
    void clearData() __asm__("FUN_0903d3c4");

    int m_state;
    int m_pending;
    unsigned short m_address;
    CLogDevAddress *m_device;
    CLogDevDiagnostics *m_diagnostics;
    int m_retries;
    CLogDevDataMap m_44;
    CLogDevDataMap m_72;
    unsigned char m_source;
    unsigned char m_instance;
    unsigned char m_net;
    CSourceAllocateClient *m_client;
    int m_connectPending;
    unsigned char m_sink;
    CSinkConnectClient *m_connectClient;
    CSinkConnection m_connection;
    CConnectMethod *m_connect;
    CDisconnectMethod *m_disconnect;
    CLogDevStateClients m_clients;
};

#endif
