#ifndef CDSISHELLSA_H
#define CDSISHELLSA_H

#include "CDSIStream.h"

#pragma interface

class CDSIServiceAdapterListener {
public:
    virtual void l0();
    virtual void l1();
    virtual void l2();
};

class CDSIServiceAdapterConfig {
public:
    char m_0[280];
    int m_fatalExceptions;
};

class CDSIServiceAdapterBase {
public:
    virtual ~CDSIServiceAdapterBase();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void processServiceNotification(int id);
    virtual void setNotification(int id);
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual int notificationSize(int id);
    virtual void v19();
    virtual void v20();
};

class CDSIServiceAdapter : public CDSIServiceAdapterBase, public CDSIServiceAdapterListener {
public:
    CDSIServiceAdapter(int type, int instance, const char *name, const char *version, int queue, int worker);
    virtual ~CDSIServiceAdapter();
    int clientId() const __asm__("FUN_086fcf76");
    const char *name() const __asm__("FUN_086fcfd8");
    CDSIServiceAdapterConfig *config() const __asm__("FUN_086fd076");
    bool skipNotification(int id, bool set) __asm__("FUN_086fd088");
    int requestSequence(int id) const __asm__("FUN_086fd0d4");
    const char *updateName(int id) const __asm__("FUN_086fd0ec");
    int instance() const __asm__("FUN_086fd11c");
    int sendError(int code, const CHBString &text, int sequence) __asm__("FUN_086fe5dc");
    bool sendStream(CDSIStream *stream) __asm__("FUN_086fe934");

private:
    char m_8[140];
};

class CDSIShellNotificationHandler {
public:
    CDSIShellNotificationHandler();
    virtual ~CDSIShellNotificationHandler();
    virtual void n2();

private:
    char m_4[12];
};

class CDSIShellRequestHandler {
public:
    CDSIShellRequestHandler();
    virtual ~CDSIShellRequestHandler();
    void connect() __asm__("FUN_08703e3c");

private:
    char m_4[12];
};

class CDSIShellProxy {
public:
    static CDSIShellProxy *create(int instance) __asm__("FUN_08705960");
    void clearNotification(int id, CDSIShellNotificationHandler *handler) __asm__("FUN_087059e8");

    const short &component() const { return m_component; }
    const int &state() const { return m_state; }
    const int &result() const { return m_result; }

private:
    char m_0[112];
    short m_component;
    int m_state;
    int m_result;
};

class CDSIShellEvent {
public:
    CDSIShellEvent() __asm__("FUN_087040e0");
    ~CDSIShellEvent() __asm__("FUN_087040f8");
    void post() __asm__("FUN_08704c9c");

    short m_clientId;
    short m_type;
    const int *m_notifications;
    int m_startParams[3];
    int m_stopParams[2];
};

struct CDSIProxyResult {
    int m_0;
    int m_result;
};

struct CDSIProxyEvent {
    char m_0[20];
    CDSIProxyResult m_status;
    int m_id;
};

class CDSIShellSA : public CDSIServiceAdapter, public CDSIShellNotificationHandler, public CDSIShellRequestHandler {
public:
    CDSIShellSA(int instance, int queue, int worker);
    virtual ~CDSIShellSA();
    void createProxy() __asm__("FUN_08703e58");
    void clearNotification(int id) __asm__("FUN_08703ff0");
    void setAllAsyncResponseNotifications() __asm__("FUN_08704150");
    const char *idName(int id, bool request) const __asm__("FUN_087041fc");
    int idKind(int id, bool request) const __asm__("FUN_0870428c");
    int mapId(int id, bool request) const __asm__("FUN_08704300");
    void processProxyEvent(const CDSIProxyEvent *event) __asm__("FUN_08704398");
    virtual void processServiceNotification(int id) __asm__("FUN_0870486c");
    bool processRequestStream(CDSIStream *stream) __asm__("FUN_08704cbc");
    void sendSetNotificationsEvent(const int *notifications, bool set) __asm__("FUN_08704e5c");

private:
    CDSIShellProxy *m_proxy;
};

#endif
