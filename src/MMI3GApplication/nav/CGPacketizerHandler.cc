/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN22CGPacketizerConnectionC1Ethhtht=0x08de13cc _ZN22CGPacketizerConnectionD1Ev=0x08de137c _ZN7CHBListI22CGPacketizerConnectionEixEi=0x08de0704 _ZN7CHBListI22CGPacketizerConnectionE6appendERKS0_=0x08de0c74 _ZN7CHBListIP17CHBMostOutMessageEixEi=0x0805f3e4 _ZN21CHBMOSTServiceAddressC1Eiiii=0x08063ac0 _ZN21CHBMOSTServiceAddressD1Ev=0x08063ade _ZN15CHBQueueAddressC1Eti=0x08073d1c _ZN16CHBThreadAddressC1Eii=0x08072668 */
#include "CGPacketizerHandler.h"

extern const CHBTraceInfo traceEvent __asm__("d_09d0fea8");
extern const CHBTraceInfo traceActions __asm__("d_09d0feb4");
extern const CHBTraceInfo traceLogDevMessage __asm__("d_09d0fe90");
extern const CHBTraceInfo traceExternalMessage __asm__("d_09d0fe9c");
extern const char s_targetFound[] __asm__("s_0985699c");
extern const char s_connectionRequested[] __asm__("s_098569ec");
extern const char s_connectFailed[] __asm__("s_09856a6c");
extern const char s_targetMissing[] __asm__("s_09856ac0");
extern const char s_preConnected[] __asm__("s_09856b28");
extern const char s_flushed[] __asm__("s_09856b60");
extern const char s_denied[] __asm__("s_09856bcc");
extern const char s_busy[] __asm__("s_09856c38");
extern const char s_connectionLost[] __asm__("s_09856c80");
extern const char s_connectionReestablished[] __asm__("s_09856cf4");
extern const char s_createConnection[] __asm__("s_09856d4c");
extern const char s_sendError[] __asm__("s_09856dc0");
extern const char s_openResult[] __asm__("s_09856e10");
extern const char s_openUnexpected[] __asm__("s_09856e7c");
extern const char s_closed[] __asm__("s_09856f18");
extern const char s_openError[] __asm__("s_09856f7c");
extern const char s_backwardConnected[] __asm__("s_09857000");
extern const char s_txFailed[] __asm__("s_0985707c");
extern const char s_backToPreConnected[] __asm__("s_098570e0");
extern const char s_sendToContext[] __asm__("s_0985711c");
extern const char s_connectionNotFound[] __asm__("s_09857140");

enum {
    EVENT_REGISTRY = 0x202,
    REGISTRY_CHANGED = 0xc0000004
};

enum {
    TRANSCTRL_PACKETIZER_CONNECTED = 0x21,
    TRANSCTRL_PACKETIZER_CONNECT_ERROR,
    TRANSCTRL_PACKETIZER_BACKWARD_CONNECTED,
    TRANSCTRL_PACKETIZER_CLOSED,
    TRANSCTRL_PACKETIZER_TX_STATUS_OK,
    TRANSCTRL_PACKETIZER_TX_STATUS_FAILED
};

enum { ANY_CONTEXT = 0x7fff };

int CGPacketizerConnectionList::find(const CGPacketizerConnection &connection) const
{
    int i = -1;
    if (count() > 0) {
        i = count();
        while (--i != -1 && !(m_data[i] == connection))
            ;
    }
    return i;
}

void CGPacketizerHandler::checkForPacketizerActions(int index, const CHBMostOutMessage *message)
{
    CHBTrace trace(&traceActions);
    if (index != -1) {
        CGPacketizerConnection &connection = m_connections[index];
        switch (connection.state()) {
        case CGPacketizerConnection::STATE_DISCONNECTED: {
            int service = m_registry->find(CHBMOSTServiceAddress(0, connection.fblockKey(), connection.deviceId(), 1));
            if (service != -1) {
                connection.setDevID(m_registry->at(service).deviceId());
                trace.info(s_targetFound);
                if (m_netService->connectPacketizer(connection.deviceId(), connection.fblockId(),
                                                    connection.instanceId(), connection.functionId(),
                                                    connection.opType()) == 1) {
                    trace.info(s_connectionRequested);
                    connection.setState(CGPacketizerConnection::STATE_CONNECTION_REQUESTED);
                } else {
                    trace.error(s_connectFailed);
                }
            } else {
                trace.info(s_targetMissing);
            }
            break;
        }
        case CGPacketizerConnection::STATE_PRE_CONNECTED: {
            trace.info(s_preConnected);
            int isSent = 1;
            m_busyCount = 0;
            while (connection.pendingMessages().count() > 0) {
                isSent = 1;
                CHBMostOutMessage *pending = connection.pendingMessages()[0];
                if (pending) {
                    isSent = m_netService->transmit(*pending);
                    if (isSent != 1)
                        break;
                }
                connection.blockFirstMessage();
            }
            if (isSent == 1) {
                trace.info(s_flushed);
                connection.setState(CGPacketizerConnection::STATE_CONNECTED);
            } else {
                trace.info(s_denied);
                connection.setState(CGPacketizerConnection::STATE_CONNECTION_BUSY);
            }
            break;
        }
        case CGPacketizerConnection::STATE_CONNECTION_BUSY:
            m_busyCount++;
            if (m_busyCount % 100 == 0)
                trace.warning(s_busy, m_busyCount);
            break;
        }
    }
}

void CGPacketizerHandler::processEvent(const CHBServiceStatusEvent &event)
{
    CHBTrace trace(&traceEvent);
    if (event.type == EVENT_REGISTRY && event.status == REGISTRY_CHANGED) {
        for (int i = 0; i < m_connections.count(); i++) {
            CGPacketizerConnection &connection = m_connections[i];
            int service = m_registry->find(CHBMOSTServiceAddress(0, connection.fblockKey(), connection.deviceId(), 1));
            if (service == -1) {
                if (connection.state() != CGPacketizerConnection::STATE_DISCONNECTED) {
                    trace.info(s_connectionLost);
                    m_netService->disconnectPacketizer(connection.deviceId(), connection.fblockId(),
                                                       connection.instanceId(), connection.functionId(),
                                                       connection.opType());
                    connection.setState(CGPacketizerConnection::STATE_DISCONNECTED);
                }
            } else {
                connection.setDevID(m_registry->at(service).deviceId());
                if (connection.state() == CGPacketizerConnection::STATE_DISCONNECTED) {
                    trace.info(s_connectionReestablished);
                    connection.setState(CGPacketizerConnection::STATE_CONNECTION_REQUESTED);
                    m_netService->connectPacketizer(connection.deviceId(), connection.fblockId(),
                                                    connection.instanceId(), connection.functionId(),
                                                    connection.opType());
                }
            }
        }
    }
}

void CGPacketizerHandler::processLogDevMessage(CHBMostMessageEvent &event, unsigned short contextId)
{
    CHBTrace trace(&traceLogDevMessage);
    CHBMostOutMessage &message = event.message;
    CGPacketizerConnection connection(message.deviceId(), message.fblock(), message.instance(), message.functionId(),
                                      message.operation(), contextId);
    int index = m_connections.find(connection);
    if (index == -1) {
        trace.info(s_createConnection, message.deviceId(), message.fblock(), message.instance(), message.functionId(),
                   contextId);
        m_connections.append(connection);
    } else {
        CGPacketizerConnection &existing = m_connections[index];
        if (m_connections[index].state() != CGPacketizerConnection::STATE_CONNECTED) {
            existing.addMessage(message);
        } else {
            message.setDeviceId(existing.deviceId());
            if (!m_netService->transmit(message)) {
                trace.info(s_sendError);
                existing.setState(CGPacketizerConnection::STATE_CONNECTION_BUSY);
                existing.addMessage(message);
            }
        }
    }
    checkForPacketizerActions(index, &message);
}

void CGPacketizerHandler::processExternalMostMessage(const CHBMostOutMessage &message)
{
    CHBTrace trace(&traceExternalMessage);
    CGPacketizerConnection connection(message.deviceId(), message.fblock(), message.instance(), message.functionId(),
                                      message.operation(), ANY_CONTEXT);
    int index = m_connections.find(connection);
    if (index != -1) {
        switch (message.m_40 & 0xff) {
        case TRANSCTRL_PACKETIZER_CONNECTED:
            if (m_connections[index].state() == CGPacketizerConnection::STATE_CONNECTION_REQUESTED) {
                m_connections[index].setState(CGPacketizerConnection::STATE_PRE_CONNECTED);
                m_connections[index].requeueBlockedMessages();
                trace.info(s_openResult, message.deviceId(), message.fblock(), message.instance(),
                           message.functionId());
            } else {
                trace.error(s_openUnexpected, message.deviceId(), message.fblock(), message.instance(),
                            message.functionId());
            }
            break;
        case TRANSCTRL_PACKETIZER_CLOSED:
            trace.info(s_closed, message.deviceId(), message.fblock(), message.instance(), message.functionId());
            break;
        case TRANSCTRL_PACKETIZER_CONNECT_ERROR:
            m_connections[index].setState(CGPacketizerConnection::STATE_DISCONNECTED);
            trace.info(s_openError, message.deviceId(), message.fblock(), message.instance(), message.functionId());
            break;
        case TRANSCTRL_PACKETIZER_BACKWARD_CONNECTED:
            trace.info(s_backwardConnected, message.deviceId(), message.fblock(), message.instance(),
                       message.functionId());
            break;
        case TRANSCTRL_PACKETIZER_TX_STATUS_OK:
            m_connections[index].removeBlockedMessages();
            if (m_connections[index].state() == CGPacketizerConnection::STATE_CONNECTION_BUSY)
                m_connections[index].setState(CGPacketizerConnection::STATE_PRE_CONNECTED);
            break;
        case TRANSCTRL_PACKETIZER_TX_STATUS_FAILED:
            trace.info(s_txFailed);
            m_connections[index].requeueBlockedMessages();
            if (m_connections[index].state() == CGPacketizerConnection::STATE_CONNECTION_BUSY) {
                trace.info(s_backToPreConnected);
                m_connections[index].setState(CGPacketizerConnection::STATE_PRE_CONNECTED);
            }
            break;
        default: {
            CHBMostMessageEvent *event = CHBMostMessageEvent::create();
            event->message = message;
            CHBThreadAddress sender(hbThreadId(), 0);
            CHBQueueAddress receiver(m_connections[index].contextId(), 0);
            event->post(sender, receiver);
            trace.info(s_sendToContext, m_connections[index].contextId());
            break;
        }
        }
    } else {
        trace.error(s_connectionNotFound, message.deviceId(), message.fblock(), message.instance(),
                    message.functionId());
    }
    checkForPacketizerActions(index, &message);
}
