/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN16CFSMMainPhoneFSMC1EP23CMainPhoneActionHandler=0x08419fd0 */
#include "CGTelephonyDevCtrl.h"

extern const char msgShuttingDown[] __asm__("s_0950be2c");
extern const char msgShutDown[] __asm__("s_0950be5c");
extern const char msgIllegalDisconnect[] __asm__("s_0950be8c");
extern const char msgFsmAllocationFailed[] __asm__("s_0950bed8");
extern const char msgHandlerAllocationFailed[] __asm__("s_0950befc");
extern const char msgMainHandlerAllocationFailed[] __asm__("s_0950bf34");
extern const char msgAlreadyInitialised[] __asm__("s_0950bf64");
extern const unsigned telephonyRequests[] __asm__("d_0950bdcc");

enum { TELEPHONY_REQUESTS = 18, ATTRIBUTE_INSTANCE_ID = 0xc0000011 };

void CGTelephonyDevCtrl::disconnect()
{
    CHBTrace trace(&traceTelephonyDevCtrl);
    if (m_fsm) {
        trace.info(msgShuttingDown);
        m_fsm->shutDown();
        sendError(ATTRIBUTE_INSTANCE_ID);
        for (unsigned i = 0; i < TELEPHONY_REQUESTS; i++)
            sendError(telephonyRequests[i]);
        delete m_fsm;
        m_fsm = 0;
        m_factory->destroy();
        trace.info(msgShutDown);
    } else {
        hbAssertFailed(86, sourceFileTelephonyDevCtrl);
        trace.error(msgIllegalDisconnect);
    }
}

void CGTelephonyDevCtrl::connect(unsigned char instanceId)
{
    CHBTrace trace(&traceTelephonyDevCtrl);
    if (!isConnected()) {
        if (m_factory->createMainActionHandler()) {
            CMainPhoneActionHandler *handler = m_factory->mainActionHandler();
            m_fsm = new CFSMMainPhoneFSM(handler);
            if (!m_fsm) {
                hbAssertFailed(143, sourceFileTelephonyDevCtrl);
                trace.error(msgFsmAllocationFailed);
            } else {
                if (m_factory->createHandlers(instanceId, m_fsm, this)) {
                    updateInstanceId(instanceId);
                    handler->setHandlers(m_factory->startupHandler(), m_factory->generalHandler(), m_factory->callHandler(), m_factory->notificationsHandler());
                    m_fsm->initialise();
                    m_fsm->setClient(m_client);
                } else {
                    trace.error(msgHandlerAllocationFailed);
                    m_factory->destroy();
                    delete m_fsm;
                    m_fsm = 0;
                }
            }
        } else {
            trace.error(msgMainHandlerAllocationFailed);
            m_factory->destroy();
        }
    } else {
        trace.warning(msgAlreadyInitialised);
    }
}
