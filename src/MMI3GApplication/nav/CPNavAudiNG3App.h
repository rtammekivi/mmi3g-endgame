#ifndef CPNAVAUDING3APP_H
#define CPNAVAUDING3APP_H

#pragma interface
#include "CHBTrace.h"
#include "CNavCtrlEvent.h"

class CDeviceInterface {
public:
    virtual ~CDeviceInterface();
};

class CSubsystemInterface {
public:
    virtual ~CSubsystemInterface();
};

class CDeviceContainer {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void add(CDeviceInterface *device);
};

class CSubsystemHandle {
public:
    virtual ~CSubsystemHandle();

private:
    int m_4;
};

typedef void (*FSubsystemCallback)(void *);

class CTrafficSubsystem : public CSubsystemHandle, public CSubsystemInterface {
public:
    CTrafficSubsystem(int role, int priority, void *config, FSubsystemCallback callback, int flags);

private:
    int m_12[46];
};

class CNavigationSubsystem : public CSubsystemHandle, public CSubsystemInterface {
public:
    CNavigationSubsystem(void *config, int role, int hasGuidance, int hasTraffic, int hasSpeller, int hasRoutes, int hasMap, int hasVoice, int hasImport, int hasExport);

private:
    int m_12[224];
};

class CRouteSubsystem : public CSubsystemHandle, public CSubsystemInterface {
public:
    CRouteSubsystem(int role, int priority, void *config, FSubsystemCallback callback);

private:
    int m_12[37];
};

class CDeviceHandle {
public:
    virtual ~CDeviceHandle();

private:
    int m_4[5];
};

class CNavMainDevice : public CDeviceHandle, public CDeviceInterface {
public:
    CNavMainDevice(CDeviceContainer *container, int role, int a, int b, int c, int d, int e);

private:
    int m_28[202];
};

class CNavRouteDevice : public CDeviceHandle, public CDeviceInterface {
public:
    CNavRouteDevice(CDeviceContainer *container, int role, int a, int b, int c, int d, int e);

private:
    int m_28[202];
};

class CNavMapDevice : public CDeviceHandle, public CDeviceInterface {
public:
    CNavMapDevice(CDeviceContainer *container, int role, int a, int b, int c, int d, int e);

private:
    int m_28[202];
};

class CNavAppPersistence {
public:
    CNavAppPersistence(const CHBString &ctrlName, const int &version);

private:
    int m_0[43];
};

class CNavPersistenceClient {
public:
    CNavPersistenceClient(const CHBString &name, CNavAppPersistence *persistence, int isActive);
    virtual ~CNavPersistenceClient();
    virtual void vf08();
    virtual void activate(int isActive);

private:
    int m_4[16];
};

class CNavigationAppConfig {
public:
    CSubsystemInterface *createNavigationSubsystem(void *config) __asm__("FUN_08126e4c");
    CSubsystemInterface *createRouteSubsystem(void *config) __asm__("FUN_08126ff8");
};

class CPNavAudiNG3AppConfig {
public:
    CSubsystemInterface *createTrafficSubsystem(void *config) __asm__("FUN_0856ef60");
    CSubsystemInterface *createNavigationSubsystem(void *config) __asm__("FUN_0856f02c");
    CNavPersistenceClient *createPersistence() __asm__("FUN_0856f084");
    CSubsystemInterface *createRouteSubsystem(void *config) __asm__("FUN_0856f11c");
    void createDevices(CDeviceContainer *container) __asm__("FUN_0856f1f4");
};

class CNavSpeakingState {
    int m_0[27];

public:
    int m_isSpeaking;
    const int &isSpeaking() const { return m_isSpeaking; }

private:
    int m_112[1180];

public:
    int m_status;
    const int &getSpeaking(int &status) const
    {
        status = m_status;
        return m_isSpeaking;
    }
    int isSpeaking(int &value) const
    {
        value = m_isSpeaking;
        return m_status;
    }
};

class CNavSpeakingListener {
public:
    const CNavSpeakingState *state() const __asm__("FUN_08135edc");
    void setSpeaking(const int &isSpeaking) __asm__("FUN_08129674");
};

class CPNavAudiNG3AppADRSM {
public:
    void processEvent(const CNavAppEvent &event) __asm__("FUN_0856f3e8");

private:
    int m_0;
    CNavSpeakingListener *m_listener;
};

#endif
