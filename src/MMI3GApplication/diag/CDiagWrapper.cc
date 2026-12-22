/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN8CDiagKeyC1Eiiih=0x08fd7190 _ZN15CDiagClientListC1Ev=0x08fd72b0 _ZN15CDiagClientListD1Ev=0x08fd7354 _ZN12CDiagHandlerC1EsPv=0x08fd723e _ZN12CDiagHandlerD1Ev=0x08fd7250 */
#include "CDiagWrapper.h"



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
        m_command = other.m_command;
        m_scope = other.m_scope;
        m_id = other.m_id;
        m_type = other.m_type;
    }
    return *this;
}

int CDiagKey::operator<(const CDiagKey &other) const
{
    if (m_command == other.m_command) {
        if (m_scope == other.m_scope) {
            if (m_id == other.m_id)
                return m_type > other.m_type;
            return m_id > other.m_id;
        }
        return m_scope > other.m_scope;
    }
    return m_command > other.m_command;
}

int CDiagWrapperImpl::sendReply(int command, int scope, int id, int type, int data, int result)
{
    if (m_transport)
        return m_transport->sendReply(command, scope, id, type, data, result);
    return 0;
}

CDiagClient *CDiagWrapperImpl::nextClient(CDiagClientList *clients, int type, int first, int *more)
{
    CDiagClient *client = 0;
    if (!clients) {
        *more = 0;
        return client;
    }
    switch (type) {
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

void CDiagWrapperImpl::setHandler(int id, void *context, short type)
{
    CDiagHandler *handler = 0;
    int index = m_handlers.find(id);
    if (index != -1) {
        handler = m_handlers.at(index).m_handler;
        delete handler;
        handler = 0;
    }
    handler = new CDiagHandler(type, context);
    m_handlers.remove(id);
    m_handlers.insert(id, handler);
}

int CDiagWrapper::receive(int command, int scope, int id, unsigned char type, int data, int size, int isDenied)
{
    return m_impl->receive(command, scope, id, type, data, size, isDenied);
}

int CDiagWrapperImpl::registerClient(int command, int scope, int id, unsigned char type, CDiagClient *client, int unique)
{
    int isNew = 0;
    if (!client)
        return 0;
    CDiagKey key(command, scope, id, type);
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

int CDiagWrapper::notify(int command, int scope, int id, short type)
{
    return m_impl->notify(command, scope, id, type);
}

int CDiagWrapperImpl::unregisterClient(int command, int scope, int id, int data, CDiagClient *client, int keep, int confirm)
{
    CDiagKey key(command, scope, id, DIAG_SUBSCRIBE);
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
    if (confirm && !registerClient(command, scope, id, DIAG_UNSUBSCRIBE, client, 1))
        return 0;
    if (m_transport)
        m_transport->sendRequest(DIAG_UNSUBSCRIBE, command, scope, (short)id, data, -2);
    return 1;
}
