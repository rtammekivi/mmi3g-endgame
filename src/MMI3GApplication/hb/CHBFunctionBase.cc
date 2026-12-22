/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN16CHBFunctionEventC1Ei=0x0809a864 _ZN16CHBFunctionEventC1Eittix=0x0809a89c _ZN16CHBFunctionEventD1Ev=0x0809a928 _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 */
#include "CHBFunctionPropSingle.h"

CHBLogFuncIndication *createIndication(const CHBFunctionEvent &event) __asm__("FUN_0808f764");
CHBOutputStream &operator<<(CHBOutputStream &stream, const int &value) __asm__("FUN_0805e9f6");

int CHBFunctionBase::send()
{
    int sent;
    if (m_4[0])
        sent = vf34();
    else
        sent = vf30();
    if (m_4[0])
        vf2c();
    return sent;
}

void CHBFunctionBase::setPendingError(unsigned char code)
{
    m_pendingErrorCode = code;
    m_errorPending = 1;
}

void CHBFunctionBase::setPendingErrorInfo(int info)
{
    m_pendingErrorInfo.m_size = 0;
    CHBOutputStream &stream = m_pendingErrorInfo;
    stream << info;
    m_errorPending = 1;
}

void CHBFunctionBase::sendStoredError(int opType, int receiver)
{
    if (m_100[1] == 9)
        return;
    CHBFunctionEvent event(opType);
    event.m_device = block()->address();
    event.m_functionId = m_functionId;
    event.m_receiver = receiver;
    event.m_8 = -1;
    event.m_12 = -1;
    notify(&event);
}

void CHBFunctionBase::registerClient(CHBEventHandler *client)
{
    if (m_clients.indexOf(static_cast<CHBEventHandler *>(client)) < 0)
        m_clients.append(static_cast<CHBEventHandler *>(client));
}

void CHBFunctionBase::notifyClients(CHBFunctionEvent *event)
{
    event->m_32 = m_136;
    CHBHandlerList &clients = m_clients;
    for (int i = clients.m_count - 1; i != -1;) {
        CHBLogFuncIndication *indication = createIndication(*event);
        indication->m_receiver = clients.at(i--);
        indication->send();
    }
}

void CHBFunctionBase::sendLengthError(int receiver)
{
    if (m_repliesToSender) {
        sendError(ERROR_INVALID_LENGTH, CHBMessageStream(), receiver);
    } else {
        m_errorCode = ERROR_INVALID_LENGTH;
        m_errorInfo.clear();
        sendStoredError(OPTYPE_ERROR, receiver);
    }
}

void CHBFunctionBase::sendOpTypeError(unsigned char code, unsigned char opType, int receiver)
{
    CHBMessageStream info;
    info.writeByte(opType);
    sendError(code, info, receiver);
}

void CHBFunctionBase::unregisterClient(CHBEventHandler *client)
{
    if (m_clients.indexOf(static_cast<CHBEventHandler *>(client)) >= 0)
        m_clients.remove(static_cast<CHBEventHandler *>(client));
}

CHBFunctionEvent::CHBFunctionEvent(int type)
    : m_type(type), m_device(0), m_functionId(0), m_8(0), m_12(0), m_receiver(0), m_requestId(-1), m_28(0), m_30(0), m_32(0)
{
}

CHBFunctionEvent::CHBFunctionEvent(int type, unsigned short device, unsigned short functionId, int receiver, long long requestId)
    : m_type(type), m_device(device), m_functionId(functionId), m_8(0), m_12(0), m_receiver(receiver), m_requestId(requestId), m_28(0),
      m_30(0), m_32(0)
{
}
