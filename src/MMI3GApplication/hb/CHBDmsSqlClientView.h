#ifndef CHBDMSSQLCLIENTVIEW_H
#define CHBDMSSQLCLIENTVIEW_H

#pragma interface

#include "CHBDmsStatementInfo.h"
#include "CHBList.h"

template <> CHBList<int>::CHBList(int capacity);
template <> CHBList<int>::CHBList(const CHBList<int> &other);
template <> CHBList<int>::~CHBList();
template <> CHBList<int> &CHBList<int>::operator=(const CHBList<int> &other) __asm__("FUN_080d6bd4");

class CHBVariantMap;

class CHBVariant {
public:
    CHBVariant();
    CHBVariant(const CHBVariantMap &map);
    ~CHBVariant();
    CHBVariant &operator=(const CHBVariant &value) __asm__("FUN_0832900c");
    int toMap(CHBVariantMap &map) const __asm__("FUN_08329968");
    unsigned toUInt() const __asm__("FUN_083290aa");
    int isEmpty() const { return m_type == 0; }

private:
    char m_type;
    int m_value;
};

class CHBVariantList {
public:
    CHBVariantList();
    ~CHBVariantList();
    CHBVariantList &operator=(const CHBVariantList &list) __asm__("FUN_083287dc");
    CHBVariant at(int index) const __asm__("FUN_0831a890");
    int get(int index, CHBVariant &value) const __asm__("FUN_08f5b608");

private:
    void *m_0[2];
};

class CHBVariantMap {
public:
    CHBVariantMap();
    ~CHBVariantMap();
    unsigned count() const __asm__("FUN_0831c4f0");
    int get(unsigned row, CHBVariantList &values) const __asm__("FUN_08f5ec10");

private:
    void *m_0[2];
};

class CHBDmsRowData {
public:
    CHBDmsRowData();
    ~CHBDmsRowData();
    CHBDmsRowData &operator=(const CHBDmsRowData &data) __asm__("FUN_0832ca40");

private:
    void *m_0;
};

CHBVariantList readRow(const CHBDmsRowData &data, CHBList<int> offsets, unsigned row, unsigned columns)
    __asm__("FUN_083326bc");
CHBVariantMap readRows(const CHBDmsRowData &data, CHBList<int> offsets, unsigned columns) __asm__("FUN_08332a0c");

class CHBDmsStatus {
public:
    CHBDmsStatus() : m_code(0) {}
    CHBDmsStatus(int code) : m_code(code) {}
    CHBDmsStatus(const CHBDmsStatus &status) : m_code(status.m_code) {}
    bool isOk() const { return m_code == 0; }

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

struct CHBDmsTableState {
    CHBDmsTableState();
    ~CHBDmsTableState();
    CHBDmsTableState &operator=(const CHBDmsTableState &state) __asm__("FUN_0832cfd4");

    unsigned m_state;
    CHBString m_name;
};

class CHBDmsFacadeBase {
public:
    CHBDmsFacadeBase();
    virtual ~CHBDmsFacadeBase();
    virtual void processEvent(const CHBDmsEvent *event);

private:
    int m_4[3];
};

class CHBDmsResultSet {
public:
    virtual void r0();
    virtual void r1();
    virtual void r2();
    virtual unsigned columnCount();

    int m_4[15];
    CHBDmsRowData m_data;
    int m_68;
    CHBList<int> m_offsets;
};

class CHBDmsColumnInfo {
public:
    CHBDmsColumnInfo(CHBDmsResultSet &result);
    virtual unsigned count() const;
    virtual void column();
    virtual void c2();
    virtual ~CHBDmsColumnInfo();

private:
    int m_4[7];
};

class CHBDmsRow {
public:
    CHBDmsRow(const CHBDmsColumnInfo *columns, const CHBVariantList &values);
    ~CHBDmsRow();
    CHBDmsRow &operator=(const CHBDmsRow &row) __asm__("FUN_08f5b56c");

private:
    const CHBDmsColumnInfo *m_columns;
    CHBVariantList m_values;
};

class CHBDmsRowValues {
public:
    CHBDmsRowValues(const CHBVariantList &values);
    ~CHBDmsRowValues();
    CHBDmsRowValues &operator=(const CHBDmsRowValues &row) __asm__("FUN_08f5f184");

private:
    CHBVariantList m_values;
};

class CHBDmsViewProxy {
public:
    int state() const { return m_state; }
    int tableEvent() const { return m_tableEvent; }
    const CHBDmsTableState &table() const { return m_table; }
    const CHBDmsStatusPtr &result() const { return m_result; }
    const int &value() const { return m_value; }
    CHBDmsResultSet &resultSet() { return m_resultSet; }
    void removeListener(CHBDmsFacadeBase *listener) __asm__("FUN_08f5f26c");
    int open(CHBDmsFacadeBase *listener, CHBDmsStatementInfo &info) __asm__("FUN_08f5f594");
    int fetch(CHBDmsFacadeBase *listener, CHBDmsStatementInfo &info, int row) __asm__("FUN_08f5f5f8");

private:
    int m_0[25];
    CHBDmsTableState m_table;
    int m_tableEvent;
    int m_112[2];
    int m_state;
    int m_124[2];
    CHBDmsStatusPtr m_result;
    int m_value;
    int m_140;
    CHBDmsResultSet m_resultSet;
};

void hbDmsReleaseViewProxy(CHBDmsViewProxy *proxy) __asm__("FUN_08f5f210");

class CHBDmsViewClient;

class CHBDmsViewFacade {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void release(void *listener, int force);
    void removeView(CHBDmsViewClient *view) __asm__("FUN_08f5be78");
};

CHBDmsViewFacade *hbDmsFindFacade(const CHBString &name) __asm__("FUN_08f5ba48");

class CHBDmsViewTable {
public:
    void add(const CDmsStringList &tables, CHBDmsViewClient *view) __asm__("FUN_08f5d400");
    void remove(CHBDmsViewClient *view) __asm__("FUN_08f5d044");
    int state(const CHBString &table) __asm__("FUN_08f5ce60");
};

class CHBDmsViewListener;

class CHBDmsView {
public:
    CHBDmsView();
    virtual ~CHBDmsView();
    virtual void *queryInterface(const void *id);
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual int state();
    virtual int status();
    virtual const CHBDmsColumnInfo *columns();
    virtual CHBDmsStatus value(unsigned row, int column, CHBVariant &value);
    virtual CHBVariant value(unsigned row, int column);
    virtual CHBDmsStatus fetchRow(unsigned index, CHBDmsRow &row);
    virtual CHBDmsStatus fetchRow(unsigned index, CHBDmsRowValues &row);
    virtual CHBDmsStatus rows(CHBVariantMap &rows);
    virtual void addTables(const CDmsStringList &tables);
    virtual int fetch(int first, int count, int row);
    virtual void addListener(CHBDmsViewListener *listener);
    virtual void removeListener(CHBDmsViewListener *listener);
    virtual void v14();
    virtual int query(const CDmsSelectOptions *options, int first, int count, int row);
    virtual void v18();
    virtual void fetchFrom(int row);
    virtual int rowCount();
};

class CHBDmsViewListener {
public:
    virtual void l0();
    virtual void l1();
    virtual void l2();
    virtual void onState(CHBDmsView *view, int state);
    virtual void onChanged(CHBDmsView *view);
    virtual void onResult(CHBDmsStatus status, CHBDmsView *view);
    virtual void onResult(CHBDmsStatus status, CHBDmsView *view, int request);
    virtual void l7();
    virtual void l8();
    virtual void l9();
    virtual void l10();
    virtual void onNotified(CHBDmsView *view, CHBDmsStatus status);
    virtual void l12();
    virtual void onOpened(CHBDmsStatus status, CHBDmsView *view, int request);
};

class CHBDmsViewListeners {
public:
    CHBDmsViewListeners(int capacity);
    ~CHBDmsViewListeners();
    CHBDmsViewListener *&operator[](int index) __asm__("FUN_0805f3e4");
    void append(void *const &listener) __asm__("FUN_0805f580");
    void remove(int first, int last) __asm__("FUN_080772e0");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[3];
};

struct CHBTimerEvent {
    int m_0[5];
    int m_timer;
};

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void onTimer(const CHBTimerEvent *event);

private:
    int m_4[3];
};

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);
    ~CHBTimer();
    void start(int ms, int once) __asm__("FUN_08094afc");

private:
    int m_0[4];
};

int timerOwns(int timer, const CHBTimer *owner) __asm__("FUN_080949b0");

class CHBDmsViewClient : public CHBDmsFacadeBase, public CHBDmsView, public CHBTimerListener {
public:
    CHBDmsViewClient();
    virtual ~CHBDmsViewClient();
    virtual void processEvent(const CHBDmsEvent *event) __asm__("FUN_08f5e3dc");
    virtual void *queryInterface(const void *id) __asm__("FUN_08f5d8c8");
    virtual int state();
    virtual int status();
    virtual const CHBDmsColumnInfo *columns();
    virtual CHBDmsStatus value(unsigned row, int column, CHBVariant &value) __asm__("FUN_08f5ef14");
    virtual CHBVariant value(unsigned row, int column) __asm__("FUN_08f5ee9c");
    virtual CHBDmsStatus fetchRow(unsigned index, CHBDmsRow &row) __asm__("FUN_08f5edf8");
    virtual CHBDmsStatus fetchRow(unsigned index, CHBDmsRowValues &row) __asm__("FUN_08f5ed64");
    virtual int fetch(int first, int count, int row) __asm__("FUN_08f5d6a0");
    virtual CHBDmsStatus rows(CHBVariantMap &rows) __asm__("FUN_08f5dcbc");
    virtual void addTables(const CDmsStringList &tables) __asm__("FUN_08f5e848");
    virtual void v14();
    virtual int query(const CDmsSelectOptions *options, int first, int count, int row) __asm__("FUN_08f5e928");
    virtual void addListener(CHBDmsViewListener *listener) __asm__("FUN_08f5ebb0");
    virtual void removeListener(CHBDmsViewListener *listener) __asm__("FUN_08f5e7d8");
    virtual void v18();
    virtual void fetchFrom(int row) __asm__("FUN_08f5d748");
    virtual int rowCount() __asm__("FUN_08f5d7e4");
    virtual void onTimer(const CHBTimerEvent *event) __asm__("FUN_08f5e140");

    void addRef() __asm__("FUN_08f5d7a0");
    void release() __asm__("FUN_08f5d848");
    void update(const CHBDmsTableState &table, int force) __asm__("FUN_08f5e1f8");

private:
    int readValues(unsigned row, CHBVariantList &values) __asm__("FUN_08f5ec40");
    CHBDmsViewClient *self() __asm__("FUN_08f5d564");
    void notifyState()
    {
        if (m_listener)
            m_listener->onState(this, m_state);
        for (int i = 0; i < m_listeners.count(); i++)
            if (m_listeners[i])
                m_listeners[i]->onState(this, m_state);
    }
    void execute()
    {
        if (m_notify && m_info.tableCount() > 0) {
            m_info.setNotify(1);
            m_proxy->open(this, m_info);
            m_notified = 1;
        } else {
            m_proxy->open(this, m_info);
        }
    }

    volatile unsigned m_refs;
    int m_eventType;
    int m_eventId;
    CHBDmsViewProxy *m_proxy;
    CHBVariant m_rows;
    CHBDmsRowData m_data;
    CHBList<int> m_offsets;
    CHBVariant m_80;
    int m_requests;
    CHBDmsViewListener *m_listener;
    int m_state;
    CHBDmsViewListeners m_listeners;
    CHBDmsViewTable *m_table;
    int m_pending;
    CHBDmsStatementInfo m_info;
    int m_value;
    CHBString m_name;
    int m_deferred;
    int m_notify;
    int m_notified;
    int m_rowCount;
    CHBTimer m_timer;
    int m_currentRow;
    CHBVariantList m_current;
    CHBDmsColumnInfo *m_columns;
};

#endif
