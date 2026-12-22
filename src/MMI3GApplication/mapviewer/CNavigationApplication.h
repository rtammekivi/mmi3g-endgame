#ifndef CNAVIGATIONAPPLICATION_H
#define CNAVIGATIONAPPLICATION_H

#pragma interface

class CHBObject {
public:
    CHBObject();
    virtual ~CHBObject();
    virtual void onStart();
    virtual void onStop();
    virtual void onIdle();
    virtual void loadPersistency();
    virtual void savePersistency();

private:
    int m_data[4];
};

class CHBMOSTDeviceStub {
public:
    CHBMOSTDeviceStub();
    virtual ~CHBMOSTDeviceStub();
    virtual void onMessage();
    virtual void onDisconnect();
    virtual void onConnect();
    virtual void onConnectionLost();

private:
    int m_data[26];
};

class CPowerListener {
public:
    CPowerListener(const char *name);
    virtual ~CPowerListener();
    virtual void onPowerDown();

private:
    int m_data[6];
};

class CSGPersistencyClientStub {
public:
    CSGPersistencyClientStub();
    virtual ~CSGPersistencyClientStub();
    virtual void onMessage();
    virtual void onDisconnect();

private:
    int m_data[26];
};

class CSGPersistencyContext;

class CSGPersistency {
public:
    static CSGPersistency *attach(CSGPersistencyContext *context) __asm__("FUN_0852954c");
    static void detach(CSGPersistencyContext *context) __asm__("FUN_085295a8");
};

class CNavigationApplication : public CHBObject,
                               public CHBMOSTDeviceStub,
                               public CPowerListener,
                               public CSGPersistencyClientStub {
public:
    CNavigationApplication();
    virtual ~CNavigationApplication();
    virtual void onStart();

private:
    CSGPersistency *m_persistency;
    const char *m_threadName;
    int m_state;
};

#endif
