/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN10CNavGeoPosC1Ev=0x08340410 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN15CGNavDevMachineC2ERK9CHBStringP12CGNavDevCtrl=0x08d847d8 _ZN17CGNavDevDetailGetC1EP23CGNavDevCommandListener=0x08d8e7ac _ZN24CGNavDevLIPrepareRouteSMC1EP12CGNavDevCtrl=0x08d972f4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteD1Ev=0x0833edd4 _ZTV24CGNavDevLIPrepareRouteSM=0x0984a31c */
#include "CGNavDevCtrl.h"
#include "CGNavDevLIPrepareRouteSM.h"

extern const char s_cGNavDevLIPrepareRouteSM[] __asm__("s_0984a6c0");
extern const char s_ignoredRequestSPreparingRouteAlreadyPending[] __asm__("s_0984a3ac");
extern const char s_prepareRouteCalledWith[] __asm__("s_0984a3e0");
extern const char s_receivedMostErrorInDetailget[] __asm__("s_0984a400");
extern const char s_eventNotProcessedWithFuncIDCurrentState[] __asm__("s_0984a424");
extern const char s_workOn[] __asm__("s_0984a464");
extern const char s_format[] __asm__("s_0984a474");
extern const char s_sIdle[] __asm__("s_0984a478");
extern const char s_sDisconnected[] __asm__("s_0984a480");
extern const char s_sPreparingRoute[] __asm__("s_0984a490");
extern const char s_format2[] __asm__("s_0984a4a0");
extern const CHBTraceInfo traceTopicLIPrepareRoute __asm__("d_09d0f818");

CGNavDevLIPrepareRouteSM::CGNavDevLIPrepareRouteSM(CGNavDevCtrl *controller)
    : CGNavDevMachine(s_cGNavDevLIPrepareRouteSM, controller), m_index(0), m_detailGet(this)
{
    CHBTrace trace(&traceTopicLIPrepareRoute);
}

void CGNavDevLIPrepareRouteSM::clear()
{
    m_route = CNavRoute();
    m_preparedRoute = CNavRoute();
    m_index = 0;
    m_location.clear();
    m_position.setLongitude(0);
    m_position.setLatitude(0);
}

void CGNavDevLIPrepareRouteSM::prepareRoute(const CNavRoute &route)
{
    CHBTrace trace(&traceTopicLIPrepareRoute);
    if (((unsigned)state() >> STATE_PREPARING_ROUTE) & 1) {
        trace.warning(s_ignoredRequestSPreparingRouteAlreadyPending);
        return;
    }
    setState(state() | (1 << STATE_PREPARING_ROUTE));
    if (trace.isEnabled(64))
        trace.debug(s_prepareRouteCalledWith, route.toString().c_str());
    m_route = route;
    m_preparedRoute = route;
    m_index = 0;
    prepareNextPoint();
}

void CGNavDevLIPrepareRouteSM::processDetailGetError(CGNavDevDetailGet *)
{
    CHBTrace trace(&traceTopicLIPrepareRoute);
    if (trace.isEnabled(64))
        trace.debug(s_receivedMostErrorInDetailget);
    setState(state() & ~(1 << STATE_PREPARING_ROUTE));
    m_preparedRoute = CNavRoute();
    controller()->responseLI_GetPrepareRoute(2, m_preparedRoute);
    setState(state() & ~(1 << STATE_PREPARING_ROUTE));
}

void CGNavDevLIPrepareRouteSM::processMessage(const CGNavDevMessage &message)
{
    CHBTrace trace(&traceTopicLIPrepareRoute);
    trace.warning(s_eventNotProcessedWithFuncIDCurrentState, mostFunctionName(message.functionId()), message.functionId(), stateText().c_str());
}

void CGNavDevLIPrepareRouteSM::setStateText(const CHBString &)
{
    CHBTrace trace(&traceTopicLIPrepareRoute);
    if (((unsigned)state() >> STATE_PREPARING_ROUTE) & 1) {
        if (trace.isEnabled(64))
            trace.debug(s_workOn, stateText().c_str(), m_index);
    } else {
        if (trace.isEnabled(64))
            trace.debug(s_format, stateText().c_str());
    }
}

const char *CGNavDevLIPrepareRouteSM::stateName() const
{
    const char *name;
    switch (state()) {
    case 1:
        name = s_sIdle;
        break;
    case 0:
        name = s_sDisconnected;
        break;
    case 2:
        name = s_sPreparingRoute;
        break;
    default:
        name = s_format2;
        break;
    }
    return name;
}
