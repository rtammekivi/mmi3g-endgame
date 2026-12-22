/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN15CNavRouteOptionC1ERKS_=0x0833d0b8 _ZN14CNavRoutePointC1ERK19CNavLocationDetailsRK15CNavRouteOptioni=0x0833f648 _ZN14CNavRoutePointD1Ev=0x0833f620 _ZN9CNavRouteC1ERK14CNavRoutePoint=0x0833ef78 _ZN17CGNavAppRouteListC1Ev=0x0813bdbc _ZN17CGNavAppRouteListC1ERKS_=0x0813d89c _ZN17CGNavAppRouteListD1Ev=0x0813b55c _ZN13CGNavAppRouteC1ERK9CNavRoute=0x083362b4 _ZN13CGNavAppRouteD1Ev=0x08335d0c _ZN18CNavNumberedRoutesC1Ev=0x08132e50 _ZN18CNavNumberedRoutesD1Ev=0x08131060 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN12CNavLocationC1EPK13SNavLDElement=0x0834433c _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN15CNavRouteOptionC1Ev=0x0833d098 _ZN15CNavRouteOptionC1Ei=0x0833d210 _ZN15CNavRouteOptionD1Ev=0x0833d48c _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN19CNavLocationDetailsC1ERK12CNavLocationRK9CHBString=0x08345384 _ZN19CNavLocationDetailsC1ERKS_=0x083453cc _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN9CNavRouteC1ERKS_=0x0833ee94 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteD1Ev=0x0833edd4 _ZN9CNavRouteC1ERK19CNavLocationDetailsRK15CNavRouteOption=0x0833ef10 */
#include "CGNavAppStateMachines.h"

extern const char s_receivedTimerEvent[] __asm__("s_093f3704");
extern const char s_requestingVicinityDescription[] __asm__("s_093f371c");
extern const char s_updateVicinityDescription[] __asm__("s_093f373c");
extern const char s_stoppingTimer[] __asm__("s_093f3758");
extern const CHBTraceInfo traceStatemachineSO __asm__("d_09a6dad4");

void CGNavAppSOSM::processTimerEvent(const CNavTimerEvent &event)
{
    CHBTrace trace(&traceStatemachineSO);
    if (trace.isEnabled(64))
        trace.debug(s_receivedTimerEvent);
    if (m_interval) {
        if (trace.isEnabled(64))
            trace.debug(s_requestingVicinityDescription);
        CNavLocation anyLocation;
        m_ctrl->getNav()->requestLI_GetVicinityDescription(this, anyLocation, m_requestSignpost, m_optionFlags);
    }
}

void CGNavAppSOSM::updateVicinityDescription(const int &update, const int &interval, const int &requestSignpost, const int &optionFlags)
{
    CHBTrace trace(&traceStatemachineSO);
    if (trace.isEnabled(64))
        trace.debug(s_updateVicinityDescription);
    m_requestSignpost = requestSignpost;
    m_optionFlags = optionFlags;
    if (!update) {
        m_interval = 0;
        if (trace.isEnabled(64))
            trace.debug(s_stoppingTimer);
        m_timer.stop();
    } else {
        m_interval = interval;
        if (!interval) {
            if (trace.isEnabled(64))
                trace.debug(s_stoppingTimer);
            m_timer.stop();
        }
        if (trace.isEnabled(64))
            trace.debug(s_requestingVicinityDescription);
        CNavLocation anyLocation;
        m_ctrl->getNav()->requestLI_GetVicinityDescription(this, anyLocation, m_requestSignpost, m_optionFlags);
    }
}
