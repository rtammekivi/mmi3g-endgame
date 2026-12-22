#ifndef CNAVDEVICESOURCESINKCTRL_H
#define CNAVDEVICESOURCESINKCTRL_H

#pragma interface

#include "CNavDeviceCtrl.h"

class CSyncSource {
public:
    CSyncSource();
    CSyncSource(const CHBString &name, int kind, const CHBString &sink, int channel, unsigned char active, unsigned char locked);
    ~CSyncSource();
    CSyncSource &operator=(const CSyncSource &other) __asm__("FUN_081c4388");
    const CHBString &name() const { return m_name; }

private:
    CHBString m_name;
    unsigned char m_kind;
    CHBString m_sink;
    int m_channel;
    unsigned char m_active;
    unsigned char m_locked;
};

class CSyncSourceMap {
public:
    CSyncSourceMap();
    CSyncSourceMap(const CSyncSourceMap &other);
    ~CSyncSourceMap();
    int insert(const unsigned char &id, const CSyncSource &source) __asm__("FUN_081c4668");
    const CSyncSource &valueAt(int index) const __asm__("FUN_081c8e74");
    const unsigned char &keyAt(int index) const __asm__("FUN_081c42ec");
    int size() const { return m_count; }

private:
    int m_count;
    int m_4[10];
};

class CNavSyncSourceMap : public CSyncSourceMap {
public:
    CNavSyncSourceMap(const CHBString &name, unsigned char id, int kind);
    ~CNavSyncSourceMap();
};

class CSyncFblock;

class CSyncFblockFactory {
public:
    CSyncFblockFactory();
    virtual ~CSyncFblockFactory();
    virtual CSyncFblock *createFblock(int id, CMostEventClient *client) const;
};

class CSyncDeviceConfig : public CSyncFblockFactory {
public:
    CSyncDeviceConfig(int id, const char *proxy, int flags, const CSyncSourceMap &sources);
    virtual ~CSyncDeviceConfig();
    int id() const __asm__("FUN_081cbcb4");
    const char *proxy() const __asm__("FUN_081cbca4");
    CSyncSourceMap sources() const __asm__("FUN_081cbcc8");

private:
    unsigned char m_id;
    const char *m_proxy;
    unsigned char m_flags;
    CSyncSourceMap m_sources;
};

class CNavSyncDeviceConfig : public CSyncDeviceConfig {
public:
    CNavSyncDeviceConfig(int id, const char *proxy, int flags, const CSyncSourceMap &sources);
    virtual ~CNavSyncDeviceConfig();
    virtual CSyncFblock *createFblock(int id, CMostEventClient *client) const;
};

class CSyncProperty {
public:
    void registerClient(CMostEventClient *client) __asm__("FUN_08099e90");
};

class CSyncFblock {
public:
    void registerClient(CMostEventClient *client) __asm__("FUN_0808eec8");
    CSyncProperty &property(int offset) { return *(CSyncProperty *)(m_0 + offset); }

private:
    char m_0[4];
};

class CSyncDeviceClient : public CMostEventClient {
public:
    CSyncDeviceClient(int id, const CSyncDeviceConfig &config, int listen);
    virtual ~CSyncDeviceClient();

private:
    const CSyncDeviceConfig *m_config;
    CSyncFblock *m_fblock;
};

class CSyncServiceClient {
public:
    CSyncServiceClient();
    virtual ~CSyncServiceClient();

private:
    int m_4[2];
};

class CSyncServiceListener {
public:
    virtual ~CSyncServiceListener();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();

private:
    int m_4[3];
};

class CSyncService : public CSyncServiceListener, public CSyncServiceClient {
public:
    CSyncService(const char *name);
    virtual ~CSyncService();
    void subscribe(int event, int mode) __asm__("FUN_08de6d8c");
};

class CSyncServiceProxy;

CSyncServiceProxy *findSyncServiceProxy(const char *name) __asm__("FUN_08de7b48");

class CSyncRequests {
public:
    CSyncRequests();
    ~CSyncRequests();

private:
    int m_0[5];
};

class CSyncConnections {
public:
    CSyncConnections();
    ~CSyncConnections();

private:
    int m_0[12];
};

class CSyncPriorityList {
public:
    CSyncPriorityList();
    ~CSyncPriorityList();
    void append(const int &value) __asm__("FUN_08116270");

private:
    int m_0[4];
};

class CSyncPriorities {
public:
    CSyncPriorities();
    ~CSyncPriorities();
    void append(const CSyncPriorityList &list) __asm__("FUN_081ca26c");
    CSyncPriorityList &at(int index) __asm__("FUN_081c8da4");

private:
    int m_0[7];
};

class CSyncPriorityMap {
public:
    CSyncPriorityMap();
    ~CSyncPriorityMap();
    int insert(const unsigned char &id, const CSyncPriorities &priorities) __asm__("FUN_081cb270");
    CSyncPriorities &valueAt(int index) __asm__("FUN_081c8f10");

private:
    int m_0[13];
};

class CSyncDevice : public CSyncDeviceClient, public CSyncService {
public:
    CSyncDevice(const CSyncDeviceConfig &config);
    virtual ~CSyncDevice();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();

private:
    CSyncServiceProxy *m_proxy;
    int m_state;
    CSyncRequests m_requests;
    CSyncSourceMap m_sources;
    CSyncConnections m_connections;
    CSyncPriorityMap m_priorities;
};

class CNavPowerProperty : public CNavFblockProperty {
public:
    int setVolume(int volume) __asm__("FUN_08df6b2c");
    int setMute(int mute) __asm__("FUN_08df6b84");
};

class CNavDeviceSourceSinkCtrl : public CHBObject,
                                 public CMostNotificationClient,
                                 public CMostEventClient {
public:
    CNavDeviceSourceSinkCtrl(int instance);
    virtual ~CNavDeviceSourceSinkCtrl();
    virtual void processEvent(const CMostEvent &event);

private:
    const char *sourceName() __asm__("FUN_081c3ca0");
    void activate() __asm__("FUN_081c3d88");
    void deactivate() __asm__("FUN_081c3df4");
    void startSourceActivity(int sender) __asm__("FUN_081c3e20");
    void onStartResult(const CMostEvent &event) __asm__("FUN_081c3eac");

    CNavSyncSourceMap m_sources;
    CNavSyncDeviceConfig m_config;
    CSyncDevice m_device;
    CSyncDevice *m_activeDevice;
    int m_state;
    CNavigationMostFblock *m_fblock;
};

#endif
