/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN12CNavPositionC1Ev=0x0833c870 _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationD1Ev=0x080ff20c _ZN13CNavValueListC1Ev=0x08141658 _ZN13CNavValueListD1Ev=0x08100ca8 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteC1ERK14CNavRoutePoint=0x0833ef78 _ZN9CNavRouteD1Ev=0x0833edd4 _ZN15CNavRouteRecordC1Ev=0x08569e24 _ZN15CNavRouteRecordD1Ev=0x08569dd8 _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN19CNavLocationDetailsC1ERKS_=0x083453cc _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN15CNavRouteOptionC1Ev=0x0833d098 _ZN15CNavRouteOptionD1Ev=0x0833d48c _ZN14CNavRoutePointC1Ev=0x0833f6c0 _ZN14CNavRoutePointD1Ev=0x0833f620 _ZN7CHBListIlEC1Ev=0x08099b5c _ZTV14CSPHNavRRDCtrl=0x09573c10 _ZN14CSPHNavRRDCtrlC1EP15CSPHNavPresCtrl=0x08593064 */
#include "CSPHNavRRDCtrl.h"

extern const CHBTraceInfo traceRRDCtrl __asm__("d_09ce125c");
extern const char sStartQueuedRequest[] __asm__("s_09573d3c");
extern const char sEmpty[] __asm__("s_09573d60");
extern const char sRequestRrdStartCalculation[] __asm__("s_09573dec");


void CSPHNavRRDCtrl::startQueuedRequest(int state)
{
    if (state == 0 && m_queuedNumber) {
        CHBTrace trace(&traceRRDCtrl);
        if (trace.isEnabled(64))
            trace.debug(sStartQueuedRequest);
        m_ctrl->m_navAppProxy->requestRRD_StartCalculation(m_queuedRoute);
        m_numberToCalc = m_queuedNumber;
        m_distances.resize(0, 0);
        m_received = 0;
        m_queuedNumber = 0;
    }
}

void CSPHNavRRDCtrl::requestRrdStartCalculation(const CHBString &anchor, const int &numberToCalc)
{
    CHBTrace trace(&traceRRDCtrl);
    if (trace.isEnabled(64))
        trace.debug(sRequestRrdStartCalculation, anchor.c_str(), numberToCalc);
    if (isRrdSupported()) {
        m_numberToCalc = numberToCalc;
        int index = 0;
        bool found = isAnchorInThePOIList(anchor, index);
        if (found) {
            startCalculationFrom(index);
        } else {
            m_anchor = anchor;
            m_ctrl->updateRrdAnchor(anchor, 0);
            m_anchorPending = 1;
        }
    }
}

CSPHNavRRDCtrl::CSPHNavRRDCtrl(CSPHNavPresCtrl *ctrl)
    : m_ctrl(ctrl), m_received(0), m_numberToCalc(0), m_28(0), m_anchorPending(0), m_anchor(sEmpty)
{
    m_distances.resize(0, 0);
}
