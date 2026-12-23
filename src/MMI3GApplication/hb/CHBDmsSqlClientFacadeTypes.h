#ifndef CHBDMSSQLCLIENTFACADETYPES_H
#define CHBDMSSQLCLIENTFACADETYPES_H

#pragma interface

#include "CHBDmsStatementInfo.h"

class CHBVariant {
public:
    CHBVariant();
    CHBVariant(int value);
    ~CHBVariant();
    CHBVariant &operator=(const CHBVariant &value) __asm__("FUN_0832900c");

private:
    char m_type;
    int m_value;
};

class CHBDmsStatus {
public:
    CHBDmsStatus() : m_code(0) {}
    CHBDmsStatus(const CHBDmsStatus &status) : m_code(status.m_code) {}

private:
    int m_code;
};

class CHBDmsStatusPtr {
public:
    CHBDmsStatus status() const __asm__("FUN_0833260c");

private:
    int m_p;
};

struct CHBDmsEvent {
    int m_0[6];
    int m_type;
    int m_id;
    int m_request;
};

enum { DMS_EVENT_VIEW = 0x80000000, DMS_EVENT_TABLES = 0x80000002, DMS_EVENT_RESULT = 0x80000003, DMS_EVENT_REPLY = 512 };

class CHBDmsFacadeBase {
public:
    CHBDmsFacadeBase();
    virtual ~CHBDmsFacadeBase();
    virtual void processEvent(const CHBDmsEvent *event);

private:
    int m_4[3];
};

class CHBDmsSqlClientListener {
public:
    virtual void l0();
    virtual void l1();
    virtual void onExecuted(int request, CHBDmsStatus status, const CHBVariant &value);
};

class CHBDmsSqlProxyClient {
public:
    int state() const { return m_state; }
    const CHBDmsStatusPtr &result() const { return m_result; }
    const int &value() const { return m_value; }
    const int &lastError() const { return m_lastError; }
    void removeListener(CHBDmsFacadeBase *listener) __asm__("FUN_08f5f26c");
    int select(CHBDmsFacadeBase *listener, CHBDmsStatementInfo &info) __asm__("FUN_08f5f4b8");
    int update(CHBDmsFacadeBase *listener, CHBDmsMultiStatementInfo &info) __asm__("FUN_08f5f51c");
    int select(CHBDmsFacadeBase *listener, CHBDmsStatementInfo &info, int *flags) __asm__("FUN_08f5f2d8");
    int update(CHBDmsFacadeBase *listener, CHBDmsMultiStatementInfo &info, int *flags) __asm__("FUN_08f5f3c8");
    int attach(CHBDmsFacadeBase *listener, const CHBString &alias, const CHBString &path, int mode)
        __asm__("FUN_08f5f990");
    int detach(CHBDmsFacadeBase *listener, const CHBString &alias) __asm__("FUN_08f5fa10");

private:
    int m_0[29];
    int m_state;
    int m_120[3];
    CHBDmsStatusPtr m_result;
    int m_value;
    int m_lastError;
};

CHBDmsSqlProxyClient *hbDmsSqlProxyClient(const char *name) __asm__("FUN_08f5f1cc");
void hbDmsReleaseSqlProxyClient(const char *name) __asm__("FUN_08f5f1f8");
void hbDmsReleaseSqlProxyClient(CHBDmsSqlProxyClient *proxy) __asm__("FUN_08f5f210");

class CHBDmsSqlClientFacade;

void hbDmsUnregisterClient(CHBDmsSqlClientFacade *client, const char *name) __asm__("FUN_08f60da0");

class CHBDmsSqlView {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void release();
};

class CHBDmsSqlClientViewBase : public CHBDmsFacadeBase, public CHBDmsSqlView {
};

class CHBDmsSqlClientViews {
public:
    CHBDmsSqlClientViews(int capacity);
    ~CHBDmsSqlClientViews();
    CHBDmsSqlClientViewBase *&operator[](int index) __asm__("FUN_0805f3e4");
    void remove(int first, int last) __asm__("FUN_080772e0");
    int indexOf(CHBDmsSqlClientViewBase *const &view) const __asm__("FUN_0807be4c");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[3];
};

struct CHBDmsTableState {
    int m_state;
    CHBString m_name;
};

class CHBDmsTableStates {
public:
    CHBDmsTableStates(int capacity);
    ~CHBDmsTableStates();
    CHBDmsTableState &operator[](int index) __asm__("FUN_08f5cdd4");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[4];
};

class CHBDmsSqlClientTable : public CHBDmsFacadeBase {
public:
    CHBDmsSqlClientTable(const CHBString &name);
    virtual ~CHBDmsSqlClientTable();
    virtual void processEvent(const CHBDmsEvent *event) __asm__("FUN_08f5d360");
    int find(const CHBString &table) __asm__("FUN_08f5ce0c");
    void updateViews(const CHBDmsTableState &table) __asm__("FUN_08f5ce94");

private:
    int m_eventType;
    int m_eventId;
    CHBDmsSqlProxyClient *m_proxy;
    CHBDmsSqlClientViews m_views;
    CHBDmsTableStates m_tables;
    int m_attached;
    CHBString m_name;
};

struct CHBDmsPendingRequest {
    CHBDmsPendingRequest(unsigned event, int request, CHBDmsSqlClientListener *listener);

    unsigned m_event;
    int m_request;
    CHBDmsSqlClientListener *m_listener;
};

class CHBDmsPendingRequests {
public:
    CHBDmsPendingRequests(int capacity, int flags);
    ~CHBDmsPendingRequests();
    int find(const CHBDmsPendingRequest &request) const __asm__("FUN_08f5bbdc");
    const CHBDmsPendingRequest &operator[](int index) const __asm__("FUN_08f5bc34");
    void remove(int first, int last) __asm__("FUN_08f5bc80");
    int insert(const CHBDmsPendingRequest &request) __asm__("FUN_08f5c674");

private:
    int m_0[8];
};

class CHBDmsSqlClientInterface {
public:
    virtual ~CHBDmsSqlClientInterface();
};

class CHBDmsTransactionInterface {
public:
    virtual ~CHBDmsTransactionInterface();
    virtual void t2();
    virtual void addRef();
    virtual void t4();
    virtual void t5();
    virtual void t6();
    virtual void t7();
    virtual void t8();
    virtual void t9();
    virtual void t10();
    virtual int begin();
    virtual int beginNotify(int notifySteps);
    virtual void t13();
    virtual void t14();
    virtual void t15();
    virtual void t16();
    virtual void t17();
    virtual void t18();
    virtual void t19();
    virtual void t20();
    virtual void setAll(int all);
};

class CHBDmsSqlTransactionClient : public CHBDmsFacadeBase, public CHBDmsTransactionInterface {
};

CHBDmsSqlTransactionClient *createTransactionClient(CHBDmsSqlClientListener *listener, const CHBString &name, int flags)
    __asm__("FUN_08f62130");

class CHBDmsSqlClientFacade : public CHBDmsFacadeBase, public CHBDmsSqlClientInterface {
public:
    virtual ~CHBDmsSqlClientFacade();
    virtual void processEvent(const CHBDmsEvent *event) __asm__("FUN_08f5bcf0");
    virtual void f3();
    virtual void f4();
    virtual int executeQuery(CHBDmsSqlClientListener *listener, const CHBString &query, int count,
                             const CDmsStringList &columns, int flags) __asm__("FUN_08f5cb50");
    virtual int executeQuery(CHBDmsSqlClientListener *listener, const CHBString &query, int count,
                             const CDmsStringList &columns) __asm__("FUN_08f5c8b0");
    virtual CHBDmsTransactionInterface *createTransaction(CHBDmsSqlClientListener *listener, int flags)
        __asm__("FUN_08f5b6dc");
    virtual CHBDmsTransactionInterface *createBatchTransaction(CHBDmsSqlClientListener *listener, int flags)
        __asm__("FUN_08f5b728");
    virtual CHBDmsTransactionInterface *beginTransaction(CHBDmsSqlClientListener *listener, int flags)
        __asm__("FUN_08f5b820");
    virtual CHBDmsTransactionInterface *beginTransaction(CHBDmsSqlClientListener *listener, int notifySteps, int flags)
        __asm__("FUN_08f5b7a0");
    virtual void removeTransaction(CHBDmsTransactionInterface *transaction) __asm__("FUN_08f5b6b4");
    virtual void release(CHBDmsSqlClientListener *listener, int force) __asm__("FUN_08f5bdec");
    virtual int execute(CHBDmsSqlClientListener *listener, CHBDmsMultiStatementInfo &info) __asm__("FUN_08f5c7d4");
    virtual int lastError();
    virtual void f15();
    virtual void attach(CHBDmsSqlClientListener *listener, const CHBString &alias, const CHBString &path, int mode)
        __asm__("FUN_08f5c760");
    virtual void detach(CHBDmsSqlClientListener *listener, const CHBString &alias) __asm__("FUN_08f5c6f4");

    void removeView(CHBDmsSqlClientViewBase *view) __asm__("FUN_08f5be78");

private:
    int execute(CHBDmsSqlClientListener *listener, CHBDmsStatementInfo &info) __asm__("FUN_08f5c83c");
    int execute(CHBDmsSqlClientListener *listener, CHBDmsMultiStatementInfo &info, int flags) __asm__("FUN_08f5c9d8");
    int execute(CHBDmsSqlClientListener *listener, CHBDmsStatementInfo &info, int flags) __asm__("FUN_08f5cad4");

    int m_eventType;
    int m_eventId;
    CHBDmsSqlProxyClient *m_proxy;
    CHBVariant m_32;
    int m_request;
    int m_44;
    CHBDmsSqlClientViews m_views;
    CHBDmsTransactionInterface *m_transaction;
    CHBString m_name;
    CHBDmsPendingRequests m_requests;
    int m_refs;
    CHBDmsSqlClientTable m_table;
    int m_lastError;
};

#endif
