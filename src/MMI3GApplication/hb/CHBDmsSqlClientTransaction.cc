/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN16CHBDmsFacadeBaseC2Ev=0x08f6017c _ZN16CHBDmsFacadeBaseD2Ev=0x08f601a0 _ZN12CHBDmsFacadeC2Ev=0x08f61580 _ZN12CHBDmsFacadeD2Ev=0x08f615a4 _ZTV26CHBDmsSqlClientTransaction=0x09930760 _ZN26CHBDmsSqlClientTransactionC1Ev=0x08f61fdc _ZN26CHBDmsSqlClientTransactionD1Ev=0x08f61dd4 _ZN26CHBDmsSqlClientTransactionD0Ev=0x08f61cf4 _ZN26CHBDmsSqlClientTransactionD2Ev=0x08f61ea0 _ZN14CDmsStringListC1Ei=0x0806c468 _ZN14CDmsStringListD1Ev=0x0804d4b0 _ZN19CHBDmsStatementInfoC1ERK14CDmsStringList=0x083162b8 _ZN19CHBDmsStatementInfoC1Ev=0x083162fc _ZN19CHBDmsStatementInfoD1Ev=0x08316220 _ZN24CHBDmsMultiStatementInfoC1ERK14CDmsStringList=0x0831595c _ZN24CHBDmsMultiStatementInfoC1Ev=0x083159a0 _ZN24CHBDmsMultiStatementInfoD1Ev=0x083158cc _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN12CDmsBindingsC1Eii=0x083337b0 _ZN12CDmsBindingsD1Ev=0x08333708 _ZN7CHBListIiEC1Ei=0x080728b0 _ZN7CHBListIiEC1ERKS0_=0x0831b288 _ZN7CHBListIiED1Ev=0x080728e0 _ZN7CHBListIiE7reserveEi=0x0806de0c _ZN7CHBListIiE6appendERKi=0x0806dfe8 _ZNK7CHBListIiEixEi=0x080a0610 _ZN7CHBListIiE6resizeEiRKi=0x0806de7c _ZN7CHBListI21CHBDmsTransactionStepEC1Ei=0x08f61f6c _ZN7CHBListI21CHBDmsTransactionStepED1Ev=0x08f61c90 _ZN7CHBListI21CHBDmsTransactionStepEixEi=0x08f62390 _ZN7CHBListI21CHBDmsTransactionStepE6removeEii=0x08f623c8 _ZN7CHBListI21CHBDmsTransactionStepE6appendERKS0_=0x08f62b14 _ZN21CHBDmsTransactionStepC1ERKS_=0x08f61b3c _ZN21CHBDmsTransactionStepC1ERK24CHBDmsMultiStatementInfoii=0x08f61b68 _ZN21CHBDmsTransactionStepD1Ev=0x08f61b00 _ZN17CDmsUpdateRequestC1ERK9CHBStringiS2_=0x08f630ec _ZN9CDmsWhereC1Ev=0x08328cc4 _ZN10CHBVariantC1Ei=0x08328d00 _ZN10CHBVariantC1Ev=0x08328cc4 _ZN10CHBVariantD1Ev=0x08305d40 _ZN9CDmsWhereC1ERK13CHBVariantMap=0x08328f70 _ZN9CDmsWhereD1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN13CHBVariantMapD1Ev=0x08327464 _ZN9CDmsOrderC1Ev=0x0810f770 _ZN9CDmsOrderD1Ev=0x08111b6c _ZN10CDmsSelectC1ERK9CHBStringRK14CDmsStringListiRK9CDmsWhereRK9CDmsOrderi=0x08318510 _ZN10CDmsSelectD1Ev=0x08318428 _ZN10CDmsUpdateC1ERK9CHBStringRK9CDmsWhereiiS2_=0x08332d28 _ZN10CDmsUpdateD1Ev=0x08332d6c */
#pragma interface
#define CDMSWHERE_MAP
class CHBVariantMap;
#include "CHBDmsStatementInfo.h"
#include "CHBList.h"

class CHBVariantList {
public:
    ~CHBVariantList();

private:
    int m_0[2];
};

class CHBVariantMap {
public:
    ~CHBVariantMap();

private:
    int m_0[2];
};

class CHBVariant {
public:
    CHBVariant();
    CHBVariant(int value);
    ~CHBVariant();
    CHBVariantList toList() const __asm__("FUN_08329394");
    int isList() const { return m_type == 12; }

private:
    char m_type;
    int m_value;
};

class CHBVariantListBuilder {
public:
    CHBVariantListBuilder(int capacity, int increment);
    ~CHBVariantListBuilder();
    CHBVariantListBuilder &add(const CHBVariant &value) __asm__("FUN_0833243c");
    CHBVariantList list() const __asm__("FUN_08334150");

private:
    int m_0[4];
};

class CHBVariantTable {
public:
    int count() const __asm__("FUN_0831c4e0");
};

class CHBVariantTablePtr {
public:
    CHBVariantTable *operator->() const __asm__("FUN_08332658");
    bool isNull() const { return m_table == 0; }

private:
    CHBVariantTable *m_table;
};

class CDmsBindings {
public:
    CDmsBindings(int capacity, int increment);
    ~CDmsBindings();
    CHBVariantMap map() const __asm__("FUN_08333690");
    int count() const __asm__("FUN_08f62170");
    int addRow(const CHBVariantList &row) __asm__("FUN_08f62e54");

private:
    int m_0[3];
    CHBVariantTablePtr m_table;
};

class CDmsUpdateRequest {
public:
    CDmsUpdateRequest(const CHBString &query, int kind, const CHBString &filter);

    CDmsBindings m_bindings;
    CHBString m_query;
    int m_kind;
    CHBString m_filter;
};

class CHBDmsStatus {
public:
    CHBDmsStatus() : m_code(0) {}
    CHBDmsStatus(const CHBDmsStatus &status) : m_code(status.m_code) {}
    CHBDmsStatus &operator=(const CHBDmsStatus &status)
    {
        m_code = status.m_code;
        return *this;
    }
    bool isOk() const { return m_code == 0; }

private:
    int m_code;
};

class CHBDmsStatusPtr {
public:
    CHBDmsStatusPtr() {}
    CHBDmsStatusPtr(const CHBDmsStatusPtr &p) : m_p(p.m_p) {}
    CHBDmsStatus status() const __asm__("FUN_0833260c");

private:
    int m_p;
};

struct CHBDmsEvent;

class CHBDmsFacadeBase {
public:
    CHBDmsFacadeBase();
    virtual ~CHBDmsFacadeBase();
    virtual void processEvent(const CHBDmsEvent *event) __asm__("FUN_08f626e8");

private:
    int m_4[3];
};

class CHBDmsFacade {
public:
    CHBDmsFacade();
    virtual ~CHBDmsFacade();
};

class CHBDmsTransactionListener {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void onResult(CHBDmsStatus status, const CHBVariant &value);
    virtual void onTransactionResult(CHBDmsStatus status, const CHBVariant &value, CHBDmsFacade *transaction);
    virtual void onResults(CHBDmsStatus status, const CHBList<int> &values);
    virtual void onTransactionResults(CHBDmsStatus status, const CHBList<int> &values, CHBDmsFacade *transaction);
};

class CHBDmsClient {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void removeTransaction(CHBDmsFacade *transaction);
    virtual void release(int a, int b);
};

CHBDmsClient *hbDmsFindClient(const CHBString &name) __asm__("FUN_08f5ba48");

enum {
    DMS_EVENT_RESULTS = 0x80000001,
    DMS_EVENT_RESULT = 0x80000003,
    DMS_EVENT_REPLY = 512
};

class CHBDmsSqlClientTransaction;

class CHBDmsSqlViewProxy {
public:
    int state() const { return m_state; }
    const CHBDmsStatusPtr &result() const { return m_result; }
    const int &value() const { return m_value; }
    const int &rowCount() const { return m_rowCount; }
    const CHBList<int> &values() const { return m_values; }
    void removeListener(CHBDmsSqlClientTransaction *listener) __asm__("FUN_08f5f26c");
    int select(CHBDmsSqlClientTransaction *listener, CHBDmsStatementInfo &info, int *flags) __asm__("FUN_08f5f350");
    int update(CHBDmsSqlClientTransaction *listener, CHBDmsMultiStatementInfo &info, int *flags)
        __asm__("FUN_08f5f440");
    int selectAll(CHBDmsSqlClientTransaction *listener, CHBDmsStatementInfo &info, int *flags)
        __asm__("FUN_08f5f670");
    int updateAll(CHBDmsSqlClientTransaction *listener, CHBDmsMultiStatementInfo &info, int *flags)
        __asm__("FUN_08f5f6e8");
    int commit(CHBDmsSqlClientTransaction *listener, const CHBDmsMultiStatementInfo &info) __asm__("FUN_08f5f7b8");
    int commitAll(CHBDmsSqlClientTransaction *listener, const CHBDmsMultiStatementInfo &info)
        __asm__("FUN_08f5f81c");
    int rollback(CHBDmsSqlClientTransaction *listener) __asm__("FUN_08f5f880");
    int execute(CHBDmsSqlClientTransaction *listener, const CHBDmsMultiStatementInfo &info) __asm__("FUN_08f5f8c8");
    int executeAll(CHBDmsSqlClientTransaction *listener, const CHBDmsMultiStatementInfo &info)
        __asm__("FUN_08f5f92c");

private:
    int m_0[30];
    int m_state;
    int m_7c[2];
    CHBDmsStatusPtr m_result;
    int m_value;
    int m_rowCount;
    int m_90[22];
    CHBList<int> m_values;
};

CHBDmsSqlViewProxy *hbDmsSqlViewProxy(const char *name) __asm__("FUN_08f5f1cc");
void hbDmsReleaseSqlViewProxy(const char *name) __asm__("FUN_08f5f1f8");
extern const char sourceFileDmsSqlClientTransaction[] __asm__("s_09930978");

enum { STEP_COMMIT = 1, STEP_ROLLBACK = 2, STEP_EXECUTE = 3 };

struct CHBDmsTransactionStep {
    CHBDmsTransactionStep();
    CHBDmsTransactionStep(const CHBDmsMultiStatementInfo &info, int kind, int all);
    CHBDmsTransactionStep(const CHBDmsTransactionStep &step);
    ~CHBDmsTransactionStep();

    CHBDmsMultiStatementInfo m_info;
    int m_kind;
    int m_all;
};

template <> CHBList<int>::CHBList(int capacity);
template <> CHBList<int>::CHBList(const CHBList<int> &other);
template <> CHBList<int>::~CHBList();
template <> void CHBList<int>::reserve(int n);
template <> void CHBList<int>::append(const int &value);
template <> void CHBList<int>::resize(int n, const int &fill);
template <> const int &CHBList<int>::operator[](int i) const;
template <> CHBList<CHBDmsTransactionStep>::CHBList(int capacity);
template <> CHBList<CHBDmsTransactionStep>::~CHBList();
template <> CHBDmsTransactionStep &CHBList<CHBDmsTransactionStep>::operator[](int i);
template <> void CHBList<CHBDmsTransactionStep>::remove(int first, int last);
template <> void CHBList<CHBDmsTransactionStep>::append(const CHBDmsTransactionStep &value);

struct CHBDmsEvent {
    int m_0[6];
    int m_type;
    int m_id;
};

class CHBDmsSqlClientTransaction : public CHBDmsFacadeBase, public CHBDmsFacade {
public:
    CHBDmsSqlClientTransaction();
    virtual ~CHBDmsSqlClientTransaction();
    virtual void processEvent(const CHBDmsEvent *event) __asm__("FUN_08f626e8");
    virtual CHBDmsFacade *queryInterface(const void *id) __asm__("FUN_08f616d8");
    virtual int bindNamed(const CHBVariant &value) __asm__("FUN_08f62e24");
    virtual void update(const CHBString &query, int kind, const CHBVariant *condition) __asm__("FUN_08f61774");
    virtual void select(const CHBString &query, int kind, const CDmsStringList &columns) __asm__("FUN_08f61bf8");
    virtual void setQuery(const CHBString &query, int kind, const CHBString &filter) __asm__("FUN_08f61978");
    virtual void bind(const CHBVariant &value) __asm__("FUN_08f62eac");
    virtual void addUpdate() __asm__("FUN_08f622a4");
    virtual void execute() __asm__("FUN_08f61844");
    virtual void reset() __asm__("FUN_08f61908");
    virtual int isFinished() __asm__("FUN_08f61b24");
    virtual CDmsUpdateRequest *createUpdate(const CHBString &query, int kind, const CHBString &filter)
        __asm__("FUN_08f619c0");
    virtual void addUpdate(CDmsUpdateRequest *request) __asm__("FUN_08f621b0");
    virtual void setAll(int all) __asm__("FUN_08f61a14");
    virtual int rowCount() __asm__("FUN_08f61a34");
    virtual int begin() __asm__("FUN_08f61aa4");
    virtual int beginNotify(int notifySteps) __asm__("FUN_08f61a54");
    virtual int commit() __asm__("FUN_08f62d0c");
    virtual int rollback() __asm__("FUN_08f62c58");
    virtual int executeStep() __asm__("FUN_08f62b3c");
    void init(CHBDmsTransactionListener *listener, const CHBString &name, int flags) __asm__("FUN_08f61610");
    void release() __asm__("FUN_08f616f8");

private:
    int isReady() const __asm__("FUN_08f61a70");
    void nextStep() __asm__("FUN_08f62440");
    void stepDone(const CHBDmsStatus &status, const CHBVariant &value, const CHBList<int> &values, int isList)
        __asm__("FUN_08f62548");
    void resetStatements()
    {
        CHBDmsStatementInfo select;
        m_select = select;
        CHBDmsMultiStatementInfo update;
        m_update = update;
    }

    volatile unsigned m_refs;
    int m_eventType;
    int m_eventId;
    CHBDmsSqlViewProxy *m_proxy;
    CHBDmsStatementInfo m_select;
    CHBDmsMultiStatementInfo m_update;
    CHBDmsTransactionListener *m_listener;
    CHBString m_name;
    CDmsBindings m_bindings;
    CHBString m_query;
    int m_kind;
    CHBString m_filter;
    int m_all;
    int m_rowCount;
    int m_closing;
    int m_lastRowCount;
    CHBDmsStatus m_status;
    CHBList<int> m_values;
    int m_pending;
    int m_notifySteps;
    int m_inTransaction;
    int m_finished;
    int m_flags;
    CHBList<CHBDmsTransactionStep> m_steps;
};

int CDmsBindings::count() const
{
    if (m_table.isNull())
        return 0;
    return m_table->count();
}

CHBDmsSqlClientTransaction::CHBDmsSqlClientTransaction()
    : m_refs(0), m_eventType(0), m_eventId(-1), m_proxy(0), m_select(CDmsStringList(10)),
      m_update(CDmsStringList(10)), m_listener(0), m_bindings(256, 256), m_kind(0), m_all(0), m_rowCount(-1), m_closing(0), m_lastRowCount(0),
      m_values(0), m_pending(0), m_notifySteps(1), m_inTransaction(0), m_finished(0), m_flags(1), m_steps(0)
{
}

CHBDmsSqlClientTransaction::~CHBDmsSqlClientTransaction()
{
    if (m_proxy == 0) {
        hbAssertFailed(85, sourceFileDmsSqlClientTransaction);
    } else {
        m_proxy->removeListener(this);
        m_proxy = 0;
        hbDmsReleaseSqlViewProxy(m_name.c_str());
    }
}

void CHBDmsSqlClientTransaction::init(CHBDmsTransactionListener *listener, const CHBString &name, int flags)
{
    m_listener = listener;
    m_name = name;
    m_flags = flags;
    m_inTransaction = 0;
    m_proxy = hbDmsSqlViewProxy(m_name.c_str());
    if (m_proxy == 0)
        hbAssertFailed(75, sourceFileDmsSqlClientTransaction);
    resetStatements();
}

void CHBDmsSqlClientTransaction::release()
{
    bool alive = atomic_sub_value(&m_refs, 1) != 1;
    if (!alive) {
        CHBDmsClient *client = hbDmsFindClient(m_name);
        client->removeTransaction(this);
        client->release(0, 0);
        delete this;
    }
}

void CHBDmsSqlClientTransaction::update(const CHBString &query, int kind, const CHBVariant *condition)
{
    if (condition)
        m_update.add(CDmsUpdate(query, *(const CDmsWhere *)condition, kind, 0, CHBString()));
    else
        m_update.add(CDmsUpdate(query, CDmsWhere(), kind, 0, CHBString()));
}

void CHBDmsSqlClientTransaction::select(const CHBString &query, int kind, const CDmsStringList &columns)
{
    m_select.add(CDmsSelect(query, columns, kind, CDmsWhere(), CDmsOrder(), 0));
}

void CHBDmsSqlClientTransaction::execute()
{
    if (m_proxy) {
        if (m_select.statement().count() > 0) {
            if (m_all == 0)
                m_proxy->select(this, m_select, &m_flags);
            else
                m_proxy->selectAll(this, m_select, &m_flags);
        } else {
            if (m_all == 0)
                m_proxy->update(this, m_update, &m_flags);
            else
                m_proxy->updateAll(this, m_update, &m_flags);
        }
    }
}

CDmsUpdateRequest *CHBDmsSqlClientTransaction::createUpdate(const CHBString &query, int kind,
                                                            const CHBString &filter)
{
    return new CDmsUpdateRequest(query, kind, filter);
}

int CHBDmsSqlClientTransaction::isReady() const
{
    int ready = 1;
    if (m_proxy == 0)
        ready = 0;
    if (!m_status.isOk())
        ready = 0;
    return ready;
}

void CHBDmsSqlClientTransaction::addUpdate(CDmsUpdateRequest *request)
{
    if (request) {
        int count = request->m_bindings.count();
        if (count)
            m_update.add(CDmsUpdate(request->m_query, CDmsWhere(request->m_bindings.map()), request->m_kind, 0,
                                    request->m_filter));
        else
            m_update.add(CDmsUpdate(request->m_query, CDmsWhere(), request->m_kind, 0, request->m_filter));
    }
}

void CHBDmsSqlClientTransaction::addUpdate()
{
    int count = m_bindings.count();
    if (count)
        m_update.add(CDmsUpdate(m_query, CDmsWhere(m_bindings.map()), m_kind, 0, m_filter));
    else
        m_update.add(CDmsUpdate(m_query, CDmsWhere(), m_kind, 0, m_filter));
}

void CHBDmsSqlClientTransaction::nextStep()
{
    if (m_steps.count() != 0) {
        CHBDmsTransactionStep step(m_steps[0]);
        m_steps.remove(0, 0);
        if (step.m_kind == STEP_EXECUTE) {
            if (!m_status.isOk()) {
                m_pending--;
                nextStep();
            } else if (step.m_all == 0) {
                m_proxy->execute(this, step.m_info);
            } else {
                m_proxy->executeAll(this, step.m_info);
            }
        } else if (step.m_kind == STEP_COMMIT) {
            m_closing = 1;
            if (!m_status.isOk())
                m_proxy->rollback(this);
            else if (step.m_all == 0)
                m_proxy->commit(this, step.m_info);
            else
                m_proxy->commitAll(this, step.m_info);
        } else if (step.m_kind == STEP_ROLLBACK) {
            m_closing = 1;
            m_proxy->rollback(this);
        }
    }
}

void CHBDmsSqlClientTransaction::stepDone(const CHBDmsStatus &status, const CHBVariant &value,
                                          const CHBList<int> &values, int isList)
{
    m_pending--;
    if (m_notifySteps == 0) {
        if (isList && values.count() > 0) {
            m_values.reserve(m_values.count() + values.count() + 1);
            for (int i = 0; i < values.count(); i++)
                m_values.append(values[i]);
        }
        if (!status.isOk())
            m_status = status;
    }
    if (m_steps.count() != 0)
        nextStep();
    if (m_closing == 1 && m_pending == 0)
        m_finished = 1;
    CHBDmsTransactionListener *listener = m_listener;
    if (m_closing == 1 && m_pending == 0 && m_notifySteps == 0) {
        m_rowCount = m_lastRowCount;
        if (isList == 0) {
            listener->onTransactionResult(m_status, value, this);
            listener->onResult(m_status, value);
        } else {
            listener->onTransactionResults(m_status, m_values, this);
            listener->onResults(m_status, m_values);
            m_values.resize(0, 0);
        }
    } else if (m_notifySteps == 1) {
        if (isList == 0) {
            listener->onTransactionResult(status, value, this);
            listener->onResult(status, value);
        } else {
            listener->onTransactionResults(status, values, this);
            listener->onResults(status, values);
        }
    }
}

void CHBDmsSqlClientTransaction::processEvent(const CHBDmsEvent *event)
{
    if (m_proxy == 0)
        return;
    m_eventType = event->m_type;
    m_eventId = event->m_id;
    CHBDmsTransactionListener *listener = m_listener;
    int state = m_proxy->state();
    CHBDmsStatusPtr result = m_proxy->result();
    if (m_eventId == DMS_EVENT_RESULT) {
        if (m_eventType == DMS_EVENT_REPLY) {
            if (state == 2) {
                CHBDmsStatementInfo select;
                m_select = select;
                CHBDmsMultiStatementInfo update;
                m_update = update;
                if (m_listener) {
                    CHBDmsStatus status = result.status();
                    CHBVariant value(m_proxy->value());
                    m_rowCount = m_proxy->rowCount();
                    if (m_inTransaction == 1) {
                        CHBList<int> values(0);
                        stepDone(status, value, values, 0);
                    } else {
                        listener->onTransactionResult(status, value, this);
                        listener->onResult(status, value);
                    }
                }
            }
        }
    } else if (m_eventId == DMS_EVENT_RESULTS) {
        if (m_eventType == DMS_EVENT_REPLY) {
            if (state == 2) {
                CHBDmsStatementInfo select;
                m_select = select;
                CHBDmsMultiStatementInfo update;
                m_update = update;
                if (m_listener) {
                    CHBDmsStatus status = result.status();
                    CHBList<int> values(m_proxy->values());
                    m_rowCount = m_proxy->rowCount();
                    if (m_inTransaction == 1) {
                        CHBVariant value;
                        stepDone(status, value, values, 1);
                    } else {
                        listener->onTransactionResults(status, values, this);
                        listener->onResults(status, values);
                    }
                }
            }
        }
    }
}

int CHBDmsSqlClientTransaction::executeStep()
{
    int ready = isReady();
    if (ready) {
        m_pending++;
        if (m_pending == 1) {
            if (m_all == 0)
                m_proxy->execute(this, m_update);
            else
                m_proxy->executeAll(this, m_update);
        } else if (m_all == 0) {
            m_steps.append(CHBDmsTransactionStep(m_update, STEP_EXECUTE, 0));
        } else {
            m_steps.append(CHBDmsTransactionStep(m_update, STEP_EXECUTE, 1));
        }
        resetStatements();
    }
    return ready;
}

int CHBDmsSqlClientTransaction::rollback()
{
    int ok = 1;
    if (m_proxy == 0)
        ok = 0;
    if (ok) {
        m_pending++;
        if (m_pending > 1) {
            for (int i = m_steps.count() - 1; i > 0; i--)
                m_steps.remove(i, i);
            m_pending = 2;
            m_steps.append(CHBDmsTransactionStep(m_update, STEP_ROLLBACK, 0));
        } else {
            m_closing = 1;
            m_proxy->rollback(this);
        }
    }
    return ok;
}

int CHBDmsSqlClientTransaction::commit()
{
    int ready = isReady();
    if (ready) {
        m_pending++;
        if (m_pending == 1) {
            m_closing = 1;
            if (m_all == 0)
                m_proxy->commit(this, m_update);
            else
                m_proxy->commitAll(this, m_update);
        } else if (m_all == 0) {
            m_steps.append(CHBDmsTransactionStep(m_update, STEP_COMMIT, 0));
        } else {
            m_steps.append(CHBDmsTransactionStep(m_update, STEP_COMMIT, 1));
        }
    }
    return ready;
}

void CHBDmsSqlClientTransaction::bind(const CHBVariant &value)
{
    if (value.isList()) {
        m_bindings.addRow(value.toList());
    } else {
        CHBVariantListBuilder builder(1, 1);
        builder.add(value);
        m_bindings.addRow(builder.list());
    }
}
