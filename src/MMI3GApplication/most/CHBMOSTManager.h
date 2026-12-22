#ifndef CHBMOSTMANAGER_H
#define CHBMOSTMANAGER_H

#pragma interface

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbFatal(int line, const char *file, const char *text) __asm__("FUN_0807eebc");
void **hbThreadSlot(int key) __asm__("FUN_08080f34");

extern const char mostManagerFile[] __asm__("s_093d383c");
extern const char notMostCapable[] __asm__("s_093d3850");
extern const int mostClientType __asm__("d_09a6b810");

class CHBMOSTDevices;

class CHBObject {
public:
    CHBObject();
    virtual ~CHBObject();

private:
    int m_4[4];
};

class CHBMOSTClient {
public:
    static CHBMOSTClient *cast(CHBObject *object, const int &type) __asm__("FUN_080604b4");
    void connect() __asm__("FUN_0808b954");
};

class CHBThreadAgent {
public:
    CHBThreadAgent();
    virtual ~CHBThreadAgent();
    void start() __asm__("FUN_080729d0");
    static CHBThreadAgent *current() __asm__("FUN_08072ae4");

private:
    int m_4[3];
};

class CHBLogDevAdmin {
public:
    CHBLogDevAdmin(const CHBMOSTDevices *devices);
    ~CHBLogDevAdmin();

private:
    int m_0[37];
};

class CHBMOSTDeviceMaps {
public:
    CHBMOSTDeviceMaps(const CHBMOSTDevices *devices);
    ~CHBMOSTDeviceMaps();

private:
    int m_0[19];
};

class CHBMOSTDispatcher {
public:
    CHBMOSTDispatcher(CHBLogDevAdmin &admin, CHBMOSTDeviceMaps &maps);
    ~CHBMOSTDispatcher();
    void add(CHBMOSTClient *client) __asm__("FUN_0808c8a0");

    const CHBMOSTDevices *devices() const { return m_devices; }
    const CHBMOSTDevices *ids() const { return m_ids; }

private:
    int m_0[28];
    const CHBMOSTDevices *m_devices;
    const CHBMOSTDevices *m_ids;
};

struct CHBMOSTInstances {
    int m_0;
    const CHBMOSTDevices *m_devices;
    const CHBMOSTDevices *m_ids;
};

class CHBMOSTManager : public CHBObject, public CHBThreadAgent {
public:
    CHBMOSTManager();
    virtual ~CHBMOSTManager();
    virtual void attach(CHBObject *object) __asm__("FUN_08063d54");
    static CHBMOSTManager *current() __asm__("FUN_08063e00");

private:
    CHBMOSTDispatcher m_dispatcher;
    CHBLogDevAdmin m_logDevAdmin;
    CHBMOSTDeviceMaps m_deviceMaps;
    CHBMOSTInstances m_instances;
};

class CHBMOSTManagerSlot {
public:
    CHBMOSTManager *get() const { return *(CHBMOSTManager **)hbThreadSlot(m_key); }
    void set(CHBMOSTManager *const &value) __asm__("FUN_08063b48");

private:
    char m_0[12];
    int m_key;
};

int operator==(CHBMOSTManager *value, const CHBMOSTManagerSlot &slot) __asm__("FUN_08063ddc");

extern CHBMOSTManagerSlot mostManager __asm__("d_09a6af60");

#endif
