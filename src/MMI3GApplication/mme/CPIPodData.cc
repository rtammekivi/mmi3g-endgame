/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CPIPodData.h"

extern const CHBTraceInfo traceSetControlStatus __asm__("d_09cf8ba4");
extern const char msgStatusChanged[] __asm__("s_095f6aa8");
extern const char msgUnknownStatus[] __asm__("s_095f6a34");
extern const char msgReadyForListHandling[] __asm__("s_095f6a48");
extern const char msgNoMedia[] __asm__("s_095f6a64");
extern const char msgSettingActiveMedia[] __asm__("s_095f6a74");
extern const char msgStartingAutoplay[] __asm__("s_095f6a90");

const char *CPIPodData::statusName(unsigned status)
{
    const char *name = msgUnknownStatus;
    switch (status) {
    case 0:
        name = msgReadyForListHandling;
        break;
    case 1:
        name = msgNoMedia;
        break;
    case 2:
        name = msgSettingActiveMedia;
        break;
    case 3:
        name = msgStartingAutoplay;
        break;
    }
    return name;
}

void CPIPodData::setStatus(int status)
{
    CHBTrace trace(&traceSetControlStatus);
    if (trace.isEnabled(64))
        trace.debug(msgStatusChanged, statusName(status), status, statusName(m_status), m_status);
    m_status = status;
}

void CPIPodData::setActive(int active)
{
    m_active = active;
    if (!active) {
        m_ready = 0;
        setStatus(1);
    }
}
