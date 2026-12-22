/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CDiagHMIMethodImpl.h"

extern const CHBTraceInfo traceStoreEngineeringMenuState __asm__("d_09d01258");
extern const CHBTraceInfo traceStoreMenuTimeOut __asm__("d_09d012ac");
extern const CHBTraceInfo traceStoreTrafficProgramState __asm__("d_09d012dc");
extern const CHBTraceInfo traceStorePopupOnLanguageSwitch __asm__("d_09d01300");

void CDiagHMIMethodImpl::requestStoreTrafficProgramState(const int &state)
{
    CHBTrace trace(&traceStoreTrafficProgramState);
    int value = 0;
    switch (state) {
    case 0:
        value = 0;
        break;
    case 1:
        value = 1;
        break;
    }
    m_attribs->setTrafficProgramState(int(state));
    m_agent->writeInt(4, 0x1002, value);
    m_writeIntRequests++;
}

void CDiagHMIMethodImpl::requestStoreMenuTimeOut(const int &timeOut)
{
    CHBTrace trace(&traceStoreMenuTimeOut);
    m_attribs->setMenuTimeOut(timeOut);
    m_agent->writeInt(4, 0x1001, int(timeOut));
    m_writeIntRequests++;
}

void CDiagHMIMethodImpl::requestStoreEngineeringMenuState(const int &state)
{
    CHBTrace trace(&traceStoreEngineeringMenuState);
    int value = 0;
    switch (state) {
    case 0:
        value = 0;
        break;
    case 1:
        value = 1;
        break;
    }
    m_attribs->setEngineeringMenuState(int(state));
    m_agent->writeInt(4, 0x1004, value);
    m_writeIntRequests++;
}

void CDiagHMIMethodImpl::requestStorePopupOnLanguageSwitch(const int &on)
{
    CHBTrace trace(&traceStorePopupOnLanguageSwitch);
    m_attribs->setPopupFlag(int(on));
    m_agent->writeInt(0, 0x2063e, int(on));
    m_writeIntRequests++;
}
