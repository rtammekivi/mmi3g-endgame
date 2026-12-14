#ifndef CGSCPAPI_H
#define CGSCPAPI_H

#pragma interface

#include "CHBString.h"
#include "CHBList.h"

class CGcfApiBase;
struct GCFStruct;
struct GCFAddr;

struct CGcfApiEntry {
    CGcfApiBase *api;
    void (CGcfApiBase::*onConnected)();
    int (CGcfApiBase::*messageReceived)(GCFStruct *gcf);
};

class Ctemicscpapi;
class CtemicscpCallback;
class Ctemicstackelement;
class CtemicsacProxy;

struct CtemicscpEvent {
    int m_0[7];
    unsigned id;
};

class CtemicscpEventHandler {
public:
    CtemicscpEventHandler(const char *name);
    virtual ~CtemicscpEventHandler();
    virtual void processEvent(CtemicscpEvent *event) = 0;

private:
    int m_4[3];
};

class CtemicscpapiListener {
public:
    virtual CtemicscpapiListener *listener();
    virtual void connected(Ctemicscpapi *api);
    virtual void disconnected(Ctemicscpapi *api);
};

class CtemicscpMutex {
public:
    CtemicscpMutex(int recursive, int flags);
    ~CtemicscpMutex();
    int lock(int timeout) __asm__("FUN_080804bc");
    void unlock() __asm__("FUN_08080678");

private:
    int m_0[8];
};

struct CtemicscpListenerNode {
    CtemicscpapiListener *listener;
    CtemicscpListenerNode *next;
};

struct CtemicscpStackNode {
    Ctemicstackelement *element;
    CtemicscpStackNode *next;
};

class Ctemicscpapi : public CtemicscpEventHandler {
public:
    Ctemicscpapi(const char *threadName);
    virtual ~Ctemicscpapi();
    virtual void processEvent(CtemicscpEvent *event);
    virtual char **ctrlStrings() = 0;
    virtual const char *name() = 0;
    virtual void mapGCFMessageToApi(CtemicscpapiListener *listener, const CHBString &name, GCFStruct *gcf,
                                    CtemicscpCallback *callback) = 0;
    virtual int send(GCFStruct *gcf, CtemicscpCallback *callback);
    virtual void registered();
    virtual void ctrlRegister(const CHBString &msg, GCFStruct *gcf);
    virtual void ctrlReset(const CHBString &msg, GCFStruct *gcf);
    virtual void ctrlUnregister(const CHBString &msg, GCFStruct *gcf);
    void removeListener(CtemicscpapiListener *listener) __asm__("FUN_089eaf1c");
    void close() __asm__("FUN_089eb7e8");
    void setConnectionType(const char *type) __asm__("FUN_089eb700");
    void setPriority(unsigned priority) __asm__("FUN_089ec378");
    void init() __asm__("FUN_089ead44");
    void addListener(CtemicscpapiListener *listener) __asm__("FUN_089eae48");
    int start() __asm__("FUN_089eb8a4");
    unsigned nextCallId() __asm__("FUN_089eac48");
    int addStackElement(Ctemicstackelement *element) __asm__("FUN_089eac60");
    const char *connectionType() __asm__("FUN_089eace0");
    int parseGCFMessage(const char *msg, GCFStruct **gcf) __asm__("FUN_089eafd8");
    int freeGCFStruct(GCFStruct *gcf) __asm__("FUN_089eb074");
    void setCheckCallId(int check) __asm__("FUN_089eb108");
    int compareGCFAddr(GCFAddr *a, GCFAddr *b) __asm__("FUN_089eb144");
    int compareGCFStructWithoutCallID(GCFStruct *a, GCFStruct *b) __asm__("FUN_089eb1c8");
    int removeStackElement(GCFStruct *gcf, int checkCallId, Ctemicstackelement **element) __asm__("FUN_089eb264");
    int checkIncomingElementOnStack(GCFStruct *gcf, CtemicscpCallback *callback) __asm__("FUN_089eb378");
    int checkOutgoingElementOnStack(GCFStruct *gcf, Ctemicstackelement **element) __asm__("FUN_089eb4fc");
    GCFStruct *createGCFStruct(const char *src) __asm__("FUN_089eb664");
    void executeSSSCall(const CHBString &cmd, int flags) __asm__("FUN_089eb77c");
    void setAliveEvent(int set) __asm__("FUN_089ebbbc");
    int executeSACReading(CHBString msg) __asm__("FUN_089ebccc");

private:
    unsigned m_callId;
    int m_20;
    int m_registered;
    CHBString *m_threadName;
    CtemicscpListenerNode *m_listeners;
    CtemicscpMutex m_mutex;
    CtemicscpMutex m_listenerMutex;
    void *m_parser;
    CtemicscpStackNode *m_stack;
    int m_checkCallId;
    CHBString *m_connectionType;
    CtemicsacProxy *m_proxy;
    int m_openError;
    unsigned m_retries;
    int m_state;
    unsigned m_aliveCycle;
    CHBString m_name;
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
    virtual void mapGCFMessageToApi(CtemicscpapiListener *listener, const CHBString &name, GCFStruct *gcf,
                                    CtemicscpCallback *callback);
    virtual CtemicscpapiListener *listener();
    virtual void connected(Ctemicscpapi *api);
    virtual void disconnected(Ctemicscpapi *api);
    CHBString destination() __asm__("FUN_08f70b88");
    void registerApi(const CGcfApiEntry &entry) __asm__("FUN_08f71038");
    void unregisterApi(CGcfApiBase *api) __asm__("FUN_08f70e14");

    CHBList<CGcfApiEntry> m_apis;
    CHBString m_name;
    char **m_ctrlStrings;
};

#endif
