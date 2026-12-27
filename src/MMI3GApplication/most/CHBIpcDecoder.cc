/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -fno-implicit-templates -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZdlPv=0x0807e414 memset=0x0804b7cc memcpy=0x08049910 strlen=0x0804cc08 strcpy=0x08048cd0 sprintf=0x0804bf58 strerror=0x080491bc __get_errno_ptr=0x0804acc0 free=0x0805e7a0 atexit=0x0804bfac ipcOpen=0x093bd108 ipcRead=0x093bd184 ipcWrite=0x093bd30c ipcWaitException=0x093bd510 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV13CHBIpcDecoder=0x09a27750 _ZN13CHBIpcDecoderC1Ev=0x093c7804 _ZN20CHBIpcProtocolClientC2Ev=0x093c7784 _ZN14CHBIpcProtocolC1Ev=0x093ca540 _ZN12CGNalMessageC1Ev=0x0808cd14 _ZN12CGNalMessageD1Ev=0x0808cdc0 _ZN17CGNalHeaderStreamC1Ei=0x0807dc60 _ZN17CGNalHeaderStreamD1Ev=0x0807d524 _ZGVZN13CHBIpcDecoder10onReceivedEihPKhE6header=0x09da9d54 _ZZN13CHBIpcDecoder10onReceivedEihPKhE6header=0x09da9d5c __tcf_0=0x093c84c4 */
#include "CHBIpcDecoder.h"
#include "CHBTrace.h"

#define errno (*__get_errno_ptr())

extern "C" {
int *__get_errno_ptr() __attribute__((const));
void *memcpy(void *to, const void *from, unsigned size);
unsigned strlen(const char *text);
char *strcpy(char *to, const char *from);
int sprintf(char *text, const char *format, ...);
char *strerror(int error);
void free(void *data);
int ipcOpen(const char *device, int flags);
int ipcRead(int handle, void *data, unsigned char size);
int ipcWrite(int handle, const void *data, unsigned char size);
int ipcWaitException(unsigned handle, unsigned milliseconds);
}

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbSleep(int milliseconds) __asm__("FUN_08080784");
const char *ipcDevicePrefix() __asm__("FUN_092176c4");
void handleMostPacket(int deviceId, int fblock, int functionId, int operation, int length, const unsigned char *payload) __asm__("FUN_093719e8");

enum {
    SUCCESS = 0,
    NO_MEMORY = 1,
    FAILED = 2
};

enum {
    EINTR = 4,
    EBADF = 9,
    ENOMEM = 12
};

struct CGNalHeaderStream : CGNalStream {
    CGNalHeaderStream(int size);
    ~CGNalHeaderStream();
};

extern const CHBTraceInfo traceReceived __asm__("d_09da9d0c");
extern const CHBTraceInfo traceAssemble __asm__("d_09da9d18");
extern const CHBTraceInfo traceEvent __asm__("d_09da9d24");
extern const CHBTraceInfo traceInitResource __asm__("d_09da9d30");
extern const CHBTraceInfo traceWrite __asm__("d_09da9d3c");
extern const CHBTraceInfo traceInit __asm__("d_09da9d48");
extern const char fileName[] __asm__("s_09a27a34");
extern const char textDevice[] __asm__("s_09a27770");
extern const char textOpen[] __asm__("s_09a27778");
extern const char textNoClient[] __asm__("s_09a27798");
extern const char textNotOpened[] __asm__("s_09a277d8");
extern const char textNoProtocol[] __asm__("s_09a27810");
extern const char textBadChannel[] __asm__("s_09a2784c");
extern const char textInterrupted[] __asm__("s_09a2788c");
extern const char textWriteError[] __asm__("s_09a278d8");
extern const char textAdditionalDataTooLong[] __asm__("s_09a27914");
extern const char textNetReadyWorkaround[] __asm__("s_09a27980");
extern const char textNetOn[] __asm__("s_09a279bc");
extern const char textNetOff[] __asm__("s_09a279c8");
extern const char textStart[] __asm__("s_09a279d4");
extern const char textNetReady[] __asm__("s_09a279e0");
extern const char textNetNotReady[] __asm__("s_09a279f0");
extern const char textUnknownEvent[] __asm__("s_09a27a00");
extern const char textOutOfOrder[] __asm__("s_09a27a48");
extern const char textIncompleteFrame[] __asm__("s_09a27a9c");
extern const char textUnknownFragment[] __asm__("s_09a27ad4");
extern const char textIncompleteMessage[] __asm__("s_09a27cd8");
extern const CHBTraceInfo traceTransmitStatus __asm__("d_09da9d00");
extern const char textTxSucceeded[] __asm__("s_09a27b1c");
extern const char textTxWrongTarget[] __asm__("s_09a27b68");
extern const char textTxErrorBusy[] __asm__("s_09a27bb4");
extern const char textTxFailed[] __asm__("s_09a27c18");
extern const char textTxStatus[] __asm__("s_09a27c90");
extern int netReadySent __asm__("d_09a60644");
extern CGNalMessage *receivedMessage __asm__("d_09a60648");

static inline unsigned readWord(const unsigned char *&cursor)
{
    unsigned high = *cursor++;
    unsigned low = *cursor++;
    return low | (high << 8);
}

static inline int isPresent(const void *data)
{
    return data != 0;
}

static inline int isPresent(unsigned size)
{
    return size != 0;
}

CHBIpcDecoder::CHBIpcDecoder() : m_listener(0), m_eventCallback(0), m_messageCallback(0), m_channel(-1)
{
    m_allocation[0] = 0;
    m_allocation[1] = 0;
    m_nodeAddress = 0xffff;
    m_fragments.m_size = 0;
    m_fragments.m_sequence = 0;
    for (int i = 0; i < 254; i++)
        m_buffer[i] = 0;
}

int CHBIpcDecoder::init(CHBIpcListener *listener, CHBIpcEventCallback eventCallback, CHBIpcMessageCallback messageCallback, int transmitPriority, int receivePriority)
{
    CHBTrace trace(&traceInit);
    int result = SUCCESS;
    char device[100];
    sprintf(device, textDevice, ipcDevicePrefix(), 3);
    trace.info(textOpen, device);
    m_channel = ipcOpen(device, 0x2082);
    if (m_channel != -1) {
        if (ipcWaitException(m_channel, 5000) <= 0) {
            trace.error(textNoClient);
            result = FAILED;
        }
    } else {
        trace.error(textNotOpened);
        result = FAILED;
    }
    if (m_protocol.init(4, 254, this, transmitPriority, receivePriority) != SUCCESS) {
        trace.error(textNoProtocol);
        result = FAILED;
    }
    m_listener = listener;
    m_eventCallback = eventCallback;
    m_messageCallback = messageCallback;
    return result;
}

int CHBIpcDecoder::write(const unsigned char *data, unsigned short size)
{
    CHBTrace trace(&traceWrite);
    int result = SUCCESS;
    bool isFirst = true;
    for (;;) {
        if (ipcWrite(m_channel, data, size) == -1) {
            int error = errno;
            bool isNoMemory = error == ENOMEM;
            bool isBadChannel = error == EBADF;
            if (isNoMemory | isBadChannel) {
                if (isBadChannel > 0 && isFirst) {
                    trace.error(textBadChannel, m_channel);
                    isFirst = false;
                }
                hbSleep(1);
                continue;
            } else if (error == EINTR) {
                trace.info(textInterrupted);
                continue;
            } else {
                result = FAILED;
                trace.error(textWriteError, strerror(error));
            }
        }
        break;
    }
    return result;
}

int CHBIpcDecoder::writeInitResource(const char *name, const CGNalStream &data, const CGNalStream &additionalData)
{
    CHBTrace trace(&traceInitResource);
    int result = NO_MEMORY;
    int size = strlen(name) + data.size() + 5;
    size += additionalData.size();
    unsigned char *buffer = new unsigned char[size];
    if (buffer) {
        buffer[0] = 1;
        buffer[1] = 11;
        strcpy((char *)buffer + 2, name);
        unsigned char position = strlen(name) + 3;
        buffer[position] = data.size();
        int next = position + 1;
        unsigned char *target = &buffer[next];
        memcpy(target, data.data(), data.size());
        next += data.size();
        position = next;
        if ((unsigned)additionalData.size() >> 8) {
            trace.error(textAdditionalDataTooLong, additionalData.size());
            buffer[position] = 0;
        } else {
            buffer[position] = additionalData.size();
            next = position + 1;
            target = &buffer[next];
            memcpy(target, additionalData.data(), additionalData.size());
        }
        result = write(buffer, size);
        delete[] buffer;
    }
    return result;
}

int CHBIpcDecoder::writeFreeResource(const char *name)
{
    int result = NO_MEMORY;
    int size = strlen(name) + 3;
    unsigned char *buffer = new unsigned char[size];
    if (buffer) {
        buffer[0] = 1;
        buffer[1] = 12;
        strcpy((char *)buffer + 2, name);
        result = write(buffer, size);
        delete[] buffer;
    }
    return result;
}

void CHBIpcDecoder::decodeStatus(unsigned short size, const unsigned char *data)
{
    if (data && m_listener) {
        switch (data[0]) {
        case 0:
            for (unsigned short i = 1; i < size; i += 2)
                m_listener->onRegister(data[i], data[i + 1]);
            break;
        case 1:
            m_listener->onStatus(data[1], data[2], data[3]);
            break;
        case 3:
            m_listener->onError(data[1], data[2]);
            break;
        case 4:
            m_listener->onStatus(data[1], data[2], data[3]);
            break;
        }
    }
}

void CHBIpcDecoder::decodeEvent(unsigned short size, const unsigned char *data)
{
    CHBTrace trace(&traceEvent);
    if (data && m_listener) {
        unsigned event = data[0] << 8;
        event |= data[1];
        if (m_eventCallback)
            m_eventCallback(event, size - 2, data + 2);
        if (!netReadySent) {
            trace.info(textNetReadyWorkaround);
            m_listener->onEvent(2, 0, 0);
            netReadySent = 1;
        }
        switch (event) {
        case 2:
            switch (data[2]) {
            case 0:
                trace.info(textNetOn);
                m_listener->onEvent(4, 3, data + 3);
                break;
            case 1:
                trace.info(textNetOff);
                m_listener->onEvent(5, 0, 0);
                break;
            case 3:
                trace.info(textStart);
                m_listener->onEvent(3, 0, 0);
                break;
            }
            break;
        case 4:
            switch (data[2]) {
            case 0:
                m_listener->onEvent(7, 0, 0);
                break;
            case 1:
                m_listener->onEvent(8, 0, 0);
                break;
            case 2:
                m_listener->onEvent(6, 0, 0);
                break;
            }
            break;
        case 8:
            m_nodeAddress = (data[2] << 8) + data[3];
            m_listener->onNodeAddress(m_nodeAddress);
            m_listener->onNodePosition(data[4]);
            break;
        case 32:
            m_allocation[0] = data[2];
            m_allocation[1] = data[3];
            m_listener->onEvent(9, 2, data + 2);
            break;
        case 33:
            m_listener->onAllocation(size - 2, data + 2);
            break;
        case 17:
            m_listener->onEvent(15, size - 2, data + 2);
            break;
        case 18:
            m_listener->onEvent(16, size - 2, data + 2);
            break;
        case 21:
            m_listener->onEvent(17, data[3] + 2, data + 2);
            break;
        case 22: {
            const unsigned char *cursor = data + 2;
            unsigned deviceId = readWord(cursor);
            unsigned fblock = *cursor++;
            unsigned functionId = readWord(cursor);
            unsigned operation = *cursor++;
            unsigned length = readWord(cursor);
            handleMostPacket(deviceId, fblock, functionId, operation, length, cursor);
            break;
        }
        case 24:
            trace.info(textNetReady);
            m_listener->onEvent(2, 0, 0);
            break;
        case 25:
            trace.info(textNetNotReady);
            m_listener->onEvent(1, 0, 0);
            break;
        case 34:
            m_listener->onEvent(24, 1, data + 3);
            break;
        default:
            trace.warning(textUnknownEvent, event);
            break;
        }
    }
}

void CHBIpcDecoder::assembleEvent(int size, const unsigned char *data)
{
    CHBTrace trace(&traceAssemble);
    int isInvalid = 0;
    if (!data) {
        hbAssertFailed(673, fileName);
    } else {
        if (m_fragments.m_size != 0) {
            if (data[0] == 2 || data[0] == 3) {
                if (m_fragments.m_sequence + 1 != data[1]) {
                    trace.warning(textOutOfOrder, data[1], m_fragments.m_sequence + 1);
                    m_fragments.m_size = 0;
                    isInvalid = 1;
                }
            } else {
                trace.warning(textIncompleteFrame);
                isInvalid = 1;
            }
        }
        m_fragments.m_sequence = data[1];
        if (!isInvalid) {
            switch (data[0]) {
            case 0:
                decodeEvent(size - 2, data + 2);
                m_fragments.m_size = 0;
                break;
            case 1:
                memcpy(m_fragments.m_data, data + 2, size - 2);
                m_fragments.m_size = size - 2;
                break;
            case 2:
                memcpy(m_fragments.m_data + m_fragments.m_size, data + 4, size - 4);
                m_fragments.m_size += size - 4;
                break;
            case 3:
                memcpy(m_fragments.m_data + m_fragments.m_size, data + 4, size - 4);
                m_fragments.m_size += size - 4;
                decodeEvent(m_fragments.m_size, m_fragments.m_data);
                m_fragments.m_size = 0;
                break;
            default:
                trace.warning(textUnknownFragment, data[0]);
                break;
            }
        }
    }
}

void CHBIpcDecoder::read()
{
    int size = ipcRead(m_channel, m_buffer, 254);
    if (size >= 0) {
        switch (m_buffer[0]) {
        case 0:
            decodeStatus(size - 1, m_buffer + 1);
            break;
        case 1:
            decodeEvent(size - 1, m_buffer + 1);
            break;
        case 2:
            assembleEvent((unsigned short)(size - 1), m_buffer + 1);
            break;
        }
    }
}

void CHBIpcDecoder::handleTransmitStatus(CGNalMessage *const message)
{
    CHBTrace trace(&traceTransmitStatus);
    const unsigned char *data = message->m_data.data();
    if (data) {
        message->setFunctionId(((data[1] << 8) | data[2]) & 0xfff);
        message->m_operation = data[3];
        message->setLength(0);
        switch (data[0]) {
        case 0x10:
            message->m_retries = 1;
            trace.info(textTxSucceeded);
            break;
        case 0x00:
            message->m_retries = 3;
            trace.info(textTxWrongTarget);
            break;
        case 0x20:
        case 0x21:
        case 0x80:
            message->m_retries = 4;
            trace.info(textTxErrorBusy);
            break;
        default:
            message->m_retries = 2;
            trace.error(textTxFailed, data[0]);
            break;
        }
        int dev = message->deviceId();
        unsigned char fb = message->m_fblock;
        unsigned char inst = message->m_instance;
        int fn = message->functionId();
        unsigned char op = message->m_operation;
        trace.info(textTxStatus, dev, fb, inst, fn, op);
    }
}

int CHBIpcDecoder::onReceived(int type, unsigned char size, const unsigned char *data)
{
    CHBTrace trace(&traceReceived);
    static CGNalHeaderStream header(9);
    if (!receivedMessage) {
        receivedMessage = new CGNalMessage;
        if (!receivedMessage)
            hbAssertFailed(747, fileName);
        else
            receivedMessage->m_data.reserve(4096);
    }
    if (isPresent(data) & isPresent(size)) {
        int amount = 9 - header.size();
        if (amount > 0) {
            if (amount > size)
                amount = size;
            header.append(data, amount);
            data += amount;
            size -= amount;
        }
        if (size)
            receivedMessage->m_data.append(data, size);
    }
    switch (type) {
    case 0:
        if (m_messageCallback && header.size() == 9) {
            const unsigned char *bytes = header.data();
            receivedMessage->setDeviceId((bytes[0] << 8) + bytes[1]);
            receivedMessage->m_fblock = bytes[2];
            receivedMessage->m_instance = bytes[3];
            receivedMessage->setFunctionId((bytes[4] << 8) + bytes[5]);
            receivedMessage->m_operation = bytes[6];
            receivedMessage->setLength((bytes[7] << 8) + bytes[8]);
            receivedMessage->m_type = 6;
            if (receivedMessage->m_data.size() == receivedMessage->length()) {
                if (receivedMessage->functionId() == 0xffff)
                    handleTransmitStatus(receivedMessage);
                if (receivedMessage->m_fblock == 1 && receivedMessage->functionId() == 1 && receivedMessage->m_operation == 1 && m_listener) {
                    unsigned char event[7];
                    event[0] = receivedMessage->m_deviceId[1];
                    event[1] = receivedMessage->m_deviceId[0];
                    event[2] = receivedMessage->m_instance;
                    event[3] = receivedMessage->m_data.data()[0];
                    event[4] = receivedMessage->m_data.data()[1];
                    event[5] = receivedMessage->m_data.data()[2];
                    event[6] = receivedMessage->m_data.data()[3];
                    m_listener->onEvent(10, 7, event);
                }
                m_messageCallback(receivedMessage);
            } else {
                trace.error(textIncompleteMessage);
                delete receivedMessage;
            }
        }
        header.setSize(0);
        receivedMessage = 0;
        break;
    case 2:
        delete receivedMessage;
        receivedMessage = 0;
        header.setSize(0);
        break;
    }
    return 0;
}
