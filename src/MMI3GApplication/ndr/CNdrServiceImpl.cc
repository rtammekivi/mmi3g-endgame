/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CNdrMessageC1Ev=0x08f514c0 _ZN11CNdrMessageD1Ev=0x08f51538 _ZN11CNdrMessageC1ERKS_=0x08f51850 _ZTV11CNdrMessage=0x0992e528 _ZN15CNdrServiceImplC1Ev=0x085417d0 _ZN15CNdrServiceImplD1Ev=0x08541aac _ZN15CNdrServiceImplD0Ev=0x08541a20 _ZTV15CNdrServiceImpl=0x095546e4 _ZN15CNdrServiceStubC2Ev=0x085426bc _ZN15CNdrServiceStubD2Ev=0x085426e8 _ZN21CNdrServiceClientListC1Ev=0x085417b0 _ZN21CNdrServiceClientListD1Ev=0x0805f374 _ZN17CNdrServiceClientC1ERK9CHBString=0x08541764 */
#include "CHBTrace.h"
#include "CNdrServiceImpl.h"

extern const CHBTraceInfo traceCreate __asm__("d_09cdfde8");
extern const CHBTraceInfo traceSetNotification __asm__("d_09cdfddc");
extern const CHBTraceInfo traceRemoveNotification __asm__("d_09cdfdd0");
extern const char s_removeNotification[] __asm__("s_095547dc");
extern const char s_removedClient[] __asm__("s_09554808");
extern const char s_setNotificationFailed[] __asm__("s_09554820");

CNdrServiceImpl::CNdrServiceImpl()
{
    m_channel = createNdrChannel();
    CHBTrace trace(&traceCreate);
    connect();
    registerInstance();
}

CNdrServiceImpl::~CNdrServiceImpl()
{
    m_channel->close();
    destroyNdrChannel(m_channel);
    for (int i = m_serviceClients.count(); i-- > 0;)
        delete m_serviceClients.client(i);
}

CNdrServiceClient *CNdrServiceImpl::findServiceClient(const CHBString &name)
{
    int count = m_serviceClients.count();
    for (int i = 0; i < count; i++) {
        CNdrServiceClient *client = m_serviceClients.at(i);
        if (client && name == client->name())
            return client;
    }
    return 0;
}

void CNdrServiceImpl::dispatch(const CNdrMessage &message)
{
    int count = m_serviceClients.count();
    for (int i = 0; i < count; i++) {
        CNdrServiceClient *client = m_serviceClients.at(i);
        if (client && client->findNotification(message.id()) >= 0)
            client->sendMessage(message);
    }
}

void CNdrServiceImpl::restoreNotifications()
{
    CNdrMessage request;
    CNdrMessage reply;
    request.setType(NDR_REQUEST_NOTIFICATION);
    int clientCount = m_serviceClients.count();
    for (int i = 0; i < clientCount; i++) {
        CNdrServiceClient *client = m_serviceClients.at(i);
        if (client) {
            int count = client->notificationCount();
            for (int j = 0; j < count; j++) {
                request.setId(client->notificationAt(j));
                reply = m_channel->request(request);
            }
        }
    }
}

void CNdrServiceImpl::requestRemoveNotification(const int &id, const CHBString &name)
{
    CHBTrace trace(&traceRemoveNotification);
    CNdrMessage request;
    request.setId(id);
    request.setType(NDR_REMOVE_NOTIFICATION);
    trace.info(s_removeNotification, id, name.c_str());
    CNdrServiceClient *client = findServiceClient(name);
    if (client) {
        client->removeNotification(id);
        int used = 0;
        int count = m_serviceClients.count();
        for (int i = 0; i < count; i++) {
            CNdrServiceClient *other = m_serviceClients.at(i);
            if (other && other->findNotification(id) >= 0) {
                used = 1;
                break;
            }
        }
        if (!used)
            m_channel->request(request);
        if (client->notificationCount() == 0) {
            trace.info(s_removedClient, client->name().c_str());
            m_serviceClients.remove(client);
            delete client;
        }
    }
}

void CNdrServiceImpl::requestSetNotification(const int &id, const CHBString &name)
{
    CHBTrace trace(&traceSetNotification);
    CNdrMessage request;
    request.setId(id);
    request.setType(NDR_REQUEST_NOTIFICATION);
    CNdrMessage reply = m_channel->request(request);
    if (reply.type() == NDR_NOTIFICATION_ACCEPTED) {
        CNdrServiceClient *client = findServiceClient(name);
        if (client == 0) {
            client = new CNdrServiceClient(name);
            m_serviceClients.append(client);
        }
        if (client) {
            client->addNotification(id);
            request.setType(NDR_ADD_NOTIFICATION);
            reply = m_channel->request(request);
            if (reply.type() == NDR_ACKNOWLEDGE)
                reply.setType(NDR_STATUS);
            client->sendMessage(reply);
        }
    } else {
        trace.error(s_setNotificationFailed, reply.id(), reply.type());
    }
}
