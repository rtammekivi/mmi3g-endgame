/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN15CFBlockRegistryC1ERKS_=0x08063318 _ZN15CFBlockRegistryD1Ev=0x0806318c _ZN19CDTCPConnectionListD1Ev=0x08437de4 _ZN19CGGeneralLogDevCtrlC1EtP19CDTCPLogDevListeneriji=0x0843e6c4 */
#include "CGDTCPDevCtrl.h"

extern const char msgNoConfig[] __asm__("s_09518de4");
extern const char msgAdded[] __asm__("s_09518d78");
extern const char msgNotInserted[] __asm__("s_09518db4");
extern const char msgNoRegistry[] __asm__("s_09518e10");
extern const char msgUnexpectedEvent[] __asm__("s_09518e40");

void CGDTCPDevCtrl::processRegistryEvent(CRegistryEvent *event)
{
    CHBTrace trace(&traceDTCPDevCtrl);
    if (event->m_reason == REGISTRY_CHANGED) {
        int state = m_registry->m_state;
        CFBlockRegistry registry(m_registry->m_registry);
        if (state == REGISTRY_VALID) {
            for (int i = 0; i < registry.count(); i++) {
                unsigned short fblockKey = registry[i].m_fblockKey;
                if (m_logDevs.find(fblockKey) == -1 && m_ignoredFBlocks.find(fblockKey >> 8) != -1) {
                    if (m_config) {
                        int retryInterval = m_config->retryInterval();
                        int maxRetries = m_config->maxRetries();
                        int timeout = m_config->timeout();
                        CGGeneralLogDevCtrl *logDev = new CGGeneralLogDevCtrl(fblockKey, this, retryInterval, maxRetries, timeout);
                        trace.info(msgAdded, fblockKey);
                        if (!m_logDevs.insert(fblockKey, logDev))
                            trace.error(msgNotInserted);
                    } else {
                        trace.error(msgNoConfig);
                    }
                }
            }
            if (m_registryReady && m_config)
                m_connections = m_config->connections(registry);
            triggerAuthentication();
        } else {
            trace.error(msgNoRegistry);
        }
    } else {
        trace.error(msgUnexpectedEvent);
    }
}
