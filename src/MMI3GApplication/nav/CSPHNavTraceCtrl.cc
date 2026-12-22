/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN12CNavPositionC1Ev=0x0833c870 _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationD1Ev=0x080ff20c _ZN13CNavValueListC1Ev=0x08141658 _ZN13CNavValueListD1Ev=0x08100ca8 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteC1ERK14CNavRoutePoint=0x0833ef78 _ZN9CNavRouteD1Ev=0x0833edd4 _ZN15CNavRouteRecordC1Ev=0x08569e24 _ZN15CNavRouteRecordD1Ev=0x08569dd8 _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN19CNavLocationDetailsC1ERKS_=0x083453cc _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN15CNavRouteOptionC1Ev=0x0833d098 _ZN15CNavRouteOptionD1Ev=0x0833d48c _ZN14CNavRoutePointC1Ev=0x0833f6c0 _ZN14CNavRoutePointD1Ev=0x0833f620 _ZN25CSGNavRouteMemoryListenerC2Ev=0x08dcd274 _ZN22CSGNavAppEventListenerC2Ev=0x08108aec _ZTV16CSPHNavTraceCtrl=0x0957338c _ZN7TraceAhC1EP16CSPHNavTraceCtrlP15CSPHNavPresCtrl=0x0859d51c _ZN9CTraceFSMC1EP7TraceAh=0x085aa2c0 _ZN16CSPHNavTraceCtrlC1EP15CSPHNavPresCtrl=0x08591520 */
#include "CSPHNavTraceCtrl.h"

extern const CHBTraceInfo traceTraceCtrl __asm__("d_09ce1244");
extern const char sTraceProxy[] __asm__("s_095733b8");
extern const char sTraceCtrlFile[] __asm__("s_095733c4");
extern const char sRequestTrStoreTrace[] __asm__("s_09573760");
extern const char sRequestTrRenameTrace[] __asm__("s_095737b4");
extern const char sNotOperable[] __asm__("s_09573788");
extern const char sRequestTrStartGuidance[] __asm__("s_0957383c");
extern const char sGuidanceNotOperable[] __asm__("s_09573868");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

CSPHNavTraceCtrl::CSPHNavTraceCtrl(CSPHNavPresCtrl *ctrl)
    : m_proxy(CSGNavRouteMemoryProxy::createProxy(sTraceProxy)), m_ctrl(ctrl), m_handler(new TraceAh(this, m_ctrl)),
      m_fsm(new CTraceFSM(m_handler)), m_operable(0)
{
    if (!m_handler)
        hbAssertFailed(34, sTraceCtrlFile);
    if (!m_fsm)
        hbAssertFailed(35, sTraceCtrlFile);
    m_fsm->start();
    m_ctrl->m_navAppProxy->requestNotification(0xc000002d, this);
    m_ctrl->m_navAppProxy->requestNotification(0xc000002e, this);
    m_ctrl->m_navAppProxy->requestNotification(0xc000002f, this);
    m_proxy->requestNotification(0xc0000004, this);
    m_proxy->requestNotification(0xc0000001, this);
    m_proxy->requestNotification(0xc0000000, this);
}

void CSPHNavTraceCtrl::requestTrStoreTrace(const CHBString &name)
{
    CHBTrace trace(&traceTraceCtrl);
    if (trace.isEnabled(64))
        trace.debug(sRequestTrStoreTrace);
    if (m_operable) {
        m_fsm->m_storeName = name;
        m_fsm->requestStoreTrace();
    } else if (trace.isEnabled(2)) {
        trace.critical(sNotOperable);
    }
}

void CSPHNavTraceCtrl::requestTrRenameTrace(const int &traceID, const CHBString &name)
{
    CHBTrace trace(&traceTraceCtrl);
    if (trace.isEnabled(64))
        trace.debug(sRequestTrRenameTrace);
    if (m_operable) {
        m_fsm->m_renameTraceID = traceID;
        m_fsm->m_renameName = name;
        m_fsm->requestRenameTrace();
    } else if (trace.isEnabled(2)) {
        trace.critical(sNotOperable);
    }
}

void CSPHNavTraceCtrl::requestTrStartGuidance(const int &traceID, const CSegmentId &segmentId)
{
    CHBTrace trace(&traceTraceCtrl);
    if (trace.isEnabled(64))
        trace.debug(sRequestTrStartGuidance);
    if (m_operable) {
        m_fsm->m_segmentId = segmentId;
        m_fsm->m_guidanceTraceID = traceID;
        m_fsm->requestStartGuidance();
    } else if (trace.isEnabled(2)) {
        trace.critical(sGuidanceNotOperable);
    }
}
