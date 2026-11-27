/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CHBDmsStatementInfoC1Ev=0x083162fc _ZN19CHBDmsStatementInfoD1Ev=0x08316220 _ZN24CHBDmsMultiStatementInfoC1Ev=0x083159a0 _ZN24CHBDmsMultiStatementInfoD1Ev=0x083158cc _ZN10CDmsSelectC1ERK9CHBStringRK14CDmsStringListiRK9CDmsWhereRK9CDmsOrderi=0x08318510 _ZN10CDmsSelectD1Ev=0x08318428 _ZN10CDmsUpdateC1ERK9CHBStringRK9CDmsWhereiiS2_=0x08332d28 _ZN10CDmsUpdateD1Ev=0x08332d6c _ZN13CDmsStatementC1ERKS_=0x08309d88 _ZN13CDmsStatementC1Ev=0x08309a08 _ZN13CDmsStatementD1Ev=0x083078fc _ZN14CDmsStringListC1Ei=0x0806c468 _ZN14CDmsStringListD1Ev=0x0804d4b0 _ZN18CDmsMultiStatementC1ERKS_=0x0830a830 _ZN18CDmsMultiStatementC1Ev=0x08309adc _ZN18CDmsMultiStatementD1Ev=0x083079ac _ZN19CHBDmsStatementInfoC1ERK14CDmsStringList13CDmsStatementiiii=0x08316238 _ZN24CHBDmsMultiStatementInfoC1ERK14CDmsStringList18CDmsMultiStatementiii=0x083158e4 _ZN9CDmsOrderC1Ev=0x0810f770 _ZN9CDmsOrderD1Ev=0x08111b6c _ZN9CDmsWhereC1Ev=0x08328cc4 _ZN9CDmsWhereD1Ev=0x08305d40 _ZN9CHBStringD1Ev=0x08077774 _ZN10CHBAddressD1Ev=0x0806b194 _ZN25CHBDmsUpdateTablesRequestC1ERK10CHBAddressi=0x0832e4b0 _Znwj=0x0807e738 _ZN19CHBDmsSqlClientViewC1Ev=0x08f5deb0 */
#include "CHBDmsStatementInfo.h"

CHBDmsMultiStatementInfo &CHBDmsMultiStatementInfo::operator=(const CHBDmsMultiStatementInfo &info)
{
    if (&info != this)
        assign(info);
    return *this;
}

CHBDmsStatementInfo &CHBDmsStatementInfo::operator=(const CHBDmsStatementInfo &info)
{
    if (&info != this)
        assign(info);
    return *this;
}

class CHBDmsSqlViewInterface {
public:
    virtual void vf0_ViewInterface();
    virtual void vf1_ViewInterface();
    virtual void vf2_ViewInterface();
    virtual void attach();
};

class CHBDmsSqlViewBase {
public:
    virtual void vf0_ViewBase();

private:
    int m_4[3];
};

class CHBDmsSqlClientView;

class CHBDmsSqlViewQueue {
public:
    void add(const int &view, CHBDmsSqlClientView *client) __asm__("FUN_08f5d400");
    void process(CHBDmsSqlClientView *client) __asm__("FUN_08f5d0a8");
};

class CHBDmsSqlViewProxy {
public:
    int select(CHBDmsSqlClientView *client, CHBDmsStatementInfo &info) __asm__("FUN_08f5f594");
};

CHBDmsSqlViewProxy *hbDmsSqlViewProxy(const char *name) __asm__("FUN_08f5f1cc");
extern const char dmsSqlClientViewFile[] __asm__("s_09930570");

class CHBDmsViewTimer {
public:
    void start(int ms, int once) __asm__("FUN_08094afc");

private:
    int m_0[4];
};

class CHBDmsSqlClientView : public CHBDmsSqlViewBase, public CHBDmsSqlViewInterface {
public:
    CHBDmsSqlClientView();
    void init(void *listener, CHBDmsSqlViewQueue *queue, CHBDmsStatementInfo &info, const CHBString &name)
        __asm__("FUN_08f5df10");

private:
    void execute()
    {
        m_state = 2;
        if (m_deferred) {
            m_timer.start(10, 1);
        } else {
            m_pending = 1;
            if (m_proxy) {
                if (m_notify && m_info.tableCount() > 0) {
                    m_info.setNotify(1);
                    m_proxy->select(this, m_info);
                    m_notified = 1;
                } else {
                    m_proxy->select(this, m_info);
                }
            }
        }
    }

    char m_14[48 - 20];
    CHBDmsSqlViewProxy *m_proxy;
    char m_34[88 - 52];
    int m_requests;
    void *m_listener;
    int m_state;
    char m_64[116 - 100];
    CHBDmsSqlViewQueue *m_queue;
    int m_pending;
    CHBDmsStatementInfo m_info;
    int m_80;
    CHBString m_name;
    int m_deferred;
    int m_notify;
    int m_notified;
    int m_94;
    CHBDmsViewTimer m_timer;
    char m_a8[184 - 168];
};

class CHBAddress {
public:
    ~CHBAddress();

private:
    char m_0[16];
};

struct CHBDmsUpdateTablesArgs {
    int m_0[4];
    CDmsStringList m_tables;
    int m_kind;
    CHBDmsMultiStatementInfo m_info;
};

struct CHBDmsUpdateTablesRequest {
    CHBDmsUpdateTablesRequest(const CHBAddress &sender, int id);

    char m_pad0[56];
    CHBDmsUpdateTablesArgs m_args;
    char m_pad60[128 - 96];
};

class CHBDmsSqlProxy {
public:
    void updateTables(const CDmsStringList &tables, const int &kind, CHBDmsMultiStatementInfo &info)
        __asm__("FUN_08f5ff20");

private:
    CHBDmsUpdateTablesRequest *createRequest(int id) __asm__("FUN_08f5f284");
    void send(CHBDmsUpdateTablesRequest *request) __asm__("FUN_08093164");
    CHBAddress address() const __asm__("FUN_0809313c");
};

CHBDmsUpdateTablesRequest *CHBDmsSqlProxy::createRequest(int id)
{
    CHBAddress sender = address();
    return new CHBDmsUpdateTablesRequest(sender, id);
}

void CHBDmsSqlProxy::updateTables(const CDmsStringList &tables, const int &kind, CHBDmsMultiStatementInfo &info)
{
    CHBDmsUpdateTablesRequest *request = createRequest(17);
    CHBDmsUpdateTablesArgs *args = &request->m_args;
    args->m_tables = tables;
    args->m_kind = kind;
    args->m_info = info;
    send(request);
}

class CHBDmsSqlViewList {
public:
    void append(CHBDmsSqlViewBase *const &view) __asm__("FUN_0805f580");
};

CHBDmsSqlClientView *allocClientView() __asm__("FUN_08f5dee0");
CHBDmsSqlClientView *createClientView(void *listener, void *queue, CHBDmsStatementInfo &info, void *owner)
    __asm__("FUN_08f5e0e8");

CHBDmsSqlClientView *allocClientView()
{
    return new CHBDmsSqlClientView;
}

void CHBDmsSqlClientView::init(void *listener, CHBDmsSqlViewQueue *queue, CHBDmsStatementInfo &info,
                               const CHBString &name)
{
    m_queue = queue;
    m_listener = listener;
    m_info = info;
    m_name = name;
    m_proxy = hbDmsSqlViewProxy(m_name.c_str());
    if (m_proxy == 0)
        hbAssertFailed(129, dmsSqlClientViewFile);
    CDmsStatement statement(info.statement());
    unsigned flags = statement[0].flags();
    if ((flags >> 4) & 1)
        m_deferred = 1;
    if ((flags >> 6) & 1)
        m_notify = 1;
    m_requests++;
    if (info.view() != 0) {
        if (m_queue)
            m_queue->add(info.view(), this);
        if (info.view() == 0)
            execute();
    } else if (m_proxy) {
        execute();
    }
    if (m_queue)
        m_queue->process(this);
}

CHBDmsSqlClientView *createClientView(void *listener, void *queue, CHBDmsStatementInfo &info, void *owner)
{
    CHBDmsSqlClientView *view = allocClientView();
    view->init(listener, (CHBDmsSqlViewQueue *)queue, info, *(const CHBString *)owner);
    return view;
}

class CHBDmsSqlClientFacade {
public:
    void *selectQuery(void *listener, const CHBString &query, int a, int b, const CDmsStringList &deps, int c,
                      const CDmsSelectOptions *options, int e) __asm__("FUN_08f5c440");
    void updateTables(const CDmsStringList &tables, const int &kind, const CHBString &filter, int a,
                      const CDmsCondition *condition) __asm__("FUN_08f5c35c");

private:
    void buildSelect(CHBDmsStatementInfo &info, const CHBString &query, const CDmsStringList *deps, int c,
                     const CDmsSelectOptions *options, int a, int b, int e) __asm__("FUN_08f5c0ac");
    void buildUpdate(CHBDmsMultiStatementInfo &info, const CHBString &filter, const CDmsStringList *deps, int a,
                     const CDmsCondition *condition, int y, int z, int w) __asm__("FUN_08f5c218");
    CHBDmsSqlClientView *createView(void *listener, CHBDmsStatementInfo &info) __asm__("FUN_08f5c3e0");

    char m_pad0[28];
    CHBDmsSqlProxy *m_proxy;
    char m_pad20[180 - 32];
    int m_lastError;
};

CHBDmsSqlClientView *CHBDmsSqlClientFacade::createView(void *listener, CHBDmsStatementInfo &info)
{
    m_lastError = -1;
    CHBDmsSqlClientView *view = createClientView(listener, m_pad0 + 108, info, m_pad0 + 68);
    ((CHBDmsSqlViewList *)(m_pad0 + 48))->append(view);
    view->attach();
    return view;
}

void CHBDmsSqlClientFacade::buildSelect(CHBDmsStatementInfo &info, const CHBString &query,
                                        const CDmsStringList *deps, int c, const CDmsSelectOptions *options, int a,
                                        int b, int e)
{
    CDmsStringList columns(3);
    CDmsWhere where;
    CDmsOrder order;
    if (options)
        options->get(columns, where, order);
    CDmsStringList tables(3);
    if (deps)
        tables = *deps;
    CDmsSelect select(query, columns, c, where, order, 0);
    CDmsStatement statement;
    statement.set(select);
    CHBDmsStatementInfo result(tables, statement, a, b, e, 0);
    info = result;
}

void CHBDmsSqlClientFacade::buildUpdate(CHBDmsMultiStatementInfo &info, const CHBString &filter,
                                        const CDmsStringList *deps, int a, const CDmsCondition *condition, int y,
                                        int z, int w)
{
    CDmsWhere where;
    if (condition)
        where.set(condition);
    CDmsStringList tables(3);
    if (deps)
        tables = *deps;
    CDmsUpdate update(filter, where, a, 0, CHBString());
    CDmsMultiStatement statement;
    statement.set(update);
    CHBDmsMultiStatementInfo result(tables, statement, y, z, w);
    info = result;
}

void *CHBDmsSqlClientFacade::selectQuery(void *listener, const CHBString &query, int a, int b,
                                         const CDmsStringList &deps, int c, const CDmsSelectOptions *options, int e)
{
    m_lastError = -1;
    CHBDmsStatementInfo info;
    buildSelect(info, query, &deps, c, options, a, b, e);
    CHBDmsSqlClientView *view = createView(listener, info);
    return static_cast<CHBDmsSqlViewInterface *>(view);
}

void CHBDmsSqlClientFacade::updateTables(const CDmsStringList &tables, const int &kind, const CHBString &filter,
                                         int a, const CDmsCondition *condition)
{
    if (m_proxy == 0)
        return;
    m_lastError = -1;
    CHBDmsMultiStatementInfo info;
    buildUpdate(info, filter, 0, a, condition, 0, -1, -1);
    m_proxy->updateTables(tables, kind, info);
}
