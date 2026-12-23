/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN9CHBStringD1Ev=0x08077774 _ZN10CHBVariantC1Ei=0x08328d00 _ZN10CHBVariantD1Ev=0x08305d40 _ZN16CHBDmsFacadeBaseD2Ev=0x08f601a0 _ZN24CHBDmsSqlClientInterfaceD2Ev=0x08f5b4cc _ZN20CHBDmsSqlClientViewsD1Ev=0x0805f374 _ZN20CHBDmsSqlClientTableD1Ev=0x08f5cf98 _ZN21CHBDmsPendingRequestsD1Ev=0x08f5b8b8 _ZN20CHBDmsPendingRequestC1EjiP23CHBDmsSqlClientListener=0x08f5b650 _ZN9CDmsWhereC1Ev=0x08328cc4 _ZN9CDmsWhereD1Ev=0x08305d40 _ZN9CDmsOrderC1Ev=0x0810f770 _ZN9CDmsOrderD1Ev=0x08111b6c _ZN10CDmsSelectC1ERK9CHBStringRK14CDmsStringListiRK9CDmsWhereRK9CDmsOrderi=0x08318510 _ZN10CDmsSelectD1Ev=0x08318428 _ZN14CDmsStringListC1Ev=0x080642b0 _ZN14CDmsStringListD1Ev=0x0804d4b0 _ZN13CDmsStatementC1Ev=0x08309a08 _ZN13CDmsStatementC1ERKS_=0x08309d88 _ZN13CDmsStatementD1Ev=0x083078fc _ZN19CHBDmsStatementInfoC1ERK14CDmsStringList13CDmsStatementiiii=0x08316238 _ZN19CHBDmsStatementInfoD1Ev=0x08316220 _ZTV21CHBDmsSqlClientFacade=0x09930230 _ZN21CHBDmsSqlClientFacadeD0Ev=0x08f5bec0 _ZN21CHBDmsSqlClientFacadeD1Ev=0x08f5bfc0 */
#include "CHBDmsSqlClientFacadeTypes.h"

extern const char sourceFileDmsSqlFacade[] __asm__("s_099302cc");

CHBDmsSqlClientFacade::~CHBDmsSqlClientFacade()
{
    if (!m_proxy) {
        hbAssertFailed(70, sourceFileDmsSqlFacade);
    } else {
        m_proxy->removeListener(this);
        m_proxy = 0;
        hbDmsReleaseSqlProxyClient(m_name.c_str());
        for (int i = m_views.count() - 1; i >= 0; i--) {
            m_views[i]->release();
            m_views.remove(i, i);
        }
    }
}

void CHBDmsSqlClientFacade::processEvent(const CHBDmsEvent *event)
{
    m_eventType = event->m_type;
    m_eventId = event->m_id;
    if (m_proxy && m_eventId == (int)DMS_EVENT_RESULT && m_eventType == DMS_EVENT_REPLY) {
        int state = m_proxy->state();
        int result = m_proxy->value();
        if (state == 2) {
            int request = event->m_request;
            int index = m_requests.find(CHBDmsPendingRequest(m_eventId, request, 0));
            if (index >= 0) {
                CHBDmsSqlClientListener *listener = m_requests[index].m_listener;
                m_requests.remove(index, index);
                CHBDmsStatus status = m_proxy->result().status();
                CHBVariant value(result);
                m_lastError = m_proxy->lastError();
                listener->onExecuted(request, status, value);
            }
        }
    }
}

int CHBDmsSqlClientFacade::executeQuery(CHBDmsSqlClientListener *const listener, const CHBString &query,
                                        int count, const CDmsStringList &columns, int flags)
{
    m_lastError = -1;
    CDmsSelect select(query, columns, count, CDmsWhere(), CDmsOrder(), 0);
    CDmsStringList tables;
    CDmsStatement statement;
    statement.set(select);
    CHBDmsStatementInfo info(tables, statement, 0, -1, -1, 0);
    return execute(listener, info, flags);
}

int CHBDmsSqlClientFacade::executeQuery(CHBDmsSqlClientListener *const listener, const CHBString &query,
                                        int count, const CDmsStringList &columns)
{
    m_lastError = -1;
    CDmsSelect select(query, columns, count, CDmsWhere(), CDmsOrder(), 0);
    CDmsStringList tables;
    CDmsStatement statement;
    statement.set(select);
    CHBDmsStatementInfo info(tables, statement, 0, -1, -1, 0);
    return execute(listener, info);
}

CHBDmsTransactionInterface *CHBDmsSqlClientFacade::createTransaction(CHBDmsSqlClientListener *listener, int flags)
{
    m_lastError = -1;
    CHBDmsTransactionInterface *transaction = createTransactionClient(listener, m_name, flags);
    transaction->addRef();
    return transaction;
}

CHBDmsTransactionInterface *CHBDmsSqlClientFacade::createBatchTransaction(CHBDmsSqlClientListener *listener, int flags)
{
    m_lastError = -1;
    CHBDmsTransactionInterface *transaction = createTransactionClient(listener, m_name, flags);
    transaction->addRef();
    transaction->setAll(1);
    return transaction;
}

CHBDmsTransactionInterface *CHBDmsSqlClientFacade::beginTransaction(CHBDmsSqlClientListener *listener, int flags)
{
    m_lastError = -1;
    if (m_transaction)
        return 0;
    m_transaction = createTransactionClient(listener, m_name, flags);
    m_transaction->addRef();
    if (!m_transaction->begin()) {
        delete m_transaction;
        m_transaction = 0;
    }
    return m_transaction;
}

CHBDmsTransactionInterface *CHBDmsSqlClientFacade::beginTransaction(CHBDmsSqlClientListener *listener, int notifySteps,
                                                                    int flags)
{
    m_lastError = -1;
    if (m_transaction)
        return 0;
    m_transaction = createTransactionClient(listener, m_name, flags);
    m_transaction->addRef();
    if (!m_transaction->beginNotify(notifySteps)) {
        delete m_transaction;
        m_transaction = 0;
    }
    return m_transaction;
}

void CHBDmsSqlClientFacade::removeTransaction(CHBDmsTransactionInterface *transaction)
{
    if (m_transaction == transaction)
        m_transaction = 0;
}

void CHBDmsSqlClientFacade::release(CHBDmsSqlClientListener *listener, int force)
{
    if (listener) {
        int index = m_requests.find(CHBDmsPendingRequest(DMS_EVENT_RESULT, -1, listener));
        if (index >= 0)
            m_requests.remove(index, index);
    }
    m_refs--;
    if (force || m_refs == 0) {
        hbDmsUnregisterClient(this, m_name.c_str());
        delete this;
    }
}

void CHBDmsSqlClientFacade::removeView(CHBDmsSqlClientViewBase *view)
{
    int index = m_views.indexOf(view);
    if (index >= 0)
        m_views.remove(index, index);
}

int CHBDmsSqlClientFacade::execute(CHBDmsSqlClientListener *listener, CHBDmsMultiStatementInfo &info)
{
    if (!m_proxy)
        return -1;
    m_lastError = -1;
    m_request = m_proxy->update(this, info);
    if (listener)
        m_requests.insert(CHBDmsPendingRequest(DMS_EVENT_RESULT, m_request, listener));
    return m_request;
}

int CHBDmsSqlClientFacade::execute(CHBDmsSqlClientListener *listener, CHBDmsStatementInfo &info)
{
    if (!m_proxy)
        return -1;
    m_lastError = -1;
    m_request = m_proxy->select(this, info);
    if (listener)
        m_requests.insert(CHBDmsPendingRequest(DMS_EVENT_RESULT, m_request, listener));
    return m_request;
}

int CHBDmsSqlClientFacade::execute(CHBDmsSqlClientListener *listener, CHBDmsMultiStatementInfo &info, int flags)
{
    if (!m_proxy)
        return -1;
    m_lastError = -1;
    m_request = m_proxy->update(this, info, &flags);
    if (listener)
        m_requests.insert(CHBDmsPendingRequest(DMS_EVENT_RESULT, m_request, listener));
    return m_request;
}

int CHBDmsSqlClientFacade::execute(CHBDmsSqlClientListener *listener, CHBDmsStatementInfo &info, int flags)
{
    if (!m_proxy)
        return -1;
    m_lastError = -1;
    m_request = m_proxy->select(this, info, &flags);
    if (listener)
        m_requests.insert(CHBDmsPendingRequest(DMS_EVENT_RESULT, m_request, listener));
    return m_request;
}

void CHBDmsSqlClientFacade::attach(CHBDmsSqlClientListener *listener, const CHBString &alias, const CHBString &path,
                                   const int mode)
{
    if (m_proxy) {
        m_lastError = -1;
        m_request = m_proxy->attach(this, alias, path, mode);
        if (listener)
            m_requests.insert(CHBDmsPendingRequest(DMS_EVENT_RESULT, m_request, listener));
    }
}

void CHBDmsSqlClientFacade::detach(CHBDmsSqlClientListener *listener, const CHBString &alias)
{
    if (m_proxy) {
        m_lastError = -1;
        m_request = m_proxy->detach(this, alias);
        if (listener)
            m_requests.insert(CHBDmsPendingRequest(DMS_EVENT_RESULT, m_request, listener));
    }
}
