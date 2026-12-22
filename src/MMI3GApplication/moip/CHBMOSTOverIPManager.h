#ifndef CHBMOSTOVERIPMANAGER_H
#define CHBMOSTOVERIPMANAGER_H

#pragma interface

#include "CHBString.h"
#include "CHBTrace.h"

typedef __SIZE_TYPE__ size_t;
void *operator new(size_t size) throw();
void operator delete(void *object);

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int currentProcess() __asm__("FUN_08083014");

class CHBLogger {
public:
    CHBLogger(const CHBString &name, int console);
    ~CHBLogger();
    void info(int level, const char *fmt, ...) __asm__("FUN_08df1e54");
    void warning(int level, const char *fmt, ...) __asm__("FUN_08df1d08");
    void error(int level, const char *fmt, ...) __asm__("FUN_08df1bbc");

private:
    int m_0;
    char m_console;
    int m_8;
};

class CHBVersion {
public:
    CHBVersion(unsigned short major, unsigned short minor);
    ~CHBVersion();
    int isCompatible(const CHBVersion &other) const __asm__("FUN_0807a182");
    unsigned short major() const { return m_major; }
    unsigned short minor() const { return m_minor; }

private:
    unsigned short m_major;
    unsigned short m_minor;
    int m_4;
};

class CHBMutex {
public:
    void lock() __asm__("FUN_0806b8b0");
    void unlock() __asm__("FUN_0806b908");
};

class CMoipOutputStream {
public:
    CMoipOutputStream &operator<<(const unsigned char &value) __asm__("FUN_0805e97e");
    CMoipOutputStream &operator<<(const unsigned short &value) __asm__("FUN_0805e9ba");

private:
    int m_0;
};

class CMoipInputStream {
private:
    int m_0;
};

class CMoipPayload : public CMoipInputStream, public CMoipOutputStream {
public:
    CMoipPayload();
    CMoipPayload(const CMoipPayload &payload);
    ~CMoipPayload();
    CMoipPayload &operator=(const CMoipPayload &payload) __asm__("FUN_0807d6b4");
    int size() const { return m_size; }

private:
    int m_8[2];
    int m_size;
    int m_20;
};

inline void setByte(unsigned char &field, int value)
{
    field = value;
}

class CMoipMessage {
public:
    CMoipMessage();
    CMoipMessage(const CMoipMessage &message);
    ~CMoipMessage();
    CMoipMessage &operator=(const CMoipMessage &message) __asm__("FUN_0808cde8");
    CMoipPayload *payload() { return &m_payload; }

    unsigned char m_sourceHigh;
    unsigned char m_sourceLow;
    unsigned char m_fblock;
    unsigned char m_instance;
    unsigned char m_functionHigh;
    unsigned char m_functionLow;
    unsigned char m_opType;
    unsigned char m_lengthHigh;
    unsigned char m_lengthLow;
    CMoipPayload m_payload;
    int m_36[2];
};

struct CMoipResource {
    int m_request;
    unsigned char m_fblock;
    unsigned char m_instance;
    int m_8;
};

struct CMoipResourceEvent {
    CMoipResource m_resource;
    CMoipMessage m_message;
};

class CMostAddress {
public:
    CMostAddress(int process, unsigned short key, int options, int valid);
    ~CMostAddress();

    unsigned short m_tid;
    unsigned short m_key;
    unsigned short m_deviceId;
    unsigned short m_6;
    int m_8;
};

class CMostAddressList {
public:
    CMostAddressList(int capacity);
    ~CMostAddressList();
    CMostAddress &at(int i) __asm__("FUN_08085cd4");
    const CMostAddress &at(int i) const __asm__("FUN_08085cd4");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[7];
};

class CMostAddressSet {
public:
    CMostAddressSet();
    ~CMostAddressSet();
    int insert(const CMostAddress &address) __asm__("FUN_080648f0");
    CMostAddress &at(int i) __asm__("FUN_08085cd4");
    void clear() __asm__("FUN_0808690c");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[7];
};

struct CMostLogDevice {
    unsigned short m_tid;
    unsigned short m_key;
};

class CMostLogDeviceList {
public:
    CMostLogDevice &at(int i) __asm__("FUN_08183fc4");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[7];
};

class CMoipTransport;
class CMoipServer;

class CMoipProxyDevice {
public:
    CMoipProxyDevice(unsigned char fblock, unsigned char instance, void *client, void *bus);
    void addClient(void *client) __asm__("FUN_0808fb60");
    void removeClient(void *client) __asm__("FUN_0808fecc");
    void setTransport(CMoipTransport *transport) __asm__("FUN_08df2fa0");
    int processMessage(const CMoipMessage &message) __asm__("FUN_08df321c");
    unsigned char fblock() const { return m_fblock; }
    unsigned char instance() const { return m_instance; }
    unsigned short key() const { return m_fblock << 8 | m_instance; }

private:
    int m_0;
    unsigned char m_fblock;
    unsigned char m_instance;
    char m_6[206];
};

class CMoipProxyLogDevice {
public:
    void removeClient(void *client) __asm__("FUN_08c6f068");
    void setTransport(CMoipTransport *transport) __asm__("FUN_08df2d54");
    int processMessage(const CMoipMessage &message) __asm__("FUN_08df2d68");
    unsigned char fblock() const { return m_fblock; }
    unsigned char instance() const { return m_instance; }
    unsigned short tid() const { return m_tid; }
    unsigned short key() const { return m_fblock << 8 | m_instance; }

private:
    int m_0;
    unsigned char m_fblock;
    unsigned short m_tid;
    char m_8[56];
    unsigned char m_instance;
};

struct CMoipProxyDeviceEntry {
    unsigned short m_key;
    CMoipProxyDevice *m_device;
};

class CMoipProxyDeviceMap {
public:
    CMoipProxyDeviceMap(int capacity);
    ~CMoipProxyDeviceMap();
    CMoipProxyDeviceEntry &at(int i) __asm__("FUN_08183a88");
    int insert(const unsigned short &key, CMoipProxyDevice *const &device) __asm__("FUN_08185ee4");
    int remove(const unsigned short &key) __asm__("FUN_08185b30");
    void clear() __asm__("FUN_081862c8");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[6];
};

struct CMoipProxyLogDeviceEntry {
    unsigned short m_key;
    CMoipProxyLogDevice *m_device;
};

class CMoipProxyLogDeviceMap {
public:
    CMoipProxyLogDeviceMap(int capacity);
    ~CMoipProxyLogDeviceMap();
    CMoipProxyLogDeviceEntry &at(int i) __asm__("FUN_08183b88");
    int insert(const unsigned short &key, CMoipProxyLogDevice *const &device) __asm__("FUN_081858ec");
    int remove(const unsigned short &key) __asm__("FUN_081855fc");
    void clear() __asm__("FUN_08186454");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[6];
};

enum EMoipResource { MOIP_ALLOCATE = 1, MOIP_DEALLOCATE = 4, MOIP_ALLOCATE_REQUEST = 5 };

struct CMoipResourceRequest {
    CMoipResourceRequest(const CMoipResourceRequest &request);
    CMoipResourceRequest &operator=(const CMoipResourceRequest &request) __asm__("FUN_08183c60");

    int m_type;
    CMoipResourceEvent m_event;
    CMoipPayload m_data;
};

class CMoipResourceQueue {
public:
    CMoipResourceQueue(int capacity);
    ~CMoipResourceQueue();
    CMoipResourceRequest &at(int i) __asm__("FUN_08183294");
    void add(const CMoipResourceRequest &request) __asm__("FUN_08184f58");
    void remove(int i, int count) __asm__("FUN_08183ca8");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[2];
    char m_12[84];
};

class CMostSubSystem {
public:
    static CMostSubSystem *find(const char *name) __asm__("FUN_08de7b48");
    void release() __asm__("FUN_08de7bbc");
    int connect(void *client, const CHBString &source, const CMoipPayload &sink, const CMoipPayload &data) __asm__("FUN_08de7cac");
    int disconnect(void *client, const CHBString &source) __asm__("FUN_08de7d2c");

    char m_0[152];
    int m_status;
    CMoipPayload m_channels;
};

class CMostServiceBroker {
public:
    static CMostServiceBroker *find(const char *name) __asm__("FUN_08089fc0");
    void release() __asm__("FUN_0808a034");
    void registerDevices(const CMostAddressSet &devices, int notify) __asm__("FUN_0808a17c");
    void unregisterDevices(const CMostAddressSet &devices, int notify) __asm__("FUN_0808a128");
    int requestLogDevices(void *client) __asm__("FUN_0808a1d0");
    void setNotification(unsigned id, void *client) __asm__("FUN_0808a094");
    void removeNotification(unsigned id, void *client) __asm__("FUN_0808a0a8");
    const CMostAddressList &newDevices() const { return m_newDevices; }
    const CMostAddressList &invalidDevices() const { return m_invalidDevices; }
    int newDeviceCount() const { return m_newDevices.count(); }
    int invalidDeviceCount() const { return m_invalidDevices.count(); }

    char m_0[332];
    CMostAddressList m_localDevices;
    CMostAddressList m_devices;
    CMostLogDeviceList m_logDevices;
    char m_1ac[36];
    int m_devicesState;
    int m_logDevicesState;
    char m_1d8[16];
    CMostAddressList m_newDevices;
    CMostAddressList m_invalidDevices;
};

struct CMoipEvent {
    int m_0[5];
    int m_type;
};

enum EMoipEvent { MOIP_EVENT_DEVICE = 1, MOIP_EVENT_MESSAGE, MOIP_EVENT_CONNECTION, MOIP_EVENT_4, MOIP_EVENT_ROUTING, MOIP_EVENT_VERSION, MOIP_EVENT_STATE };

struct CMoipVersionEvent : public CMoipEvent {
    unsigned short m_major;
    unsigned short m_minor;
};

struct CMoipStateEvent : public CMoipEvent {
    int m_state;
    int m_parameter;
};

enum EMoipDevice { MOIP_LOG_DEVICE = 2, MOIP_DEVICE = 5 };
enum EMoipRegistration { MOIP_ADDED = 0, MOIP_REMOVED = 1, MOIP_COMPLETE = 9 };

struct CMoipDeviceEvent : public CMoipEvent {
    int m_registration;
    int m_kind;
    unsigned char m_fblock;
    unsigned char m_instance;
};

struct CMoipConnectionEvent : public CMoipEvent {
    int m_state;
};

struct CMoipMessageEvent : public CMoipEvent {
    int m_18[3];
    CMoipMessage m_message;
};

struct CMoipRoutingEvent : public CMoipEvent {
    int m_request;
    unsigned char m_fblock;
};

struct CMostStateEvent {
    int m_0[5];
    int m_type;
    unsigned short m_device;
};

enum { SUBSYSTEM_RESPONSE = 0x200, SUBSYSTEM_ERROR = 0x201 };

struct CMostBrokerEvent {
    int m_0[6];
    int m_type;
    unsigned m_id;

    bool isResponse() const { return m_type == SUBSYSTEM_RESPONSE; }
    bool hasId(const unsigned &id) const { return m_id == id; }
    bool isError() const { return m_type == SUBSYSTEM_ERROR; }
};

class CMoipServer {
public:
    CMoipServer(unsigned short port);
    ~CMoipServer();
    unsigned short port() const __asm__("FUN_08df5e98");

private:
    int m_0[19];
};

class CMoipTransport {
public:
    CMoipTransport(CMoipServer &server, int options);
    ~CMoipTransport();
    void setActive(int active) __asm__("FUN_08df3520");
    void setVersion(int version) __asm__("FUN_08df38a0");
    void send(const CMoipMessage &message) __asm__("FUN_08df3630");
    void sendState(int state) __asm__("FUN_08df3964");
    void sendAllocated(unsigned char fblock, unsigned char instance, const CMoipPayload &channels) __asm__("FUN_08df3a18");
    void sendAllocateFailed(unsigned char fblock, unsigned char instance, int reason) __asm__("FUN_08df3b20");
    void sendDeallocated(unsigned char fblock, unsigned char instance, const CMoipPayload &channels) __asm__("FUN_08df3bf4");
    void sendDeallocateFailed(unsigned char fblock, unsigned char instance, int reason) __asm__("FUN_08df3cf8");

private:
    int m_0[18];
};

class IMoipConfiguration;

class CMoipShutdownClient {
public:
    CMoipShutdownClient();
    virtual ~CMoipShutdownClient();
    virtual void s2();
    virtual void s3();
    virtual void requestShutdownQueryRequest();
    virtual void requestShutdownExecuteRequest();
    virtual void requestShutdownCancelRequest();
    virtual void queryShutdown(const int &reason);
    virtual void executeShutdown(const int &reason);
    virtual void cancelShutdown(const int &reason);

private:
    int m_4[26];
};

class CMoipObject {
public:
    CMoipObject();
    virtual ~CMoipObject();

private:
    int m_4[4];
};

class CMoipEventListener {
public:
    CMoipEventListener();
    virtual ~CMoipEventListener();
    virtual void onEvent(const CMoipEvent &event) = 0;
    void listen() __asm__("FUN_08182b48");
    void ignore() __asm__("FUN_08182ae0");

private:
    int m_4[3];
};

class CMoipLogDeviceListener {
public:
    CMoipLogDeviceListener();
    virtual ~CMoipLogDeviceListener();
    virtual void onLogDeviceEvent(const CMostStateEvent &event) = 0;
    void listen() __asm__("FUN_08182b64");
    void ignore() __asm__("FUN_08182afc");

private:
    int m_4[3];
};

class CMoipDeviceListener {
public:
    CMoipDeviceListener();
    virtual ~CMoipDeviceListener();
    virtual void onDeviceEvent(const CMostStateEvent &event) = 0;
    void listen() __asm__("FUN_08182b80");
    void ignore() __asm__("FUN_08182b18");

private:
    int m_4[3];
};

class CMoipBrokerListener {
public:
    CMoipBrokerListener();
    virtual ~CMoipBrokerListener();
    virtual void onBrokerEvent(const CMostBrokerEvent &event) = 0;

private:
    int m_4[3];
};

class CMoipSubSystemListener {
public:
    CMoipSubSystemListener();
    virtual ~CMoipSubSystemListener();
    virtual void onSubSystemEvent(const CMostBrokerEvent &event) = 0;

private:
    int m_4[3];
};

class IMoipPort {
public:
    virtual unsigned short number() = 0;
};

class IMoipConfiguration {
public:
    virtual int options() = 0;
    virtual IMoipPort *port() = 0;
};

class CHBMOSTOverIPManager : public CMoipShutdownClient,
                             public CMoipObject,
                             public CMoipEventListener,
                             public CMoipLogDeviceListener,
                             public CMoipDeviceListener,
                             public CMoipBrokerListener,
                             public CMoipSubSystemListener {
public:
    CHBMOSTOverIPManager(IMoipConfiguration &configuration);
    virtual ~CHBMOSTOverIPManager();
    virtual void v10();
    virtual void v11();
    virtual void onEvent(const CMoipEvent &event) __asm__("FUN_08186694");
    virtual void onLogDeviceEvent(const CMostStateEvent &event) __asm__("FUN_08182cdc");
    virtual void onDeviceEvent(const CMostStateEvent &event) __asm__("FUN_08182da4");
    virtual void onBrokerEvent(const CMostBrokerEvent &event) __asm__("FUN_081838ec");
    virtual void onSubSystemEvent(const CMostBrokerEvent &event) __asm__("FUN_08183d30");

    static CHBMOSTOverIPManager *find(unsigned short port) __asm__("FUN_0818323c");
    static int dumpDevices(int port) __asm__("FUN_081835b4");
    static int dumpLogDevices(int port) __asm__("FUN_08183fd8");
    static int dumpProxyDevices(int port) __asm__("FUN_08183a9c");
    static int dumpProxyLogDevices(int port) __asm__("FUN_08183b9c");
    static int dumpAll() __asm__("FUN_08184094");

private:
    void initialize() __asm__("FUN_08184930");
    void onVersion(const CMoipVersionEvent &event) __asm__("FUN_08182b9c");
    void onState(const CMoipStateEvent &event) __asm__("FUN_08182c4c");
    void onMessage(const CMoipMessageEvent &event) __asm__("FUN_081853fc");
    void onDevice(const CMoipDeviceEvent &event) __asm__("FUN_08186124");
    void onConnection(const CMoipConnectionEvent &event) __asm__("FUN_08186660");
    void onRouting(const CMoipRoutingEvent &event) __asm__("FUN_081850d8");
    void disconnect() __asm__("FUN_08186490");
    void allocate(const CMoipRoutingEvent &event) __asm__("FUN_0818500c");
    void deallocate(const CMoipRoutingEvent &event) __asm__("FUN_08184f74");
    void addDevice(const CMoipDeviceEvent &event) __asm__("FUN_08185a54");
    void removeDevice(const CMoipDeviceEvent &event) __asm__("FUN_08185c44");
    void addProxyDevice(const CMoipDeviceEvent &event) __asm__("FUN_08184bdc");
    void addProxyLogDevice(const CMoipDeviceEvent &event) __asm__("FUN_08185928");
    void removeProxyDevice(const CMoipDeviceEvent &event) __asm__("FUN_08185b6c");
    void removeProxyLogDevice(const CMoipDeviceEvent &event) __asm__("FUN_08185638");
    void registrationComplete() __asm__("FUN_08185f20");
    CMoipMessage createRegistry(unsigned char kind, const CMostAddressList &devices) __asm__("FUN_08183670");
    CMoipMessage createRegistry(const CMostAddressList &devices) __asm__("FUN_0818379c");
    CMoipProxyDevice *findProxyDevice(unsigned char fblock, unsigned char instance) __asm__("FUN_081853b8");
    CMoipProxyLogDevice *findProxyLogDevice(unsigned char fblock, unsigned char instance) __asm__("FUN_08185274");
    static CMoipProxyDevice *createProxyDevice(unsigned char fblock, unsigned char instance, void *client, int options) __asm__("FUN_08183100");
    static CMoipProxyLogDevice *createProxyLogDevice(unsigned char fblock, unsigned char instance, void *client, int options) __asm__("FUN_08183498");

    CHBLogger m_log;
    unsigned short m_id;
    CHBString m_name;
    unsigned short m_port;
    CMoipServer m_server;
    CMoipTransport m_transport;
    CMostAddressSet m_pendingDevices;
    CMoipResourceQueue m_pendingRequests;
    CMostSubSystem *m_subSystem;
    CMoipProxyDeviceMap m_proxyDevices;
    CMoipProxyLogDeviceMap m_proxyLogDevices;
    CMostServiceBroker *m_broker;
    int m_options;
};

struct CMoipManagerEntry {
    CHBMOSTOverIPManager *m_manager;
    unsigned short m_port;
};

class CMoipManagerList {
public:
    CMoipManagerList();
    CMoipManagerEntry &at(int i) __asm__("FUN_08183204");
    void add(const CMoipManagerEntry &entry) __asm__("FUN_08184914");
    int count() const { return m_count; }

private:
    int m_count;
    int m_capacity;
    CMoipManagerEntry *m_entries;
    long long m_c;
};

CMoipManagerList *moipManagers() __asm__("FUN_08182b34");
extern CMoipManagerList moipManagerList __asm__("d_09a7597c");
extern const CHBTraceInfo moipTrace __asm__("d_09a75a3c");
extern const char moipManagerFile[] __asm__("s_09402cf4");

#endif
