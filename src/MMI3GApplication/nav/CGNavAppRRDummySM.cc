/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN18CNavNumberedRoutesC1Ev=0x08132e50 _ZN18CNavNumberedRoutesD1Ev=0x08131060 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN12CNavLocationC1EPK13SNavLDElement=0x0834433c _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN15CNavRouteOptionC1Ev=0x0833d098 _ZN15CNavRouteOptionC1Ei=0x0833d210 _ZN15CNavRouteOptionD1Ev=0x0833d48c _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN19CNavLocationDetailsC1ERK12CNavLocationRK9CHBString=0x08345384 _ZN19CNavLocationDetailsC1ERKS_=0x083453cc _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN9CNavRouteC1ERKS_=0x0833ee94 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteD1Ev=0x0833edd4 _ZN9CNavRouteC1ERK19CNavLocationDetailsRK15CNavRouteOption=0x0833ef10 */
#include "CGNavAppStateMachines.h"

extern const char s_warningReplaceAllNotImplemented[] __asm__("s_093f3860");
extern const char s_warningGetRouteCanTFindId[] __asm__("s_093f3884");
extern const char s_warningDeleteAllCanTDeleteRoutes[] __asm__("s_093f38d0");
extern const char s_warningDeleteAllCanTReplaceRouteWith[] __asm__("s_093f38f8");
extern const char s_warningAddRouteCanTAddARoute[] __asm__("s_093f392c");
extern const char s_warningGetAllNotImplemented[] __asm__("s_093f3954");
extern const CHBTraceInfo traceStatemachineRRDummy __asm__("d_09a6dae0");

void CGNavAppRRDummySM::replaceAll(const CNavNumberedRoutes &routes)
{
    CHBTrace trace(&traceStatemachineRRDummy);
    trace.warning(s_warningReplaceAllNotImplemented);
    m_ctrl->sendDM_Result(82, 1, 0);
}

void CGNavAppRRDummySM::getRoute(int id)
{
    CHBTrace trace(&traceStatemachineRRDummy);
    trace.warning(s_warningGetRouteCanTFindId, id);
    m_ctrl->sendDM_RecentRoutes_GetResult(1, CNavRoute());
}

void CGNavAppRRDummySM::deleteAll()
{
    CHBTrace trace(&traceStatemachineRRDummy);
    trace.warning(s_warningDeleteAllCanTDeleteRoutes);
    m_ctrl->sendDM_Result(5, 1, 0);
}

void CGNavAppRRDummySM::replaceRoute(const int &id, const CNavRoute &route, const CHBString &title)
{
    CHBTrace trace(&traceStatemachineRRDummy);
    trace.warning(s_warningDeleteAllCanTReplaceRouteWith, id);
    m_ctrl->sendDM_Result(27, 1, id);
}

void CGNavAppRRDummySM::addRoute(const CNavRoute &route, const CHBString &title, int isStored)
{
    CHBTrace trace(&traceStatemachineRRDummy);
    trace.warning(s_warningAddRouteCanTAddARoute);
    if (isStored)
        m_ctrl->sendDM_Result(28, 1, 0);
}

void CGNavAppRRDummySM::getAll()
{
    CHBTrace trace(&traceStatemachineRRDummy);
    trace.warning(s_warningGetAllNotImplemented);
    m_ctrl->sendDM_RecentRoutes_GetAllResult(1, CNavNumberedRoutes());
}
