/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN8CDiagKeyC1Eiiih=0x08fd7190 _ZN15CDiagClientListC1Ev=0x08fd72b0 _ZN15CDiagClientListD1Ev=0x08fd7354 _ZN12CDiagHandlerC1EsPv=0x08fd723e _ZN12CDiagHandlerD1Ev=0x08fd7250 _ZN15CDiagClientListC1ERKS_=0x08fd7400 */
#include "CDiagWrapper.h"

extern const char sReceiveBegin[] __asm__("s_0996fa94");
extern const char sReceiveEnd[] __asm__("s_0996fab4");

enum {
    DIAG_NOTIFY = 6,
    DIAG_SUBSCRIBE = 10,
    DIAG_UNSUBSCRIBE = 11,
    DIAG_DENIED = 27,
    NO_CLIENTS = 0xffff
};

CDiagKey &CDiagKey::operator=(const CDiagKey &other)
{
    if (this != &other) {
        m_scope = other.m_scope;
        m_id = other.m_id;
        m_index = other.m_index;
        m_operation = other.m_operation;
    }
    return *this;
}

int CDiagKey::operator<(const CDiagKey &other) const
{
    if (m_scope == other.m_scope) {
        if (m_id == other.m_id) {
            if (m_index == other.m_index)
                return m_operation > other.m_operation;
            return m_index > other.m_index;
        }
        return m_id > other.m_id;
    }
    return m_scope > other.m_scope;
}

int CDiagWrapperImpl::sendReply(int operation, int scope, int id, int subIndex, CDiagParameters *parameters,
                                CDiagParameters *&result)
{
    if (m_transport)
        return m_transport->sendReply(operation, scope, id, subIndex, parameters, result);
    return 0;
}

CDiagClient *CDiagWrapperImpl::nextClient(CDiagClientList *clients, int operation, int first, int *more)
{
    CDiagClient *client = 0;
    if (!clients) {
        *more = 0;
        return client;
    }
    switch (operation) {
    case DIAG_SUBSCRIBE:
        if (first)
            m_next = 0;
        client = clients->at(m_next);
        m_next++;
        if (clients->count() <= m_next)
            *more = 0;
        else
            *more = 1;
        break;
    case DIAG_NOTIFY:
        if (clients->count()) {
            client = clients->at(0);
            clients->remove(0, 0);
        }
        *more = 0;
        break;
    default:
        if (clients->count()) {
            client = clients->at(0);
            clients->remove(0, 0);
            *more = 1;
        } else
            *more = 0;
        break;
    }
    return client;
}

void CDiagWrapperImpl::setHandler(int id, void *context, short operation)
{
    CDiagHandler *handler = 0;
    int index = m_handlers.find(id);
    if (index != -1) {
        handler = m_handlers.at(index).m_handler;
        delete handler;
        handler = 0;
    }
    handler = new CDiagHandler(operation, context);
    m_handlers.remove(id);
    m_handlers.insert(id, handler);
}

int CDiagWrapper::receive(int scope, int id, int subIndex, unsigned char operation, CDiagParameters *parameters,
                          int unused, int isDenied)
{
    return m_impl->receive(scope, id, subIndex, operation, parameters, unused, isDenied);
}

int CDiagWrapperImpl::receive(int scope, int id, int subIndex, unsigned char operation, CDiagParameters *parameters, int, int isDenied)
{
    CDiagKey key(scope, id, subIndex, operation);
    diagLog(sReceiveBegin);
    unsigned short index = m_clients.find(key);
    if (index == NO_CLIENTS)
        return 0;
    if (m_clients.at(index).m_clients) {
        CDiagClientList *registered = m_clients.at(index).m_clients;
        CDiagClientList clients(*registered);
        if (operation != DIAG_SUBSCRIBE) {
            delete registered;
            m_clients.remove(index);
        }
        if (isDenied == 1)
            operation = DIAG_DENIED;
        int more;
        CDiagClient *client = nextClient(&clients, operation, 1, &more);
        for (;;) {
            if (client)
                client->onRequest(scope, id, parameters, operation);
            if (more != 1)
                break;
            client = nextClient(&clients, operation, 0, &more);
        }
    }
    diagLog(sReceiveEnd);
    return 1;
}

int CDiagWrapperImpl::registerClient(int scope, int id, int subIndex, unsigned char operation, CDiagClient *client,
                                     int unique)
{
    int isNew = 0;
    if (!client)
        return 0;
    CDiagKey key(scope, id, subIndex, operation);
    unsigned short index = m_clients.find(key);
    CDiagClientList *clients;
    if (index != NO_CLIENTS) {
        clients = m_clients.at(index).m_clients;
        if (unique) {
            for (unsigned short i = 0; i < clients->count(); i++) {
                if (client == clients->at(i))
                    return 0;
            }
        }
    } else {
        clients = new CDiagClientList;
        m_clients.set(key, clients);
        isNew = 1;
    }
    if (clients)
        clients->append(client);
    return isNew;
}

int CDiagWrapper::notify(int scope, int id, int subIndex, short operation)
{
    return m_impl->notify(scope, id, subIndex, operation);
}

int CDiagWrapperImpl::unregisterClient(int scope, int id, int subIndex, CDiagParameters *parameters,
                                       CDiagClient *client, int keep, int confirm)
{
    CDiagKey key(scope, id, subIndex, DIAG_SUBSCRIBE);
    int isLast = 0;
    unsigned short index = m_clients.find(key);
    if (index != NO_CLIENTS) {
        CDiagClientList *clients = m_clients.at(index).m_clients;
        for (unsigned short i = 0; i < clients->count(); i++) {
            if (clients->at(i) == client) {
                clients->remove(i, i);
                if (!clients->count()) {
                    m_clients.remove(index);
                    delete clients;
                    isLast = 1;
                    break;
                }
            }
        }
    }
    if ((keep == 1 || !isLast) != 0)
        return 1;
    if (confirm && !registerClient(scope, id, subIndex, DIAG_UNSUBSCRIBE, client, 1))
        return 0;
    if (m_transport)
        m_transport->sendRequest(DIAG_UNSUBSCRIBE, scope, id, subIndex, parameters, -2);
    return 1;
}
