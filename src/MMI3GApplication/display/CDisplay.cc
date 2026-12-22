/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CDisplayable.h"
#include "CHBTrace.h"

enum { POWER_UNKNOWN = -1, POWER_OFF = 0, POWER_ON = 1 };

extern const CHBTraceInfo traceSetPowerState __asm__("d_09ce26c4");
extern const CHBTraceInfo traceGetPowerState __asm__("d_09ce26b8");
extern const char sSetOff[] __asm__("s_095991bc");
extern const char sSetOn[] __asm__("s_095991e4");
extern const char sUnknownState[] __asm__("s_09599208");
extern const char sOn[] __asm__("s_09599230");
extern const char sOff[] __asm__("s_09599234");
extern const char sUnknown[] __asm__("s_09599238");
extern const char sRequested[] __asm__("s_09599240");

void CDisplay::setPowerState(const int &state)
{
    CHBTrace trace(&traceSetPowerState);
    switch (state) {
    case POWER_OFF:
        trace.info(sSetOff, m_id);
        m_powerState = state;
        break;
    case POWER_ON:
        trace.info(sSetOn, m_id);
        m_powerState = state;
        break;
    default:
        trace.error(sUnknownState, state);
        m_powerState = POWER_UNKNOWN;
        break;
    }
}

int CDisplay::getPowerState() const
{
    CHBTrace trace(&traceGetPowerState);
    trace.info(sRequested, m_id, m_powerState == POWER_ON ? sOn : m_powerState == POWER_OFF ? sOff : sUnknown);
    return m_powerState;
}
