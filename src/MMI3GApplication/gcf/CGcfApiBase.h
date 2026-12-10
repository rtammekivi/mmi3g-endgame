#ifndef CGCFAPIBASE_H
#define CGCFAPIBASE_H

#pragma interface

#include "CHBString.h"
#include "CHBList.h"
#include "CGcfMessage.h"
#include "CGScpApi.h"

class CGcfApiBase;
class CHBTimerListener;

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);
    ~CHBTimer();
    void stop() __asm__("FUN_08094a38");
    void start(int ms, int singleShot) __asm__("FUN_08094afc");
    int operator==(const CHBTimer &timer) const __asm__("FUN_080949b0");

private:
    int m_0[4];
};

class CSGEvent {
public:
    int m_0[5];
    const CHBTimer *timer;
};

class C_0964f67c_160 {
public:
    C_0964f67c_160();
    virtual ~C_0964f67c_160();
    virtual void processEvent(const CSGEvent &event) = 0;

private:
    int m_4[3];
};

class CGcfCallback {
public:
    virtual void invoke(CGcfMessage *msg, int status, int cookie) = 0;
    virtual CGcfCallback *clone() const = 0;
};

class CGcfEventHandler {
public:
    virtual void handle(CGcfMessage *msg) = 0;
    virtual CGcfEventHandler *clone() const = 0;
};

class CGcfApiCallback : public CGcfCallback {
public:
    typedef void (CGcfApiBase::*Fn)(CGcfMessage *msg, int status, int cookie);
    CGcfApiCallback(CGcfApiBase *obj, Fn fn);
    virtual void invoke(CGcfMessage *msg, int status, int cookie);
    virtual CGcfCallback *clone() const;
    void *operator new(unsigned size) throw();

    CGcfApiBase *m_obj;
    Fn m_fn;
};

struct CGcfPending {
    CGcfPending();
    CGcfPending(const CGcfPending &p);

    CHBString source;
    CGcfCallback *callback;
    int cookie;
};

struct CGcfQueuedCall {
    CGcfMessage *msg;
    CGcfCallback *callback;
    int cookie;
};

class CGcfHandlerMap {
public:
    CGcfHandlerMap();
    ~CGcfHandlerMap();
    int count() const { return m_count; }
    int find(const CHBString &key) __asm__("FUN_08f72a4c");
    CGcfEventHandler *&valueAt(int i) __asm__("FUN_08f72004");
    int insert(const CHBString &key, CGcfEventHandler *const &value) __asm__("FUN_08f72da8");

private:
    int m_count;
    int m_4[6];
};

class CGcfPendingMap {
public:
    CGcfPendingMap();
    ~CGcfPendingMap();
    int find(const int &key) __asm__("FUN_08f72ff4");
    CGcfPending &valueAt(int i) __asm__("FUN_08f720c4");
    int insert(const int &key, const CGcfPending &value) __asm__("FUN_08f7358c");
    void remove(int first, int last) __asm__("FUN_08f7312c");

private:
    int m_0[9];
};

template <> CHBList<CGcfQueuedCall>::CHBList();
template <> CHBList<CGcfQueuedCall>::~CHBList();
template <> CGcfQueuedCall &CHBList<CGcfQueuedCall>::operator[](int i);
template <> void CHBList<CGcfQueuedCall>::append(const CGcfQueuedCall &value);
template <> void CHBList<CGcfQueuedCall>::resize(int n, const CGcfQueuedCall &fill);

extern const int gcfInvalidId __asm__("d_09931fc8");

class CGcfApiBase : public C_0964f67c_160 {
public:
    CGcfApiBase(CGScpApi *client, const CHBString &name, int ownsClient);
    virtual ~CGcfApiBase();
    virtual void processEvent(const CSGEvent &event);
    virtual void registerEvents(CHBList<CHBString> events) = 0;
    virtual void onApiConnected();

    CGcfMessage *createCall(const char *name) __asm__("FUN_08f71c00");
    CGcfMessage *createResponse(const char *dest, int id) __asm__("FUN_08f71cf0");
    int add(const CHBString &name, const CGcfEventHandler &handler) __asm__("FUN_08f72de4");
    int abort(int id) __asm__("FUN_08f73058");
    int messageReceived(GCFStruct *gcf) __asm__("FUN_08f731a4");
    int executeCall(CGcfMessage *msg, int cookie, CGcfCallback &callback) __asm__("FUN_08f735c8");
    void registerEventList(const CHBList<CHBString> &events) __asm__("FUN_08f737f8");
    void setEventDestination() __asm__("FUN_08f73870");
    void onConnected() __asm__("FUN_08f739d0");
    CHBTimerListener *timerListener() __asm__("FUN_08f71b3c");

    CGScpApi *m_client;
    int m_ownsClient;
    CGcfHandlerMap m_handlers;
    CGcfPendingMap m_pending;
    CHBList<CHBString> m_events;
    CHBList<CGcfQueuedCall> m_queue;
    int m_state;
    CHBTimer m_timer;
    CHBString m_serviceName;
    CHBString m_name;
};

#endif
