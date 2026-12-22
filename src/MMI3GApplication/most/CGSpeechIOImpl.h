#ifndef CGSPEECHIOIMPL_H
#define CGSPEECHIOIMPL_H

#pragma interface

#include "CMostProperty.h"
#include "CMostServiceImpl.h"

extern const CHBTraceInfo speechTrace __asm__("d_09d08e28");

class CSpeechSyncProperty : public CMostProperty {
};

class CSpeechConnectSyncProperty : public CSpeechSyncProperty {
public:
    unsigned source() __asm__("FUN_089ef944");
    const char *sink() __asm__("FUN_089ef960");
    int setSource(int source) __asm__("FUN_089ef97c");
};

class CSpeechDisconnectSyncProperty : public CSpeechSyncProperty {
public:
    unsigned source() __asm__("FUN_089efbf4");
    int setSource(int source) __asm__("FUN_089efc10");
};

class CSpeechFblock {
public:
    void registerClient(void *client) __asm__("FUN_0808eec8");
    void unregisterClient(void *client) __asm__("FUN_0808fecc");
    void unregisterNotification(void *client) __asm__("FUN_0808ee78");

    char m_0[5060];
    CSpeechConnectSyncProperty connectSync;
    char m_1418[384];
    CSpeechDisconnectSyncProperty disconnectSync;
};

struct CSpeechSyncEvent {
    char m_0[20];
    CMostMessage m_message;
};

struct CHBSyncEvent {
    char m_0[28];
    unsigned m_type;
};

class CSpeechSource {
public:
    CSpeechSource(const CHBString &name, int kind, const CHBString &sink, int a, int b, int c);
    ~CSpeechSource();

private:
    int m_0[5];
};

class CSpeechSourceMap {
public:
    CSpeechSourceMap();
    CSpeechSourceMap(const CSpeechSourceMap &other);
    ~CSpeechSourceMap();
    int insert(const unsigned char &id, const CSpeechSource &source) __asm__("FUN_081c4668");
    int size() const { return m_count; }

private:
    int m_count;
    int m_4[10];
};

class CMostSubSystemConfig {
public:
    CMostSubSystemConfig(int id, const char *proxy, int flags, const CSpeechSourceMap &sources);
    virtual void c0();

private:
    int m_4[14];
};

class CSpeechSubSystemConfig : public CMostSubSystemConfig {
public:
    CSpeechSubSystemConfig(int id, const char *proxy, int flags, CSpeechSourceMap sources);
    virtual void c0();
};

class CSpeechSubSystemConfigPtr {
public:
    CSpeechSubSystemConfigPtr(int id);
    ~CSpeechSubSystemConfigPtr();
    const CSpeechSubSystemConfig &operator*() const __asm__("FUN_089de488");

private:
    CSpeechSubSystemConfig *m_config;
};

class CSpeechRequest {
public:
    int value() const { return m_value; }

private:
    int m_0;
    int m_value;
};

class CSpeechSyncProxy {
public:
    static CSpeechSyncProxy *find(const char *name) __asm__("FUN_08de7b48");
    int connect(void *client, const CHBString &source, const char *sink, const CMostPayload &payload) __asm__("FUN_08de7cac");
    int disconnect(void *client, const CHBString &source) __asm__("FUN_08de7d2c");
    void release() __asm__("FUN_08de7bbc");
    int request() const { return m_request.value(); }
    int status() const { return m_status; }
    int initialStatus() const { return m_initialStatus; }
    void getStatus(int &status, int &request) const
    {
        status = m_initialStatus;
        request = m_request.value();
        status = m_status;
    }

    char m_0[112];
    int m_status;
    int m_initialStatus;
    char m_78[24];
    CHBString m_source;
    CSpeechRequest m_request;
};

class CSpeechSubSystemMessages {
public:
    virtual ~CSpeechSubSystemMessages();
    virtual void onMessage(const CSpeechSyncEvent &event);
    virtual void processEvent(const CHBSyncEvent &event);
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual void m11();
    virtual void m12();
    virtual void m13();
    virtual void m14();
    virtual void m15();
    virtual void m16();
    virtual void m17();
    virtual void m18();
    virtual void m19();
    virtual void m20();
    virtual void m21();
    virtual void m22();
    virtual void m23();
    virtual void m24();
    virtual void m25();
    virtual void m26();

private:
    int m_4[4];

protected:
    CSpeechFblock *m_messageFblock;
};

class CSpeechSubSystemSync {
public:
    virtual ~CSpeechSubSystemSync();
    virtual void processEvent(const CHBSyncEvent &event);
    virtual void y3();
    virtual void y4();
    virtual void y5();
    virtual void y6();
    virtual void y7();
    virtual void y8();
    virtual void y9();
    virtual void y10();
    virtual void y11();
    virtual void y12();
    virtual void y13();
    virtual void y14();
    virtual void y15();

private:
    int m_4[3];
};

class CSpeechSubSystemTimer {
public:
    virtual ~CSpeechSubSystemTimer();

private:
    int m_4[45];
};

class CSpeechSubSystem : public CSpeechSubSystemMessages, public CSpeechSubSystemSync, public CSpeechSubSystemTimer {
public:
    CSpeechSubSystem(const CMostSubSystemConfig &config);
    virtual ~CSpeechSubSystem();
    virtual void onMessage(const CSpeechSyncEvent &event) __asm__("FUN_081cb868");
    virtual void processEvent(const CHBSyncEvent &event) __asm__("FUN_081c8470");
};

class CGSpeechIOImpl : public CHBObject, public CHBMOSTDeviceStub, public CSpeechSubSystem {
public:
    CGSpeechIOImpl();
    virtual ~CGSpeechIOImpl();
    virtual void onMessage(const CSpeechSyncEvent &event) __asm__("FUN_089ddd60");
    virtual void processEvent(const CHBSyncEvent &event) __asm__("FUN_089ddffc");

private:
    void processConnectSync(const CMostMessage &msg) __asm__("FUN_089dda98");
    void processDisconnectSync(const CMostMessage &msg) __asm__("FUN_089ddc0c");
    void processConnectSyncInitResource(const int &request, const int &status) __asm__("FUN_089dddf0");
    void processDisconnectSyncDeinitResource(const int &request, const int &status) __asm__("FUN_089ddee8");

    int m_busy;
    CSpeechFblock *m_fblock;
    CSpeechSyncProxy *m_proxy;
};

#endif
