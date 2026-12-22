/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN15CHBFunctionBase11sendMessageEP16CHBMessageStreami=0x0809a4dc _ZN15CHBReceiverListC1Ev=0x08099b5c _ZN15CHBReceiverListD1Ev=0x080728e0 _ZN15CHBInstanceListC1Ev=0x08085636 _ZN15CHBInstanceListD1Ev=0x0808588c _ZN21CHBMOSTServiceKeyListD1Ev=0x08063688 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10MOSTHeaderC1Eiiiiit=0x0808d18c _ZN10MOSTHeaderD1Ev=0x0808d21c _ZN11MOSTMessageC1ERK10MOSTHeaderRK16CHBMessageStreamii=0x0808cd48 _ZN11MOSTMessageD1Ev=0x0808cdc0 _ZN15CHBQueueAddressC1Eti=0x08073d1c _ZN16CHBThreadAddressC1Eii=0x08072668 _ZN16CHBFunctionEventC1Ei=0x0809a864 _ZN16CHBFunctionEventC1Eittix=0x0809a89c _ZN16CHBFunctionEventD1Ev=0x0809a928 _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 */
#include "CHBFunctionPropSingle.h"

CHBLogFuncIndication *createIndication(const CHBFunctionEvent &event) __asm__("FUN_0808f764");
CHBOutputStream &operator<<(CHBOutputStream &stream, const int &value) __asm__("FUN_0805e9f6");

extern const CHBTraceInfo traceSendError __asm__("d_09a6b93c");
extern const CHBTraceInfo traceSendMessage __asm__("d_09a6b930");
extern const char fileFunctionBase[] __asm__("s_093d83e0");
extern const char msgWriteError[] __asm__("s_093d83f4");
extern const char msgTooLarge[] __asm__("s_093d840c");

unsigned short hbFunctionId(const CHBFunctionBase *function) __asm__("FUN_0808e864");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CHBReceiverList {
public:
    CHBReceiverList();
    ~CHBReceiverList();
    int count() const { return m_count; }
    void append(const int &receiver) __asm__("FUN_0806dfe8");
    const int &at(int index) const __asm__("FUN_08073230");

private:
    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
};

class CHBInstanceList {
public:
    CHBInstanceList();
    ~CHBInstanceList();
    void append(const unsigned char &instance) __asm__("FUN_08066ae0");
    const unsigned char &at(int index) const __asm__("FUN_08085ef4");

private:
    int m_count;
    int m_capacity;
    unsigned char *m_data;
    unsigned char m_default;
};

struct CHBMOSTServiceKey {
    unsigned short m_deviceId;
    unsigned short m_instance;
};

class CHBMOSTServiceKeyList {
public:
    ~CHBMOSTServiceKeyList();
    int count() const { return m_count; }
    const CHBMOSTServiceKey &at(int index) const __asm__("FUN_08085df0");

private:
    int m_count;
    int m_capacity;
    CHBMOSTServiceKey *m_data;
    CHBMOSTServiceKey m_default;
};

class CHBMOSTEventHandler {
public:
    static CHBMOSTEventHandler *instance() __asm__("FUN_08063e00");
    CHBMOSTServiceKeyList devicesOf(unsigned char fblock) __asm__("FUN_08064060");
};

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
    : m_type(type), m_device(0), m_functionId(0), m_8(0), m_12(0), m_receiver(0), m_requestId(-1), m_count(0), m_30(0), m_32(0)
{
}

CHBFunctionEvent::CHBFunctionEvent(int type, unsigned short device, unsigned short functionId, int receiver, long long requestId)
    : m_type(type), m_device(device), m_functionId(functionId), m_8(0), m_12(0), m_receiver(receiver), m_requestId(requestId), m_count(0),
      m_30(0), m_32(0)
{
}

void CHBFunctionBase::sendError(unsigned char code, CHBMessageStream info, int receiver)
{
    CHBTrace trace(&traceSendError);
    if (!m_block) {
        hbAssertFailed(273, fileFunctionBase);
    } else if (m_100[1] != 9) {
        int fblock = m_block->m_fblockId;
        int instance = m_block->m_instanceId;
        CHBMessageStream stream;
        if (stream.write(&code, 1) != 1)
            trace.error(msgWriteError);
        int size = info.m_size;
        if (size && streamData(&info)) {
            if (size != stream.write(streamData(&info), size))
                trace.error(msgWriteError);
        }
        unsigned short length = stream.m_size;
        MOSTHeader header(static_cast<unsigned short>(receiver), fblock, instance, m_functionId, OPTYPE_ERROR, length);
        CHBMessageEvent *event = CHBMessageEvent::create(MOSTMessage(header, stream, 0, 255));
        event->post(currentThread(), queueAddress(static_cast<unsigned>(receiver) >> 16));
        m_errorPending = 0;
    }
}

void CHBFunctionBase::sendOpTypeError(unsigned char code, unsigned char opType, int receiver, CHBMessageStream *const stream)
{
    CHBTrace trace(&traceSendError);
    if (m_repliesToSender) {
        CHBMessageStream info;
        info.writeByte(opType);
        if (code == ERROR_FUNCTION_SPECIFIC && streamData(stream)) {
            int size = stream->m_size;
            if (size && size != info.write(streamData(stream), stream->m_size))
                trace.error(msgWriteError);
        }
        sendError(code, info, receiver);
    } else {
        m_errorCode = ERROR_FUNCTION_SPECIFIC;
        m_errorInfo.clear();
        m_errorInfo.writeByte(opType);
        if (streamData(stream)) {
            int size = stream->m_size;
            if (size && size != m_errorInfo.write(streamData(stream), stream->m_size))
                trace.error(msgWriteError);
        }
        sendStoredError(OPTYPE_ERROR, receiver);
    }
}

void CHBFunctionBase::sendParameterError(
    int error, int position, unsigned char opType, const int receiver, CHBMessageStream *const stream, unsigned start, const unsigned end)
{
    CHBTrace trace(&traceSendError);
    if (m_repliesToSender) {
        CHBMessageStream info;
        switch (error) {
        case PARAMETER_BAD_LENGTH:
        case PARAMETER_OUT_OF_RANGE:
            if (position > 0) {
                unsigned char value = position > 254 ? 0 : position;
                info.writeByte(value);
            }
            if (end > start && end <= static_cast<unsigned>(stream->m_size)) {
                const char *data = static_cast<const char *>(streamData(stream));
                int size = end - start;
                if (size != info.write(data + start, size))
                    trace.error(msgWriteError);
            }
            sendError(ERROR_WRONG_PARAMETER, info, receiver);
            break;
        case PARAMETER_BAD_STREAM:
            sendError(ERROR_INVALID_LENGTH, CHBMessageStream(), receiver);
            break;
        default:
            sendError(ERROR_FUNCTION_SPECIFIC, *stream, receiver);
            break;
        }
    } else {
        m_errorCode = ERROR_FUNCTION_SPECIFIC;
        m_errorInfo.clear();
        m_errorInfo.writeByte(opType);
        if (streamData(stream)) {
            int size = stream->m_size;
            if (size && size != m_errorInfo.write(streamData(stream), stream->m_size))
                trace.error(msgWriteError);
        }
        sendStoredError(OPTYPE_ERROR, receiver);
    }
}

static inline unsigned char instanceIdOf(const CHBFunctionBlock *block)
{
    return block->m_instanceId;
}

static inline int instanceOf(const CHBMOSTServiceKey &key)
{
    return key.m_instance;
}

static inline CHBMOSTServiceKeyList devicesOf(unsigned char f)
{
    return CHBMOSTEventHandler::instance()->devicesOf(f);
}

void CHBFunctionBase::sendMessage(CHBMessageStream *stream, const int opType)
{
    int i = 0;
    CHBTrace trace(&traceSendMessage);
    CHBReceiverList receivers;
    CHBInstanceList instances;
    if (!m_block) {
        hbAssertFailed(93, fileFunctionBase);
    } else {
        if (m_132) {
            CHBMOSTServiceKeyList devices = devicesOf(m_block->m_fblockId);
            for (i = 0; i < devices.count(); i++) {
                const CHBMOSTServiceKey &key = devices.at(i);
                receivers.append(key.m_deviceId << 16 | 968);
                unsigned char instance = instanceOf(key);
                if (instance == 255)
                    instance = m_block->m_instanceId;
                instances.append(instance);
            }
            m_132 = 0;
        } else {
            receivers.append(m_receiver);
            instances.append(instanceIdOf(m_block));
        }
        for (i = 0; i < receivers.count(); i++) {
            int receiver = receivers.at(i);
            int fblock = m_block->m_fblockId;
            int instance = instances.at(i);
            if (static_cast<unsigned>(stream->m_size) <= 0x7fff || m_priority) {
                unsigned short length = stream->m_size;
                MOSTHeader header(static_cast<unsigned short>(receiver), fblock, instance, m_functionId, opType, length);
                CHBMessageEvent *event = CHBMessageEvent::create(MOSTMessage(header, *stream, m_priority, m_retries));
                event->post(currentThread(), queueAddress(static_cast<unsigned>(receiver) >> 16));
            } else {
                trace.warning(msgTooLarge, hbFunctionId(this));
            }
        }
    }
}
