/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CGTmcComponentC2Ev=0x08075388 _ZN26CSGTmcDataClientClientBaseC2EPv=0x080ef2e0 _ZN9CGTmcDataC1ERK9CHBStringP11CTmcDataFSM=0x080eb02c _ZTV9CGTmcData=0x093e6188 */
#include "CGTmcData.h"
#include "CTmcDataFSM.h"

enum { TRACE_DEBUG = 64, ATTRIBUTE_REFRESH = 0xc0000000, ALL_RESPONSES = 0x80000000 };

extern const CHBTraceInfo traceRefresh __asm__("d_09a6c9ec");
extern const CHBTraceInfo traceDetails __asm__("d_09a6ca10");
extern const CHBTraceInfo traceRegister __asm__("d_09a6ca1c");
extern const CHBTraceInfo traceLifecycle __asm__("d_09a6ca28");
extern const char s_created[] __asm__("s_093e6214");
extern const char s_registered[] __asm__("s_093e6224");
extern const char s_details[] __asm__("s_093e6260");
extern const char s_refresh[] __asm__("s_093e62c0");

CGTmcData::CGTmcData(const CHBString &name, CTmcDataFSM *fsm)
    : CSGTmcDataClientClientBase((void *)name.c_str()), m_name(name), m_isUnregistered(1), m_fsm(fsm)
{
    CHBTrace trace(&traceLifecycle);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_created, name.c_str());
    registerClient();
    request(ALL_RESPONSES, true);
    request(ATTRIBUTE_REFRESH, true);
}

void CGTmcData::onRegistered(int result)
{
    CHBTrace trace(&traceRegister);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_registered);
    if (!m_fsm)
        return;
    if (result && m_isUnregistered) {
        m_fsm->onClientConnectResult();
        m_isUnregistered = 0;
    }
}

void CGTmcData::onDetails(const CTmcMessageRequests &requests, int clientId)
{
    CHBTrace trace(&traceDetails);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_details);
    if (!m_fsm)
        return;
    m_fsm->onRequestMsgDetails(requests, m_name, clientId);
}

void CGTmcData::onRefresh()
{
    CHBTrace trace(&traceRefresh);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_refresh, m_name.c_str());
    if (!m_fsm)
        return;
    m_fsm->onNewRefreshClientRequest(m_name);
}
