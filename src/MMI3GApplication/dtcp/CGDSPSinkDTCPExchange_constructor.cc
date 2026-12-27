/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZTV21CGDSPSinkDTCPExchange=0x09971538 _ZN21CGDSPSinkDTCPExchangeC1EPvP17CDTCPSourceFblockPK18CGMmeMostDevConfig=0x08fe84c8 _ZN18CDSPMessageHandlerC2Ev=0x08fe83c0 _ZN22CDSPWorkerStateHandlerC2Ev=0x08fe83e4 _ZN22CDTCPDeviceInfoHandlerC2Ev=0x08182f60 _ZN16CHBLogDevHandlerC2Ev=0x080b44a4 _ZN18CDTCPTimerListenerC2Ev=0x0808581c _ZN24CGMmeDSPCommunicationIPCC1EPKci=0x08fe908c _ZN10CDTCPTimerC1EP18CDTCPTimerListener=0x08094968 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGDSPSinkDTCPExchange.h"

extern const CHBTraceInfo traceConstructor __asm__("d_09d7cd6c");
extern const char textOpenFailed[] __asm__("s_09971e58");
extern const char textOpened[] __asm__("s_09971ea4");
extern const char textWorkerName[] __asm__("s_09971ee0");
extern const char textThreadStarted[] __asm__("s_09971efc");

void subscribeMessage(CDSPMessageHandler *handler) __asm__("FUN_08fe66e0");
void subscribeWorkerReady(CDSPWorkerStateHandler *handler) __asm__("FUN_08fe66fc");
unsigned short startWorker(const char *const *channel, const char *name) __asm__("FUN_08fe84a0");

static inline int openChannel(CGMmeDSPCommunicationIPC &ipc)
{
    if (ipc.open())
        return 1;
    return 0;
}

CGDSPSinkDTCPExchange::CGDSPSinkDTCPExchange(void *owner, CDTCPSourceFblock *source, const CGMmeMostDevConfig *config)
    : m_owner(owner)
    , m_source(source)
    , m_sink(0)
    , m_config(config)
    , m_ipc(config->ipcChannelToDsp(), 2)
    , m_isOpen(0)
    , m_thread(32767)
    , m_timer(this)
    , m_routingAddress(-1)
{
    CHBTrace trace(&traceConstructor);
    if (!openChannel(m_ipc)) {
        trace.error(textOpenFailed);
    } else {
        trace.info(textOpened, m_config->ipcChannelToDsp());
        m_isOpen = 1;
    }
    subscribeMessage(this);
    subscribeWorkerReady(this);
    const char *channel = m_config->ipcChannelFromDsp();
    m_thread = startWorker(&channel, textWorkerName);
    trace.info(textThreadStarted, m_config->ipcChannelFromDsp());
    CDTCPDeviceInfoHandler *handler = this;
    m_source->registerClient(handler);
    m_source->m_sourceInfo.registerClient(handler);
    m_source->m_allocate.registerClient(handler);
}
