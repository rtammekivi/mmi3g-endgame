#ifndef CCOMPROXY_H
#define CCOMPROXY_H

#pragma interface

#include "CASWDLCheckedSocketStream.h"
#include "CCOMReceiver.h"

class CCOMHandler {
public:
    virtual void processReply(CCOMInput &input) = 0;
    virtual void processRequest(CCOMInput &input) = 0;
    virtual void onDisconnected() = 0;
};

class CCOMHandlerMap {
public:
    CCOMHandlerMap();
    ~CCOMHandlerMap();
    int find(const CHBString &name) __asm__("FUN_086bd280");
    CCOMHandler *&at(int index) __asm__("FUN_086bcf60");
    bool remove(const CHBString &name) __asm__("FUN_086bd84c");

private:
    int m_0[7];
};

class CCOMDataEvent {
public:
    CCOMInput &input() __asm__("FUN_086d87b4");
};

class CCOMMessageEvent {
public:
    int m_0[5];
    CCOMDataEvent m_data;
};

class CCOMProxyBase {
public:
    CCOMProxyBase();
    virtual ~CCOMProxyBase();
    virtual void processEvent(const CCOMMessageEvent &event) = 0;

private:
    int m_4[3];
};

class CCOMProxy : public CCOMProxyBase {
public:
    CCOMProxy();
    virtual ~CCOMProxy();
    virtual void processEvent(CCOMMessageEvent &event) __asm__("FUN_086bd2c4");
    CCOMServer *server() __asm__("FUN_086bcc0a");
    void removeHandler(const CHBString &name, CCOMHandler *handler) __asm__("FUN_086bd888");

private:
    CCOMHandlerMap m_handlers;
    CCOMServer *m_server;
    short m_thread;
};

#endif
