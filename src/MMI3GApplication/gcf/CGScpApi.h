#ifndef CGSCPAPI_H
#define CGSCPAPI_H

#pragma interface

#include "CHBString.h"
#include "CHBList.h"

class CGcfApiBase;
struct GCFStruct;

struct CGcfApiEntry {
    CGcfApiBase *api;
    void (CGcfApiBase::*onConnected)();
    int (CGcfApiBase::*messageReceived)(GCFStruct *gcf);
};

class CtemicscpapiListener {
public:
    virtual CtemicscpapiListener *listener();
    virtual void connected();
    virtual void disconnected();
};

class Ctemicscpapi {
public:
    Ctemicscpapi(const char *threadName);
    virtual ~Ctemicscpapi();
    virtual void v2();
    virtual char **ctrlStrings() = 0;
    virtual const char *name() = 0;
    virtual void mapGCFMessageToApi(int channel, const CHBString &name, GCFStruct *gcf) = 0;
    virtual int send(GCFStruct *gcf, int flags);
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    void removeListener(CtemicscpapiListener *listener) __asm__("FUN_089eaf1c");
    void close() __asm__("FUN_089eb7e8");
    void setConnectionType(const char *type) __asm__("FUN_089eb700");
    void setPriority(int priority) __asm__("FUN_089ec378");
    void init() __asm__("FUN_089ead44");
    void addListener(CtemicscpapiListener *listener) __asm__("FUN_089eae48");
    int start() __asm__("FUN_089eb8a4");

private:
    int m_4[34];
};

template <> CHBList<CGcfApiEntry>::CHBList();
template <> CHBList<CGcfApiEntry>::~CHBList();
template <> CGcfApiEntry &CHBList<CGcfApiEntry>::operator[](int i);

class CGScpApi : public Ctemicscpapi, public CtemicscpapiListener {
public:
    CGScpApi(const CHBString &threadName, const CHBString &serviceName, const CHBString &connectionType, int priority);
    virtual ~CGScpApi();
    virtual char **ctrlStrings();
    virtual const char *name();
    virtual void mapGCFMessageToApi(int channel, const CHBString &name, GCFStruct *gcf);
    virtual CtemicscpapiListener *listener();
    virtual void connected();
    virtual void disconnected();
    CHBString destination() __asm__("FUN_08f70b88");
    void registerApi(const CGcfApiEntry &entry) __asm__("FUN_08f71038");
    void unregisterApi(CGcfApiBase *api) __asm__("FUN_08f70e14");

    CHBList<CGcfApiEntry> m_apis;
    CHBString m_name;
    char **m_ctrlStrings;
};

#endif
