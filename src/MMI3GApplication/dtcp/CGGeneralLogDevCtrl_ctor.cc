/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN18CLogDevEventClientC2Ev=0x080b44a4 _ZN19CLogDevTimerManagerC1EP20CLogDevTimerListener=0x0843f8bc _ZTV19CGGeneralLogDevCtrl=0x09519c1c _ZN19CGGeneralLogDevCtrlC1EtP19CDTCPLogDevListeneriji=0x0843e6c4 */
#include "CGGeneralLogDevCtrl.h"

extern const char msgCreated[] __asm__("s_0951a62c");

CGGeneralLogDevCtrl::CGGeneralLogDevCtrl(unsigned short fblockKey, CDTCPLogDevListener *listener, int retryInterval,
    unsigned maxRetries, int timeout)
    : m_fblockKey(fblockKey)
    , m_logDev(createLogDev(m_fblockKey, self(), 0))
    , m_maxRetries(maxRetries)
    , m_retryInterval(retryInterval)
    , m_timeout(timeout)
    , m_retries(0)
    , m_startRequest(0)
    , m_contentKeyRequest(0)
    , m_startProcedure(m_logDev->startProcedure())
    , m_contentKeyProcedure(m_logDev->contentKeyProcedure())
    , m_status(m_logDev->statusProperty())
    , m_listener(listener)
    , m_timers(self())
{
    CHBTrace trace(&traceLogDevCtrl);
    trace.info(msgCreated, m_fblockKey);
    m_contentKeyProcedure->addHandler((CHBEventHandler *)this);
    m_startProcedure->addHandler((CHBEventHandler *)this);
    m_status->addHandler((CHBEventHandler *)this);
    m_startProcedure->setNotificationTimeout(7000);
    m_startProcedure->setBusyTimeout(1000);
    m_startProcedure->setRetryTimeout(500);
    m_contentKeyProcedure->setNotificationTimeout(3000);
}
