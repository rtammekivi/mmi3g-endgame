#ifndef CHBLOGDEVADMIN_H
#define CHBLOGDEVADMIN_H

#include "CHBList.h"
#include "CHBLogFuncBase.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbAssertFailed(int line, const char *file, const char *text) __asm__("FUN_0807eea8");
int hbThreadId() __asm__("FUN_08083014");

extern const char logDevAdminFile[] __asm__("s_093d39a4");

enum { MOST_QUEUE_NONE = 0x7fff };

struct CHBMOSTDevice {
    CHBMOSTDevice(unsigned short queueId, unsigned short address, unsigned short nodeId, int valid);
    ~CHBMOSTDevice();

    unsigned short queueId() const { return m_queueId; }
    unsigned short address() const { return m_address; }
    unsigned short nodeId() const { return m_nodeId; }

    unsigned short m_queueId;
    unsigned short m_address;
    unsigned short m_nodeId;
    int m_valid;
};

struct CHBMOSTDeviceOrder {
    int compare(const CHBMOSTDevice &a, const CHBMOSTDevice &b) const __asm__("FUN_0806435c");
};

class CHBMOSTDevices {
public:
    int count() const { return m_count; }
    const CHBMOSTDevice &at(int index) const __asm__("FUN_08063eb0");
    int indexOf(const CHBMOSTDevice &device) const __asm__("FUN_08066430");
    int lowerBound(const CHBMOSTDevice &key) const { return find(key, *this); }

    int m_count;
    int m_capacity;
    CHBMOSTDevice *m_data;
    CHBMOSTDevice m_default;
    int m_allowDuplicates;
    CHBMOSTDeviceOrder m_order;

private:
    static int find(const CHBMOSTDevice &key, const CHBMOSTDevices &devices) __asm__("FUN_08065b9c");
};

struct CHBLogDevKey {
    CHBLogDevKey(const unsigned short &address, CHBLogDevBase *const &device);
    ~CHBLogDevKey();

    unsigned short address() const { return m_address; }

    unsigned short m_address;
    CHBLogDevBase *m_device;
};

struct CHBLogDevOrder {
    int compare(const CHBLogDevKey &a, const CHBLogDevKey &b) const __asm__("FUN_08066058");
};

class CHBLogDevs {
public:
    int count() const { return m_count; }
    const CHBLogDevKey &at(int index) const __asm__("FUN_08065c08");
    const CHBLogDevKey &constAt(int index) const __asm__("FUN_08065e0c");
    const CHBLogDevKey &addressAt(int index) const __asm__("FUN_0808db44");
    int lowerBound(const CHBLogDevKey &key) const { return find(key, *this); }
    void clear() __asm__("FUN_0808e420");
    int insert(const CHBLogDevKey &key) __asm__("FUN_08066da8");

    int m_count;
    int m_capacity;
    CHBLogDevKey *m_data;
    CHBLogDevKey m_default;
    int m_allowDuplicates;
    CHBLogDevOrder m_order;

private:
    static int find(const CHBLogDevKey &key, const CHBLogDevs &devices) __asm__("FUN_080660f4");
};

typedef int (*CHBInstanceSelector)(unsigned char fblockId, const CHBMOSTDevices &devices);

struct CHBPendingLogDev {
    unsigned char m_fblockId;
    CHBLogDevBase *m_device;
};

class CHBPendingLogDevs {
public:
    int count() const { return m_count; }
    const CHBPendingLogDev &at(int index) const __asm__("FUN_08065fe8");

    int m_count;
    int m_capacity;
    CHBPendingLogDev *m_data;
    CHBPendingLogDev m_default;
    int m_allowDuplicates;
    int m_order;
};

class CHBLogDevRegistry {
public:
    void add(unsigned short address, CHBLogDevBase *device) __asm__("FUN_08067800");
    void addLocal(unsigned short address, CHBLogDevBase *device) __asm__("FUN_08066e1c");
    void addPending(unsigned char fblockId, CHBLogDevBase *device, CHBInstanceSelector selector) __asm__("FUN_0808e264");
    void update() __asm__("FUN_0808e45c");

    CHBLogDevs m_logDevs;
    CHBLogDevs m_localDevs;
    CHBPendingLogDevs m_pendingDevs;
    CHBLogDevs m_receivers;
};

struct CHBInstChangesEntry {
    CHBInstChangesEntry(const unsigned char &fblockId, CHBEventHandler *const &listener);
    ~CHBInstChangesEntry();

    unsigned char m_fblockId;
    CHBEventHandler *m_listener;
};

struct CHBInstChangesOrder {
    int compare(const CHBInstChangesEntry &a, const CHBInstChangesEntry &b) const __asm__("FUN_0806741c");
};

class CHBInstChangesListeners {
public:
    int count() const { return m_count; }
    const CHBInstChangesEntry &at(int index) const __asm__("FUN_08066914");
    int lowerBound(const unsigned char &fblockId) const __asm__("FUN_08067588");
    int upperBound(const unsigned char &fblockId) const __asm__("FUN_08067620");
    void add(const unsigned char &fblockId, CHBEventHandler *listener) { insert(fblockId, listener); }
    void insert(const unsigned char &fblockId, CHBEventHandler *const &listener) __asm__("FUN_080680fc");

    int m_count;
    int m_capacity;
    CHBInstChangesEntry *m_data;
    CHBInstChangesEntry m_default;
    int m_allowDuplicates;
    CHBInstChangesOrder m_order;
};

class CHBMOSTServiceBrokerProxy {
public:
    void registerDevice(const unsigned short &address, const unsigned short &threadId) __asm__("FUN_0808a37c");
    void unregisterDevice(const unsigned short &address, const unsigned short &threadId) __asm__("FUN_0808a3c0");
};

struct CHBMOSTNodeEntry {
    CHBMOSTNodeEntry(const CHBMOSTNodeEntry &other);
    CHBMOSTNodeEntry &operator=(const CHBMOSTNodeEntry &other) __asm__("FUN_08067944");

    unsigned char m_instanceId;
    unsigned short m_nodeId;
};

class CHBMOSTNodeMap {
public:
    void clear() __asm__("FUN_08067ba8");
    int insert(const unsigned char &instanceId, const unsigned short &nodeId) __asm__("FUN_08067db4");
};

class CHBLogDevAdmin {
public:
    void processMessage(CHBLogDevMessage *message) __asm__("FUN_08066110");
    void registerDevice(unsigned char fblockId, CHBLogDevBase *device, CHBInstanceSelector selector) __asm__("FUN_08066678");
    void registerDevice(const unsigned short address, CHBLogDevBase *device) __asm__("FUN_08067824");
    void registerLocalDevice(const unsigned short address, CHBLogDevBase *device) __asm__("FUN_08066e68");
    void getInstances(unsigned char fblockId, CHBList<unsigned char> &instances) __asm__("FUN_08066afc");
    void getNodes(unsigned char fblockId, CHBMOSTNodeMap &nodes) __asm__("FUN_08067df0");
    void registerListener(unsigned char fblock, CHBEventHandler *listener) __asm__("FUN_08068134");

private:
    void connect(const CHBMOSTDevices &devices) __asm__("FUN_08065ef4");
    void disconnect(const CHBMOSTDevices &devices) __asm__("FUN_08065e20");
    void connectLocal(const CHBMOSTDevices &devices) __asm__("FUN_08065d18");
    void disconnectLocal(const CHBMOSTDevices &devices) __asm__("FUN_08065c40");
    void connectPending() __asm__("FUN_08066488");
    void notifyListeners(const CHBMOSTDevices &added, const CHBMOSTDevices &removed) __asm__("FUN_08067220");
    int findListener(unsigned char fblock, CHBEventHandler *listener) __asm__("FUN_08067664");
    int firstInstance(unsigned char fblockId) __asm__("FUN_08065bb8");

    const CHBMOSTDevices *m_devices;
    CHBLogDevRegistry m_registry;
    CHBInstChangesListeners m_listeners;
    CHBMOSTServiceBrokerProxy *m_broker;
};

#endif
