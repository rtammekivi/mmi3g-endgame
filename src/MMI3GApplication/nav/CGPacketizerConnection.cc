/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV22CGPacketizerConnection=0x098572bc _ZN22CGPacketizerConnectionC1Ev=0x08de1434 _ZN22CGPacketizerConnectionC1Ethhtht=0x08de13cc _ZN7CHBListIP17CHBMostOutMessageEC1Ei=0x08de13ac _ZN7CHBListIP17CHBMostOutMessageEixEi=0x0805f3e4 _ZN7CHBListIP17CHBMostOutMessageE6insertEiiPKS1_=0x0805f480 _ZN7CHBListIP17CHBMostOutMessageE6appendERKS1_=0x0805f580 _ZN7CHBListIP17CHBMostOutMessageE6removeEii=0x080772e0 _ZN7CHBListIP17CHBMostOutMessageE6resizeEiRKS1_=0x080774b0 _ZN17CHBMostOutMessageD1Ev=0x0808cdc0 _ZdlPv=0x0807e414 _ZN15CHBQueueAddressC1Eti=0x08073d1c _ZN16CHBThreadAddressC1Eii=0x08072668 */
#include "CGPacketizerConnection.h"

extern const CHBTraceInfo traceSetDevID __asm__("d_09d0fee4");
extern const CHBTraceInfo traceRemoveBlocked __asm__("d_09d0fed8");
extern const CHBTraceInfo traceRequeueBlocked __asm__("d_09d0fecc");
extern const CHBTraceInfo traceSetState __asm__("d_09d0fec0");
extern const char s_refreshDeviceId[] __asm__("s_098572e8");
extern const char s_removedBlocked[] __asm__("s_09857364");
extern const char s_requeuedBlocked[] __asm__("s_098573b0");
extern const char s_informConnection[] __asm__("s_09857400");
extern const char s_informDisconnection[] __asm__("s_09857470");

enum {
    CONTROLLER_HANDLE = 0x20,
    CONTROLLER_CONNECTED = 0x28,
    CONTROLLER_DISCONNECTED = 0x29
};

CGPacketizerConnection::CGPacketizerConnection()
    : m_state(STATE_DISCONNECTED), m_deviceId(0xffff), m_fblockId(0xff), m_instanceId(0), m_functionId(0),
      m_opType(0), m_contextId(0x7fff), m_pendingMessages(0), m_blockedMessages(0)
{
}

CGPacketizerConnection::CGPacketizerConnection(unsigned short deviceId, unsigned char fblockId,
                                               unsigned char instanceId, unsigned short functionId,
                                               unsigned char opType, unsigned short contextId)
    : m_state(STATE_DISCONNECTED), m_deviceId(deviceId), m_fblockId(fblockId), m_instanceId(instanceId),
      m_functionId(functionId), m_opType(opType), m_contextId(contextId), m_pendingMessages(0), m_blockedMessages(0)
{
}

void CGPacketizerConnection::setDevID(unsigned short deviceId)
{
    CHBTrace trace(&traceSetDevID);
    if (m_deviceId != deviceId) {
        trace.info(s_refreshDeviceId, m_deviceId, deviceId);
        m_deviceId = deviceId;
        int i;
        int pending = m_pendingMessages.count();
        for (i = 0; i < pending; i++) {
            CHBMostOutMessage *message = m_pendingMessages[i];
            if (message)
                message->setDeviceId(deviceId);
        }
        int blocked = m_blockedMessages.count();
        for (i = 0; i < blocked; i++) {
            CHBMostOutMessage *message = m_blockedMessages[i];
            if (message)
                message->setDeviceId(deviceId);
        }
    }
}

void CGPacketizerConnection::removeBlockedMessages()
{
    CHBTrace trace(&traceRemoveBlocked);
    trace.info(s_removedBlocked, m_blockedMessages.count());
    int blocked = m_blockedMessages.count();
    for (int i = 0; i < blocked; i++)
        delete m_blockedMessages[i];
    m_blockedMessages.resize(0, 0);
}

void CGPacketizerConnection::requeueBlockedMessages()
{
    CHBTrace trace(&traceRequeueBlocked);
    for (int i = m_blockedMessages.count() - 1; i >= 0; i--) {
        CHBMostOutMessage *message = m_blockedMessages[i];
        m_pendingMessages.insert(0, 1, &message);
    }
    trace.info(s_requeuedBlocked, m_blockedMessages.count());
    m_blockedMessages.resize(0, 0);
}

void CGPacketizerConnection::blockFirstMessage()
{
    CHBMostMessageList &blocked = m_blockedMessages;
    CHBMostOutMessage *message = m_pendingMessages[0];
    blocked.append(message);
    m_pendingMessages.remove(0, 0);
}

void CGPacketizerConnection::informController(int status)
{
    CHBMostMessageEvent *event = CHBMostMessageEvent::create();
    if (event) {
        CHBMostOutMessage &message = event->message;
        message.m_status = CONTROLLER_HANDLE;
        message.m_40 = status;
        message.setFBlock(m_fblockId);
        message.setInstance(m_instanceId);
        message.setFunctionId(m_functionId);
        message.setOperation(m_opType);
        message.setDataLength(0);
        CHBQueueAddress receiver(m_contextId, 0);
        CHBThreadAddress sender(hbThreadId(), 0);
        event->post(sender, receiver);
    }
}

void CGPacketizerConnection::setState(int state)
{
    CHBTrace trace(&traceSetState);
    int isConnecting = m_state == STATE_DISCONNECTED && state != STATE_DISCONNECTED;
    if (isConnecting) {
        informController(CONTROLLER_CONNECTED);
        trace.info(s_informConnection, m_fblockId, m_instanceId, m_functionId, m_opType);
    } else if (int isDisconnecting = m_state != STATE_DISCONNECTED && state == STATE_DISCONNECTED) {
        trace.info(s_informDisconnection, m_fblockId, m_instanceId, m_functionId, m_opType);
        informController(CONTROLLER_DISCONNECTED);
    }
    m_state = state;
}
