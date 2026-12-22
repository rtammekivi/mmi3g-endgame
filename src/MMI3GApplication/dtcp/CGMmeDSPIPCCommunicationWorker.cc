/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBWorkerC2Ev=0x08c781e8 _ZN30CGMmeDSPIPCCommunicationWorkerC1EPKc=0x08fe98e4 _ZTV30CGMmeDSPIPCCommunicationWorker=0x09972938 _ZN24CGMmeDSPCommunicationIPCC1EPKci=0x08fe908c _ZN15CDSPWorkerStateC1Ei=0x08fe9ef4 _ZN15CDSPWorkerStateD1Ev=0x08fe9f16 _ZN15CGMmeDSPMessageC1Ev=0x08fe9640 _ZN15CGMmeDSPMessageD1Ev=0x08fe9714 */
#include "CGMmeDSPIPCCommunicationWorker.h"

extern const CHBTraceInfo traceExecute __asm__("d_09d7cdb0");
extern const CHBTraceInfo traceCGMmeDSPIPCCommunicationWorker __asm__("d_09d7cdbc");

extern const char sMmeMostDevOpeningForReading[] __asm__("s_099729c8");
extern const char sMmeMostDevCGDSPCommunicationWorkerDspIpcChannelCouldNot[] __asm__("s_099729ec");
extern const char sMmeMostDevDspIpcChannelOpened[] __asm__("s_09972a44");
extern const char sMmeMostDevExecuteRetryingToOpenIpcChannel[] __asm__("s_09972a6c");
extern const char sMmeMostDevExecuteIpcChannelCouldNotBe[] __asm__("s_09972aa4");
extern const char sMmeMostDevExecuteOnChannelSendMessageTo[] __asm__("s_09972ae8");
extern const char sMmeMostDevExecuteOnChannelTimeout[] __asm__("s_09972b34");
extern const char sMmeMostDevExecuteError[] __asm__("s_09972b68");
extern const char sMmeMostDevExecuteReceiveErrorOnChannelRc[] __asm__("s_09972b88");

CGMmeDSPIPCCommunicationWorker::CGMmeDSPIPCCommunicationWorker(const char *channel) : m_channel(channel),
                                                               m_ipc(channel, 1)
{
    CHBTrace trace(&traceCGMmeDSPIPCCommunicationWorker);
    trace.info(sMmeMostDevOpeningForReading, m_channel);
    if (!m_ipc.open())
        trace.error(sMmeMostDevCGDSPCommunicationWorkerDspIpcChannelCouldNot, m_channel);
    else {
        CDSPWorkerState state(1);
        trace.info(sMmeMostDevDspIpcChannelOpened, m_channel);
        CDSPWorkerStateEvent::create(state)->post();
    }
}

int CGMmeDSPIPCCommunicationWorker::execute()
{
    int delay = 0;
    CHBTrace trace(&traceExecute);
    CGMmeDSPMessage message;
    if (!m_ipc.isOpen()) {
        trace.info(sMmeMostDevExecuteRetryingToOpenIpcChannel, m_channel);
        if (!m_ipc.open()) {
            trace.info(sMmeMostDevExecuteIpcChannelCouldNotBe, m_channel);
            return 2000;
        }
    }
    int size = m_ipc.read(message.m_bytes, CGMmeDSPMessage::MaxSize, 2000);
    if (size > 0) {
        trace.info(sMmeMostDevExecuteOnChannelSendMessageTo, m_channel);
        CDSPMessageEvent::create(message)->post();
    } else if (size == 0)
        trace.info(sMmeMostDevExecuteOnChannelTimeout, m_channel);
    else {
        trace.info(sMmeMostDevExecuteError);
        if (m_ipc.lastError())
            trace.error(sMmeMostDevExecuteReceiveErrorOnChannelRc, m_channel, size,
                        m_ipc.lastError());
        delay = 2000;
    }
    return delay;
}
