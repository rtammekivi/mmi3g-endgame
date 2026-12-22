/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/tuner */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CTVHI01AdapterC2EP15CTVHI01StubBase=0x093a4c2c _ZN17CTunerInfoAdapterC1EP15CTVHI01StubBaset=0x08fa703c _ZTV17CTunerInfoAdapter=0x0994dcdc _ZN12CTVTunerInfoC1Ev=0x08474aec _ZN12CTVTunerInfoD1Ev=0x08474dbc */
#include "CTVHI01Adapters.h"

extern const CHBTraceInfo traceConstructor __asm__("d_09d78014");
extern const char msgConstructor[] __asm__("s_0994dcf4");
extern const char nameDigitalTV[] __asm__("s_0994dd2c");
extern const char nameAnalogTV[] __asm__("s_0994dd38");
extern const char nameUnknown[] __asm__("s_0994dcec");

CTunerInfoAdapter::CTunerInfoAdapter(CTVHI01StubBase *stub, unsigned short address) : CTVHI01Adapter(stub)
{
    CHBTrace trace(&traceConstructor);
    trace.info(msgConstructor, address);
    CTVTunerInfo info;
    if (address >> 8 == 202)
        info.m_name = nameDigitalTV;
    else
        info.m_name = nameAnalogTV;
    info.m_address = address;
    info.m_hardware = nameUnknown;
    info.m_software = nameUnknown;
    m_stub->updateTunerInfo(info);
}
