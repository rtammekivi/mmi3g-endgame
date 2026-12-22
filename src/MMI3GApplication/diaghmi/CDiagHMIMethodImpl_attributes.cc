/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CDiagHMIMethodImpl.h"

extern const CHBTraceInfo tracePostInitialize __asm__("d_09d01348");
extern const CHBTraceInfo tracePreInitialize __asm__("d_09d01354");
extern const CHBTraceInfo traceSetAllLanguages __asm__("d_09d01324");
extern const char textTimeOut[] __asm__("s_0969f774");
extern const char textEngineeringMenu[] __asm__("s_0969f79c");
extern const char textTrafficProgram[] __asm__("s_0969f7c4");
extern const char textPopupFlag[] __asm__("s_0969f7e8");
extern const char textReadLanguages[] __asm__("s_0969f9b8");

void CDiagHMIMethodImpl::postInitializeAttributes()
{
    CHBTrace trace(&tracePostInitialize);
    if (trace.isEnabled(64))
        trace.debug(textTimeOut, m_attribs->menuTimeOut());
    if (trace.isEnabled(64))
        trace.debug(textEngineeringMenu, m_attribs->engineeringMenuState());
    if (trace.isEnabled(64))
        trace.debug(textTrafficProgram, m_attribs->trafficProgramState());
    if (trace.isEnabled(64))
        trace.debug(textPopupFlag, m_attribs->popupFlag());
}

void CDiagHMIMethodImpl::requestSetAllLanguages()
{
    CHBTrace trace(&traceSetAllLanguages);
    trace.info(textReadLanguages);
    m_agent->readData(3, 0x14002a);
    m_readDataRequests++;
}

void CDiagHMIMethodImpl::preInitializeAttributes()
{
    CHBTrace trace(&tracePreInitialize);
    m_agent->readInt(4, 0x1001);
    m_pending.set(1);
    m_agent->readInt(4, 0x1004);
    m_pending.set(2);
    m_agent->readInt(4, 0x1002);
    m_pending.set(4);
    m_agent->readInt(0, 0x2063e);
}
