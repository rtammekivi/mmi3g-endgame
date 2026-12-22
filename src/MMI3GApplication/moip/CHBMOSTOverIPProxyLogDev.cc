/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBThreadAddressC1Eii=0x08072668 _ZN15CHBQueueAddressC1Eti=0x08073d1c */
#include "CHBMOSTOverIPProxyDevice.h"

extern const CHBTraceInfo traceProcess __asm__("d_09d10318");
extern const char s_process[] __asm__("s_0985a8bc");
extern const char s_file[] __asm__("s_0985a8ec");

void CHBMOSTOverIPProxyLogDev::processMOSTMessage(const CMoipMessageEvent &event)
{
    CHBTrace trace(&traceProcess);
    trace.info(s_process);
    if (!m_serializer)
        hbAssertFailed(84, s_file);
    else
        m_serializer->sendMostMessage(event.message);
}
