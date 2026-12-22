/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 memcpy=0x08049910 _ZN6CHBIpcD2Ev=0x0807ff4c _ZN24CGMmeDSPCommunicationIPCD1Ev=0x08fe92a0 */
#include "CGMmeDSPCommunicationIPC.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbSleep(int ms) __asm__("FUN_08080784");
extern "C" {
void *memcpy(void *to, const void *from, unsigned size);
int *hbErrno() __asm__("FUN_0804acc0");
const char *strerror(int error) __asm__("FUN_080491bc");
}

extern const CHBTraceInfo traceWrite __asm__("d_09d7cd78");
extern const CHBTraceInfo traceRead __asm__("d_09d7cd84");
extern const CHBTraceInfo traceClose __asm__("d_09d7cd90");
extern const CHBTraceInfo traceOpen __asm__("d_09d7cd9c");

extern const char sMmeMostDevFileAlreadyOpen[] __asm__("s_09972558");
extern const char sMmeMostDevTryingToOpen[] __asm__("s_0997257c");
extern const char sMmeMostDevErrorOpening[] __asm__("s_0997259c");
extern const char sMmeMostDevWaitingForIpcChannel[] __asm__("s_099725c0");
extern const char sMmeMostDevIpcChannelSuccessfullyOpenedAfterD[] __asm__("s_099725e8");
extern const char sMmeMostDevIpcChannelCouldNotBeOpened[] __asm__("s_09972624");
extern const char sMmeMostDevClose[] __asm__("s_09972660");
extern const char sDTorCloseFor[] __asm__("s_0997267c");
extern const char sMmeMostDevIpcRead[] __asm__("s_09972698");
extern const char sMmeMostDevLostDIpcMessages[] __asm__("s_099726b8");
extern const char sCGMmeDSPCommunicationIPCCpp[] __asm__("s_099726dc");
extern const char sMmeMostDevReadIpcMessageTooBigD[] __asm__("s_099726fc");
extern const char sMmeMostDevReadReceivedMsgIsNotA[] __asm__("s_09972744");
extern const char sMmeMostDevErrorReadingIpcMessageErrorCodeD[] __asm__("s_09972780");
extern const char sMmeMostDevIpcMessageCouldNotBeSent[] __asm__("s_099727bc");
extern const char sMmeMostDevWriteIpcMessageTooBigD[] __asm__("s_099727fc");

struct SIpcMessage {
    enum { Command = 0, Receive = 0xc8980506, Send = 0x88980505, MaxSize = 512 };

    int m_count;
    int m_lost;
    int m_8[4];
    unsigned m_size;
    int m_type;
    int m_32;
    int m_36[5];
    char m_data[2144];
};

int CGMmeDSPCommunicationIPC::open()
{
    CHBTrace trace(&traceOpen);
    if (CHBIpc::isOpen()) {
        trace.info(sMmeMostDevFileAlreadyOpen, m_name.c_str());
        m_error = 0;
        return 1;
    }
    int opened;
    int i = 0;
    do {
        int quiet = i % 100;
        if (!quiet)
            trace.info(sMmeMostDevTryingToOpen, m_name.c_str());
        opened = CHBIpc::open(m_name.c_str(), m_flags);
        m_error = error();
        if (opened)
            break;
        if (!quiet)
            trace.info(sMmeMostDevErrorOpening, m_name.c_str(), strerror(*hbErrno()));
        trace.info(sMmeMostDevWaitingForIpcChannel);
        i++;
        hbSleep(10);
    } while (i < 300);
    if (opened)
        trace.info(sMmeMostDevIpcChannelSuccessfullyOpenedAfterD, m_name.c_str(), i * 10);
    else
        trace.info(sMmeMostDevIpcChannelCouldNotBeOpened, m_name.c_str(), i * 10);
    return opened;
}

int CGMmeDSPCommunicationIPC::close()
{
    int result = 0;
    CHBTrace trace(&traceClose);
    m_error = 0;
    if (CHBIpc::isOpen()) {
        trace.info(sMmeMostDevClose, m_name.c_str());
        result = CHBIpc::close();
        m_error = error();
    }
    return result;
}

CGMmeDSPCommunicationIPC::~CGMmeDSPCommunicationIPC()
{
    CHBTrace trace(&traceClose);
    trace.info(sDTorCloseFor, m_name.c_str());
    close();
}

int CGMmeDSPCommunicationIPC::read(void *data, unsigned maxSize, int timeout)
{
    CHBTrace trace(&traceRead);
    SIpcMessage message;
    trace.info(sMmeMostDevIpcRead, m_name.c_str());
    message.m_count = 1;
    message.m_lost = 0;
    control(SIpcMessage::Receive, &message, sizeof(message), 0, timeout);
    m_error = error();
    if (!m_error) {
        if (message.m_lost)
            trace.warning(sMmeMostDevLostDIpcMessages, message.m_lost);
        if (message.m_type == SIpcMessage::Command) {
            if (message.m_size <= maxSize && (data || (hbAssertFailed(166, sCGMmeDSPCommunicationIPCCpp), false))) {
                memcpy(data, message.m_data, message.m_size);
                return message.m_size;
            }
            trace.warning(sMmeMostDevReadIpcMessageTooBigD, message.m_size,
                          maxSize);
        } else
            trace.warning(sMmeMostDevReadReceivedMsgIsNotA);
    } else if (m_error != 1) {
        trace.warning(sMmeMostDevErrorReadingIpcMessageErrorCodeD, m_error);
        return -1;
    }
    return 0;
}

int CGMmeDSPCommunicationIPC::write(const void *data, unsigned size)
{
    CHBTrace trace(&traceWrite);
    SIpcMessage message;
    if (size <= SIpcMessage::MaxSize && (data || (hbAssertFailed(198, sCGMmeDSPCommunicationIPCCpp), false))) {
        message.m_count = 1;
        message.m_size = size;
        message.m_type = SIpcMessage::Command;
        message.m_32 = 0;
        memcpy(message.m_data, data, size);
        control(SIpcMessage::Send, &message, sizeof(message), 0, 2000);
        m_error = error();
        if (!m_error)
            return size;
        trace.error(sMmeMostDevIpcMessageCouldNotBeSent, m_error);
    } else
        trace.error(sMmeMostDevWriteIpcMessageTooBigD, size, SIpcMessage::MaxSize);
    return 0;
}
